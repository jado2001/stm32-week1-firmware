#ifndef GPIO_CUSTOM_H
#define GPIO_CUSTOM_H

#include <stdint.h>

/* Public defines */

/* Public types */

// Registers are "volatile" because they could be modified by hardware, so we should
// tell the compiler not to optimize the accesses to them.
typedef struct {
	volatile uint32_t MODER;
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	// IDR is read-only in hardware so we make it read-only here too to avoid any
	// accidental write to it.
	volatile const uint32_t IDR; 
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
} GPIO_port;

// C has no namespaces so 
// adding a prefix for every option to avoid clashes with other entities with the same names.
typedef enum {            
	Mode_Input   = 0x0, 
	Mode_Output  = 0x1, 
	Mode_Alternate = 0x2,
	Mode_Analog = 0x3
} Mode; 

// Same prefix convention as Mode: "Success"/"Failure" alone are too generic and could
// clash with names from other headers.
typedef enum {
	OpStatus_Failure = 0x0,
	OpStatus_Success = 0x1,
} OpStatus;

// Declaring the pointers.
// Without creating them, "extern" says that they exist, but are defined elsewhere.
extern GPIO_port* const GPIOA_port;
extern GPIO_port* const GPIOC_port;

/* Public functions */
void GPIOA_enable_clock(void);
void GPIOC_enable_clock(void);
void try_without_enabling_clock(uint32_t const pin_number);

OpStatus set_pin_mode(GPIO_port* const gpio_port, uint32_t const pin_number, Mode const mode);
// ODR versions, commented out in gpio_custom.c (read-modify-write, use the BSRR versions)
// void set_pin_high_wODR(GPIO_port* const gpio_port, uint32_t const pin_number);
// void set_pin_low_wODR(GPIO_port* const gpio_port, uint32_t const pin_number);
// void toggle_pin_level_wODR(GPIO_port* const gpio_port, uint32_t const pin_number);
OpStatus set_pin_high_wBSRR(GPIO_port* const gpio_port, uint32_t const pin_number);
OpStatus set_pin_low_wBSRR(GPIO_port* const gpio_port, uint32_t const pin_number);
OpStatus toggle_pin_level_wBSRR(GPIO_port* const gpio_port, uint32_t const pin_number);
OpStatus read_pin_level(const GPIO_port* const gpio_port, uint32_t const pin_number, uint32_t* const level);

#endif /* GPIO_CUSTOM_H */
