#include <stddef.h> // NULL
#include "gpio_custom.h"
#include "bit_manipulation.h"

/* Private defines */
// GPIO base addresses (p.58 of RM0390)
#define GPIOA_ADDR 0x40020000u
#define GPIOC_ADDR 0x40020800u

// RCC base address: 0x4002 3800 (p.58 of RM0390)
// Register RCC_AHB1ENR_REG_ADDR offset: 0x30 (p.143 of RM0390)
// Which bit enables GPIOA and GPIOC: 0 and 2 respectively (p.143 of RM0390)
#define RCC_ADDR 0x40023800u 
#define RCC_AHB1ENR_OFFSET 0x30u
#define RCC_AHB1ENR_REG_ADDR (RCC_ADDR+RCC_AHB1ENR_OFFSET)
#define GPIOA_CLOCK_ENABLE_BIT 0u
#define GPIOC_CLOCK_ENABLE_BIT 2u

// MODER register model: 2 bits per pin (pin n at bits 2n+1:2n)
#define MODER_POS(n) ((n) * 0x2u)
#define MODER_MASK(n) (0x3u << MODER_POS(n))

// BSRR register model (RM0390 section 7.4.7): bits 15:0 are BS0..BS15 (set pin n),
// bits 31:16 are BR0..BR15 (reset pin n). The reset bit for pin n is at n + this offset.
#define BSRR_RESET_POS 16u

// Argument checks.
// Each GPIO port has 16 pins, 0 to 15: one bit per pin in IDR/ODR (bits 15:0, RM0390 section 7.4).
// pin_number is unsigned, so a negative value passed by mistake becomes a huge
// number and also fails this check.
#define PINS_PER_PORT 16u
#define IS_VALID_PIN(n) ((n) < PINS_PER_PORT)
// A NULL port pointer would make every register access write to/read from address 0+offset.
#define IS_VALID_PORT(p) ((p) != NULL)

// Definitions of the pointers declared in the header.
GPIO_port* const GPIOA_port = (GPIO_port*)GPIOA_ADDR;
GPIO_port* const GPIOC_port = (GPIO_port*)GPIOC_ADDR;

/* Private variables */

/* Private function prototypes */

/* Public functions */

OpStatus set_pin_mode(GPIO_port* const gpio_port, uint32_t const pin_number, Mode const mode){
	if (IS_VALID_PORT(gpio_port) && IS_VALID_PIN(pin_number)){
		write_bits(&gpio_port->MODER, MODER_MASK(pin_number), MODER_POS(pin_number), mode);
		return OpStatus_Success;
	}
	return OpStatus_Failure;
}

/* ODR versions, kept only for comparison (e.g. disassembly of ODR |= ... vs a BSRR write).
   Do not use: they do a read-modify-write on ODR (see the BSRR comment below).

void set_pin_high_wODR(GPIO_port* const gpio_port, uint32_t const pin_number)
{
	set_bit(&gpio_port->ODR, pin_number);
}

void set_pin_low_wODR(GPIO_port* const gpio_port, uint32_t const pin_number)
{
	clear_bit(&gpio_port->ODR, pin_number);
}

void toggle_pin_level_wODR(GPIO_port* const gpio_port, uint32_t const pin_number)
{
	toggle_bit(&gpio_port->ODR, pin_number);
}
*/

// Why output pins are written through BSRR instead of ODR:
// - "ODR |= (1u << n)" is a read-modify-write. The CPU loads ODR into a register,
//   changes the bit there, then stores all 32 bits back. If an interrupt (or another
//   task, or DMA) changes another pin of the same port between the load and the store,
//   the store writes back the stale value and that change is lost.
// - A BSRR write is a single store with no read. The hardware sets (bits 15:0) or
//   resets (bits 31:16) only the pins whose bits are written as 1, and ignores the
//   bits written as 0. Other pins are never touched, whenever an interrupt happens.

OpStatus set_pin_high_wBSRR(GPIO_port* const gpio_port, uint32_t const pin_number)
{
	if (IS_VALID_PORT(gpio_port) && IS_VALID_PIN(pin_number)){
		gpio_port->BSRR = (1u << pin_number);
		return OpStatus_Success;
	}
	return OpStatus_Failure;
}

OpStatus set_pin_low_wBSRR(GPIO_port* const gpio_port, uint32_t const pin_number)
{
	if (IS_VALID_PORT(gpio_port) && IS_VALID_PIN(pin_number)){
		gpio_port->BSRR = (1u << (pin_number + BSRR_RESET_POS));
		return OpStatus_Success;
	}
	return OpStatus_Failure;
}

// BSRR can only set or reset, so toggling needs to read the current state first.
// The write still goes through BSRR, so other pins of the port can't be overwritten.
// Not fully atomic: if another context changes THIS pin between the read and the
// write, the toggle is based on the old state.
OpStatus toggle_pin_level_wBSRR(GPIO_port* const gpio_port, uint32_t const pin_number)
{
	if (IS_VALID_PORT(gpio_port) && IS_VALID_PIN(pin_number)){
		if (test_bit(gpio_port->ODR, pin_number)){
			set_pin_low_wBSRR(gpio_port, pin_number);
			return OpStatus_Success;
		} else {
			set_pin_high_wBSRR(gpio_port, pin_number);
			return OpStatus_Success;
		}
	}
	return OpStatus_Failure;
}


// The return value carries the status, so the pin level (0 or 1) is passed out
// through "level" instead. On failure, *level is left unchanged: check the status
// before using it.
OpStatus read_pin_level(const GPIO_port* const gpio_port, uint32_t const pin_number, uint32_t* const level)
{
	if (IS_VALID_PORT(gpio_port) && IS_VALID_PIN(pin_number) && (level != NULL)){
		*level = test_bit(gpio_port->IDR, pin_number);
		return OpStatus_Success;
	}
	return OpStatus_Failure;
}

// Manually enabling the GPIO port clocks through the RCC.

void GPIOA_enable_clock(void){
	set_bit((volatile uint32_t*)RCC_AHB1ENR_REG_ADDR, GPIOA_CLOCK_ENABLE_BIT);
	// Read the register back once after setting the enable bit, so the clock has time 
	// to start before the peripheral is used.
	// - "volatile" is needed so the compiler keeps the read operation
	// - Casting to void discards the value.
	(void)*(volatile uint32_t*)RCC_AHB1ENR_REG_ADDR;
}

void GPIOC_enable_clock(void){
	set_bit((volatile uint32_t*)RCC_AHB1ENR_REG_ADDR, GPIOC_CLOCK_ENABLE_BIT);
	(void)*(volatile uint32_t*)RCC_AHB1ENR_REG_ADDR;
}

volatile uint32_t moder_clock_off;
volatile uint32_t moder_after_enable;
volatile uint32_t moder_clock_on;

void try_without_enabling_clock(uint32_t const pin_number){
	// write output mode (01) to MODER for port A pin "pin_number" without having enabled the clock first
	write_bits(&GPIOA_port->MODER, MODER_MASK(pin_number), MODER_POS(pin_number), Mode_Output);
	moder_clock_off = GPIOA_port->MODER; // read MODER to see if the write really happened
	
	// enable the clock
	GPIOA_enable_clock();
	
	moder_after_enable = GPIOA_port->MODER;
	// write output mode (01) to MODER for port A pin "pin_number" after having enabled the clock
	write_bits(&GPIOA_port->MODER, MODER_MASK(pin_number), MODER_POS(pin_number), Mode_Output);
	moder_clock_on = GPIOA_port->MODER; // read MODER to see if the write really happened
}
