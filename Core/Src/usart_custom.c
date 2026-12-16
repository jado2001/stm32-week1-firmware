#include <stddef.h> // offsetof
#include "usart_custom.h"
#include "bit_manipulation.h"
#include "stm32f4xx.h" // NVIC_EnableIRQ, and USART_TypeDef to check our struct against

/* Private defines */

// USART2 base address: 0x4000 4400 (RM0390 Table 1, register boundary addresses)
#define USART2_ADDR 0x40004400u

// USART2 sits on the APB1 bus, so its clock enable bit is in RCC_APB1ENR.
// RCC base address: 0x4002 3800, RCC_APB1ENR offset: 0x40, USART2EN: bit 17.
#define RCC_ADDR 0x40023800u
#define RCC_APB1ENR_OFFSET 0x40u
#define RCC_APB1ENR_REG_ADDR (RCC_ADDR+RCC_APB1ENR_OFFSET)
#define USART2_CLOCK_ENABLE_BIT 17u

// Status register (SR) bits
#define SR_FE_BIT 1u	// framing error: no stop bit where one was expected
#define SR_NF_BIT 2u	// noise detected
#define SR_ORE_BIT 3u	// overrun: a byte arrived while the previous one was still in DR
#define SR_RXNE_BIT 5u	// receive data register not empty: a byte is waiting in DR
#define SR_TXE_BIT 7u	// transmit data register empty: DR can take the next byte

// Control register 1 (CR1) bits
#define CR1_RE_BIT 2u	// receiver enable
#define CR1_TE_BIT 3u	// transmitter enable
#define CR1_RXNEIE_BIT 5u	// interrupt when RXNE or ORE is set
#define CR1_UE_BIT 13u	// USART enable

// Baud rate register (BRR). With 16x oversampling (our case, CR1 OVER8 = 0) it holds
// USARTDIV = pclk / (16 * baud) as a fixed-point number with 4 fractional bits. Storing 4
// fractional bits means multiplying by 16, which cancels the 16 above: BRR = pclk / baud.
// The integer part (bits 15:4) must be at least 1, so the smallest valid value is 16.
#define BRR_MIN 16u
#define BRR_MAX 0xFFFFu

// DR is a 32-bit register, but with 8 data bits only bits 7:0 hold the byte.
#define DR_DATA_MASK 0xFFu

// Check our register struct against ST's. A wrong offset stops the build.
_Static_assert(offsetof(USART_port, SR)   == offsetof(USART_TypeDef, SR),   "SR offset");
_Static_assert(offsetof(USART_port, DR)   == offsetof(USART_TypeDef, DR),   "DR offset");
_Static_assert(offsetof(USART_port, BRR)  == offsetof(USART_TypeDef, BRR),  "BRR offset");
_Static_assert(offsetof(USART_port, CR1)  == offsetof(USART_TypeDef, CR1),  "CR1 offset");
_Static_assert(offsetof(USART_port, CR2)  == offsetof(USART_TypeDef, CR2),  "CR2 offset");
_Static_assert(offsetof(USART_port, CR3)  == offsetof(USART_TypeDef, CR3),  "CR3 offset");
_Static_assert(offsetof(USART_port, GTPR) == offsetof(USART_TypeDef, GTPR), "GTPR offset");
_Static_assert(sizeof(USART_port) == sizeof(USART_TypeDef), "USART_port size");

// Definition of the pointer declared in the header.
USART_port* const USART2_port = (USART_port*)USART2_ADDR;

/* Private variables */

// Received bytes. Producer: USART2_IRQHandler(). Consumer: USART2_read_byte().
static RingBuffer rx_buffer;

// Bytes lost for reasons other than a full buffer (that one is rx_buffer.dropped).
// Written only by the interrupt handler, and there to be read in the debugger.
// - Overruns: the handler ran too late and the hardware lost at least one byte.
// - Line errors: bytes received with a framing or noise error, then discarded.
static volatile uint32_t rx_overruns;
static volatile uint32_t rx_line_errors;

/* Public functions */

OpStatus USART2_init(uint32_t const pclk_hz, uint32_t const baud)
{
	if (baud == 0u){
		return OpStatus_Failure;
	}
	// Integer division rounds down. Adding 1 when the remainder is at least half of the
	// divisor rounds to the nearest value instead, for the smallest baud rate error.
	// Example: 42 000 000 / 115200 = 364.58, which becomes 365 (0.11% error).
	uint32_t const remainder = pclk_hz % baud;
	uint32_t const round_up = (remainder >= (baud - remainder)) ? 1u : 0u;
	uint32_t const brr = (pclk_hz / baud) + round_up;
	if ((brr < BRR_MIN) || (brr > BRR_MAX)){
		return OpStatus_Failure;
	}

	// The buffer has to be ready before the first interrupt can arrive.
	ring_buffer_init(&rx_buffer);
	rx_overruns = 0u;
	rx_line_errors = 0u;

	// Clock first: without it, writes to the USART registers are lost. The read-back gives
	// the clock time to start (same as in GPIOA_enable_clock()).
	set_bit((volatile uint32_t*)RCC_APB1ENR_REG_ADDR, USART2_CLOCK_ENABLE_BIT);
	(void)*(volatile uint32_t*)RCC_APB1ENR_REG_ADDR;

	// Write the whole registers, so the result doesn't depend on what they held before.
	// 8N1 is what you get with these bits at 0: M and PCE in CR1, STOP in CR2.
	USART2_port->CR1 = 0u;	// also disables the USART while it is being configured
	USART2_port->CR2 = 0u;
	USART2_port->CR3 = 0u;
	USART2_port->BRR = brr;
	USART2_port->CR1 = (1u << CR1_TE_BIT) | (1u << CR1_RE_BIT) | (1u << CR1_RXNEIE_BIT);
	set_bit(&USART2_port->CR1, CR1_UE_BIT);

	// RXNEIE lets the USART ask for an interrupt. The NVIC (the CPU's interrupt controller)
	// must also let that request through.
	NVIC_EnableIRQ(USART2_IRQn);
	return OpStatus_Success;
}

RingBufferStatus USART2_read_byte(uint8_t* const byte)
{
	return ring_buffer_get(&rx_buffer, byte);
}

void USART2_write_byte(uint8_t const byte)
{
	while (test_bit(USART2_port->SR, SR_TXE_BIT) == 0u){
	}
	USART2_port->DR = byte;
}

/* Interrupt handler */

// The startup file has a weak USART2_IRQHandler that loops forever. The linker uses this
// one instead because it has the same name and isn't weak.
//
// Clearing the flags (RM0390, USART_SR description): reading SR and then reading DR clears
// RXNE, ORE, FE and NF together. There is no bit to write.
void USART2_IRQHandler(void);	// the startup file calls it, so no header declares it
void USART2_IRQHandler(void)
{
	uint32_t const status = USART2_port->SR;
	uint32_t const received = test_bit(status, SR_RXNE_BIT);
	uint32_t const overrun = test_bit(status, SR_ORE_BIT);

	// Check ORE too, not only RXNE. A byte can arrive between the SR read above and the DR
	// read below. ORE then stays set with RXNE at 0. If that case was ignored, nothing
	// would clear ORE and this interrupt would fire forever.
	if ((received == 0u) && (overrun == 0u)){
		return;
	}

	uint8_t const byte = (uint8_t)(USART2_port->DR & DR_DATA_MASK);

	if (overrun != 0u){
		rx_overruns = rx_overruns + 1u;
	}
	if (received == 0u){
		return;	// overrun only: DR holds no new byte
	}
	if ((test_bit(status, SR_FE_BIT) != 0u) || (test_bit(status, SR_NF_BIT) != 0u)){
		rx_line_errors = rx_line_errors + 1u;
		return;
	}
	// If the buffer is full, the byte is rejected and counted inside ring_buffer_put().
	// There is nothing more to do about it here.
	(void)ring_buffer_put(&rx_buffer, byte);
}
