/**
  * @file    bit_manipulation.h
  * @brief   Small inline helpers for setting, clearing, toggling, reading and
  *          writing bits in 32-bit registers or variables.
  *
  *          Conventions used by every function in this file:
  *          - bit / pos : a bit number from 0 (least significant) to 31.
  *                        Values of 32 or more are undefined behavior in C
  *                        and are NOT checked.
  *          - mask      : a mask already in its final position, e.g. 0x30 for
  *                        bits 4-5 (not 0x3). ST's device header provides
  *                        these as the *_Msk macros, with matching *_Pos
  *                        macros for the position.
  *          - Functions that modify take a pointer (volatile uint32_t *), so
  *            they accept both hardware registers (&GPIOA->ODR) and ordinary
  *            variables (&my_var).
  *          - Functions that only read take the value itself, so you can pass
  *            a register directly (GPIOA->IDR).
  *
  * @note    All modifying functions do a read-modify-write (read, change,
  *          write back). It is not atomic: if an interrupt changes the same
  *          register between the read and the write, that change is lost.
  */

#ifndef BIT_MANIPULATION_H
#define BIT_MANIPULATION_H

#include <stdint.h>

/* Public defines */

/* Public types */

/* Public functions */

/* ---- Single-bit helpers: 'bit' is a bit number (0-31) -------------------- */

/**
  * @brief  Sets one bit to 1, leaving the other bits unchanged.
  * @param  reg  Pointer to the register or variable to modify.
  * @param  bit  Bit number to set (0-31).
  * @retval None
  * @code
  *   set_bit(&GPIOA->ODR, 5);      // PA5 high (LED2 on)
  * @endcode
  */
static inline void set_bit(volatile uint32_t* reg, uint32_t bit){
	*reg |= (1u << bit);
}

/**
  * @brief  Clears one bit to 0, leaving the other bits unchanged.
  * @param  reg  Pointer to the register or variable to modify.
  * @param  bit  Bit number to clear (0-31).
  * @retval None
  * @code
  *   clear_bit(&GPIOA->ODR, 5);    // PA5 low (LED2 off)
  * @endcode
  */
static inline void clear_bit(volatile uint32_t* reg, uint32_t bit){
	*reg &= ~(1u << bit);
}

/**
  * @brief  Flips one bit (0 becomes 1, 1 becomes 0), leaving the other bits
  *         unchanged.
  * @param  reg  Pointer to the register or variable to modify.
  * @param  bit  Bit number to toggle (0-31).
  * @retval None
  * @code
  *   toggle_bit(&GPIOA->ODR, 5);   // LED2 changes state
  * @endcode
  */
static inline void toggle_bit(volatile uint32_t* reg, uint32_t bit){
	*reg ^= (1u << bit);
}

/**
  * @brief  Reads one bit.
  * @param  reg  Value to test (pass a register directly, e.g. GPIOC->IDR).
  * @param  bit  Bit number to read (0-31).
  * @retval 1 if the bit is set, 0 if it is clear (never any other value).
  * @code
  *   if (test_bit(GPIOC->IDR, 13) == 0) { ... }   // USER button pressed
  * @endcode
  */
static inline uint32_t test_bit(uint32_t reg, uint32_t bit){
	return (reg >> bit) & 1u;
}

/* ---- Multi-bit helpers: 'mask' is already in position -------------------- */

/**
  * @brief  Reads a multi-bit field and shifts it down so bit 0 of the result
  *         is the field's lowest bit.
  * @param  reg   Value to read from (pass a register directly).
  * @param  mask  Field mask in position, e.g. 0x30 for bits 4-5.
  * @param  pos   Bit number of the field's lowest bit (0-31); must match mask.
  * @retval The field's value. Example: reg = 0x20, mask = 0x30, pos = 4 -> 2.
  * @code
  *   uint32_t mode = read_bits(GPIOA->MODER, GPIO_MODER_MODER5_Msk,
  *                             GPIO_MODER_MODER5_Pos);
  * @endcode
  */
static inline uint32_t read_bits(uint32_t reg, uint32_t mask, uint32_t pos){
	return (reg & mask) >> pos;
}

/**
  * @brief  Clears every bit that is 1 in the mask, leaving the other bits
  *         unchanged.
  * @param  reg   Pointer to the register or variable to modify.
  * @param  mask  Bits to clear, in position.
  * @retval None
  */
static inline void clear_bits(volatile uint32_t* reg, uint32_t mask){
	*reg &= ~mask;
}

/**
  * @brief  Sets every bit that is 1 in the mask, leaving the other bits
  *         unchanged.
  * @param  reg   Pointer to the register or variable to modify.
  * @param  mask  Bits to set, in position.
  * @retval None
  */
static inline void set_bits(volatile uint32_t* reg, uint32_t mask){
	*reg |= mask;
}

/**
  * @brief  Flips every bit that is 1 in the mask, leaving the other bits
  *         unchanged.
  * @param  reg   Pointer to the register or variable to modify.
  * @param  mask  Bits to toggle, in position.
  * @retval None
  */
static inline void toggle_bits(volatile uint32_t* reg, uint32_t mask){
	*reg ^= mask;
}

/**
  * @brief  Writes a value into a multi-bit field: clears the field, then puts
  *         the shifted value in. Bits outside the field are unchanged.
  * @param  reg             Pointer to the register or variable to modify.
  * @param  new_value_mask  Field mask in position, e.g. 0x30 for bits 4-5.
  * @param  new_value       Value to write, not shifted (e.g. 1, not 0x10).
  *                         Bits that do not fit in the field are dropped, so
  *                         a value that is too large cannot change
  *                         neighboring bits.
  * @param  new_value_pos   Bit number of the field's lowest bit (0-31);
  *                         must match new_value_mask.
  * @retval None
  * @code
  *   // PA5 as general-purpose output (MODER5 = 01)
  *   write_bits(&GPIOA->MODER, GPIO_MODER_MODER5_Msk, GPIO_MODER_MODER5_Pos, 1u);
  * @endcode
  */
static inline void write_bits(volatile uint32_t* reg, uint32_t new_value_mask, uint32_t new_value_pos, uint32_t new_value){
	*reg = (*reg & ~new_value_mask) | ((new_value << new_value_pos) & new_value_mask);
}

#endif /* BIT_MANIPULATION_H */
