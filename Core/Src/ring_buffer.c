#include "ring_buffer.h"

/* Public functions */

void ring_buffer_init(RingBuffer* const rb)
{
	rb->head = 0u;
	rb->tail = 0u;
	rb->dropped = 0u;
	// data[] doesn't need clearing: only slots between tail and head are ever read.
}

RingBufferStatus ring_buffer_put(RingBuffer* const rb, uint8_t const byte)
{
	// head is volatile, so each mention of rb->head would be a new read from memory. 
	// Only "put" changes head, so the copy can't go stale, and the function uses the same value throughout.
	uint32_t const head = rb->head;

	if ((head - rb->tail) >= RING_BUFFER_SIZE){ // "Is the ring buffer full?"
		// Not atomic (read, add, write), but safe: only the producer writes "dropped".
		rb->dropped = rb->dropped + 1u;
		return RingBufferStatus_Full;
	}

	// The order matters: fill the slot first, then announce it by moving head.
	rb->data[head & RING_BUFFER_MASK] = byte;
	rb->head = head + 1u;
	return RingBufferStatus_Ok;
}

RingBufferStatus ring_buffer_get(RingBuffer* const rb, uint8_t* const byte)
{
	// Only this side writes tail, so one read is enough: it can't change in between.
	uint32_t const tail = rb->tail;

	if (rb->head == tail){
		return RingBufferStatus_Empty;
	}

	// The order matters: read the byte first, then give the slot back by moving tail.
	*byte = rb->data[tail & RING_BUFFER_MASK];
	rb->tail = tail + 1u;
	return RingBufferStatus_Ok;
}

uint32_t ring_buffer_count(const RingBuffer* const rb)
{
	// Two separate statements, because C doesn't define which operand of "-" is read
	// first, and volatile accesses should have a known order.
	uint32_t const head = rb->head;
	uint32_t const tail = rb->tail;
	return head - tail;
}

bool ring_buffer_is_empty(const RingBuffer* const rb)
{
	return ring_buffer_count(rb) == 0u;
}

bool ring_buffer_is_full(const RingBuffer* const rb)
{
	return ring_buffer_count(rb) >= RING_BUFFER_SIZE;
}
