/**
  * @file    ring_buffer.h
  * @brief   Fixed-size byte FIFO for one producer and one consumer, for example
  *          an interrupt that stores received bytes and a main loop that reads
  *          them. Pure logic: no hardware access, so it can be unit-tested.
  *
  *          How full and empty are told apart: FREE-RUNNING INDICES
  *          - head counts every byte ever stored, tail every byte ever taken.
  *            They are never wrapped by hand. They are masked only when they
  *            are used to access the array: data[head & RING_BUFFER_MASK].
  *          - stored bytes = head - tail. Empty is 0, full is RING_BUFFER_SIZE.
  *          - This stays correct when head overflows from 0xFFFFFFFF to 0,
  *            because unsigned subtraction in C is modulo 2^32.
  *          - Trade-off: every slot is usable (keeping one slot free would
  *            store only SIZE - 1 bytes), and no variable is written by both
  *            sides (a shared count would be). In exchange, the size MUST be a
  *            power of two, and the raw index values look odd in the debugger:
  *            head = 70 means slot 70 & 63 = 6.
  *
  *          What happens when the buffer is full: THE NEW BYTE IS REJECTED
  *          - The stored bytes are kept, the new one is lost, and "dropped" is
  *            incremented.
  *          - Trade-off: the oldest data survives, not the most recent. The
  *            alternative, overwriting the oldest byte, would make the producer
  *            move tail, which the consumer also writes. Interrupts would then
  *            have to be masked in ring_buffer_get().
  *
  *          Why no interrupt masking is needed (one producer, one consumer,
  *          same CPU core):
  *          - Each variable has a single writer. The producer writes head and
  *            dropped, the consumer writes tail. No update can be lost.
  *          - An aligned 32-bit load or store is one instruction on Cortex-M,
  *            so neither side ever sees a half-written index.
  *          - Each side moves its index LAST: the byte is stored before head
  *            announces it, and read before tail gives its slot back.
  *          - If the other side's index is out of date, the error is always on
  *            the safe side: the consumer may see one byte too few, and the
  *            producer may see one free slot too few. Neither corrupts data.
  *
  *          With two producers (or two consumers) this is no longer true: both
  *          could read the same head and write to the same slot. Each call
  *          would then need a critical section.
  */

#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stdint.h>

/* Public defines */

// Number of bytes the buffer holds. Must be a power of two.
#define RING_BUFFER_SIZE 64u
// For a power of two, SIZE - 1 has all the low bits set (64 - 1 = 0x3F), so
// "index & MASK" gives the same result as "index % SIZE".
#define RING_BUFFER_MASK (RING_BUFFER_SIZE - 1u)

// A power of two has exactly one bit set. Subtracting 1 clears that bit and sets all
// the bits below it, so the two values share no bits. 0 also passes that test, so it
// is excluded separately.
_Static_assert((RING_BUFFER_SIZE != 0u) &&
               ((RING_BUFFER_SIZE & RING_BUFFER_MASK) == 0u),
               "RING_BUFFER_SIZE must be a power of two");

/* Public types */

typedef enum {
	RingBufferStatus_Ok    = 0x0,
	RingBufferStatus_Full  = 0x1,	// put: the byte was rejected and counted as dropped
	RingBufferStatus_Empty = 0x2,	// get: there was nothing to read
} RingBufferStatus;

// The members are public so they can be watched in the debugger and set up by the tests.
// Application code should only use the functions below.
//
// Why each member is volatile:
// - head, tail, dropped: written on one side and read on the other. Without volatile
//   the compiler could keep an old copy in a CPU register.
// - data: volatile only keeps the order between volatile accesses. If data was not
//   volatile, the compiler could move the read of data[] in get() after the write to
//   tail. In this project get() runs in the main loop, which the interrupt can pause:
//   the interrupt would then see the slot as free and overwrite the byte before it was
//   read. It also keeps put() storing the byte before moving head, which matters if the
//   consumer can interrupt the producer (for example a transmit buffer emptied by an
//   interrupt).
typedef struct {
	volatile uint32_t head;		// bytes stored so far, written ONLY by the producer
	volatile uint32_t tail;		// bytes taken so far, written ONLY by the consumer
	volatile uint32_t dropped;	// bytes rejected because full, written ONLY by the producer
	volatile uint8_t data[RING_BUFFER_SIZE];
} RingBuffer;

/* Public functions */
// None of them checks for NULL: every pointer must be valid.

// Empties the buffer and clears the dropped counter. It writes both indices, so call it
// before the producer starts (before the interrupt is enabled).
void ring_buffer_init(RingBuffer* const rb);

// Producer side only. Stores one byte, or rejects and counts it if the buffer is full.
RingBufferStatus ring_buffer_put(RingBuffer* const rb, uint8_t const byte);

// Consumer side only. Takes the oldest byte. If the buffer is empty, *byte is left
// unchanged: check the status before using it.
RingBufferStatus ring_buffer_get(RingBuffer* const rb, uint8_t* const byte);

// These can be called from either side. The answer is a snapshot: the other side may
// change it right after.
uint32_t ring_buffer_count(const RingBuffer* const rb);
bool ring_buffer_is_empty(const RingBuffer* const rb);
bool ring_buffer_is_full(const RingBuffer* const rb);

#endif /* RING_BUFFER_H */
