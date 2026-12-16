#ifndef USART_CUSTOM_H
#define USART_CUSTOM_H

#include <stdint.h>
#include "gpio_custom.h"	// OpStatus
#include "ring_buffer.h"	// RingBufferStatus

/* Public types */

// USART register map (RM0390, USART chapter, "USART register map").
// Each register is 32 bits wide and they follow each other without gaps.
typedef struct {
	volatile uint32_t SR;	// 0x00 status
	volatile uint32_t DR;	// 0x04 data: a read takes the received byte, a write sends one
	volatile uint32_t BRR;	// 0x08 baud rate
	volatile uint32_t CR1;	// 0x0C control 1
	volatile uint32_t CR2;	// 0x10 control 2
	volatile uint32_t CR3;	// 0x14 control 3
	volatile uint32_t GTPR;	// 0x18 guard time and prescaler
} USART_port;

extern USART_port* const USART2_port;

/* Public functions */

// Configures USART2 as 8 data bits, no parity, 1 stop bit, with the receive interrupt on.
// - pclk_hz: frequency of the clock that feeds USART2 (PCLK1), in Hz.
// - baud: baud rate in bits per second.
// Returns OpStatus_Failure, without touching the hardware, if pclk_hz can't produce baud.
// PA2 and PA3 must already be in alternate function AF7 (MX_GPIO_Init() does it).
OpStatus USART2_init(uint32_t const pclk_hz, uint32_t const baud);

// Takes the oldest received byte. Doesn't wait: returns RingBufferStatus_Empty, and leaves
// *byte unchanged, if nothing has arrived. Call it from the main loop only (one consumer).
RingBufferStatus USART2_read_byte(uint8_t* const byte);

// Sends one byte. Waits until the transmitter can take it (at most about one byte time,
// 87 us at 115200 baud).
void USART2_write_byte(uint8_t const byte);

#endif /* USART_CUSTOM_H */
