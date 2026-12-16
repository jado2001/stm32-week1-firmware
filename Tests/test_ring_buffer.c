/**
  * @file    test_ring_buffer.c
  * @brief   Unit tests for ring_buffer.h / ring_buffer.c (Week 1, task 3).
  *
  *          Covers the cases the exercise asks for:
  *          1. Getting from an empty buffer fails cleanly.
  *          2. Filling to capacity and draining preserves FIFO order.
  *          3. Wrapping around many times, including the 32-bit overflow of
  *             the free-running indices.
  *          4. The chosen overflow behavior: reject the new byte and count it.
  *          5. A randomized comparison against a simple reference model.
  *
  *          How to build and run: see test_main.c.
  */

#include <stdbool.h>
#include <stdint.h>
#include "ring_buffer.h"
#include "test_check.h"

/* A value that no test stores, to see whether get() wrote to its output. */
#define UNTOUCHED 0xEEu

/* Static, not on the stack: the target's stack is only 1 KB. */
static RingBuffer rb;

/* Checks the three "how full is it" functions against the expected count. */
static void check_count(uint32_t expected)
{
	CHECK_EQ(ring_buffer_count(&rb), expected);
	CHECK_EQ(ring_buffer_is_empty(&rb), (expected == 0u));
	CHECK_EQ(ring_buffer_is_full(&rb), (expected == RING_BUFFER_SIZE));
}

/* ---- 1. Getting from an empty buffer -------------------------------------- */

static void test_empty(void)
{
	uint8_t byte = UNTOUCHED;

	/* start from garbage, so this also shows that init() clears everything */
	rb.head = 123u;
	rb.tail = 45u;
	rb.dropped = 6u;
	ring_buffer_init(&rb);
	check_count(0u);
	CHECK_EQ(rb.dropped, 0u);

	CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Empty);
	CHECK_EQ(byte, UNTOUCHED);
	check_count(0u);

	/* the failed get must not have moved anything: the next byte comes out right */
	CHECK_EQ(ring_buffer_put(&rb, 0x5Au), RingBufferStatus_Ok);
	check_count(1u);
	CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Ok);
	CHECK_EQ(byte, 0x5Au);

	/* empty again after having been used */
	byte = UNTOUCHED;
	CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Empty);
	CHECK_EQ(byte, UNTOUCHED);
	check_count(0u);
}

/* ---- 2. Fill to capacity, then drain -------------------------------------- */

static void test_fill_and_drain(void)
{
	uint8_t byte = UNTOUCHED;

	ring_buffer_init(&rb);
	for (uint32_t i = 0u; i < RING_BUFFER_SIZE; i++) {
		CHECK_EQ(ring_buffer_put(&rb, (uint8_t)(i + 1u)), RingBufferStatus_Ok);
		check_count(i + 1u);
	}
	for (uint32_t i = 0u; i < RING_BUFFER_SIZE; i++) {
		CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Ok);
		CHECK_EQ(byte, (uint8_t)(i + 1u));
		check_count(RING_BUFFER_SIZE - 1u - i);
	}
	CHECK_EQ(rb.dropped, 0u);
}

/* ---- 3. Wrapping around --------------------------------------------------- */

static void test_wrap_array(void)
{
	uint8_t byte = UNTOUCHED;
	uint8_t next_in = 0u;
	uint8_t next_out = 0u;

	/* 5 in, 5 out. 5 doesn't divide 64, so the wrap falls at every position
	   inside a group. 1000 rounds go around the array about 78 times. */
	ring_buffer_init(&rb);
	for (uint32_t round = 0u; round < 1000u; round++) {
		for (uint32_t i = 0u; i < 5u; i++) {
			CHECK_EQ(ring_buffer_put(&rb, next_in), RingBufferStatus_Ok);
			next_in++;
		}
		check_count(5u);
		for (uint32_t i = 0u; i < 5u; i++) {
			CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Ok);
			CHECK_EQ(byte, next_out);
			next_out++;
		}
		check_count(0u);
	}
}

/* Fills and drains the buffer with the indices starting at "start". */
static void check_wrap_from(uint32_t start)
{
	uint8_t byte = UNTOUCHED;

	ring_buffer_init(&rb);
	rb.head = start;
	rb.tail = start;
	check_count(0u);

	for (uint32_t i = 0u; i < RING_BUFFER_SIZE; i++) {
		CHECK_EQ(ring_buffer_put(&rb, (uint8_t)(i + 100u)), RingBufferStatus_Ok);
		check_count(i + 1u);
	}
	CHECK_EQ(rb.head, start + RING_BUFFER_SIZE);
	CHECK_EQ(ring_buffer_put(&rb, UNTOUCHED), RingBufferStatus_Full);

	for (uint32_t i = 0u; i < RING_BUFFER_SIZE; i++) {
		CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Ok);
		CHECK_EQ(byte, (uint8_t)(i + 100u));
	}
	check_count(0u);
	CHECK_EQ(rb.tail, start + RING_BUFFER_SIZE);
}

static void test_wrap_index_overflow(void)
{
	/* 10 bytes before the indices overflow from 0xFFFFFFFF to 0, which leaves head
	   smaller than tail. Reaching this point for real would take 2^32 bytes, about
	   4 days at 115200 baud. */
	check_wrap_from(0xFFFFFFF6u);

	/* 10 bytes before 0x7FFFFFFF. Nothing special for unsigned indices, but this is
	   where signed ones would turn negative and break the full check. */
	check_wrap_from(0x7FFFFFF6u);
}

/* ---- 4. Overflow: reject the new byte, count it --------------------------- */

static void test_overflow(void)
{
	uint8_t byte = UNTOUCHED;

	ring_buffer_init(&rb);
	for (uint32_t i = 0u; i < RING_BUFFER_SIZE; i++) {
		CHECK_EQ(ring_buffer_put(&rb, (uint8_t)i), RingBufferStatus_Ok);
	}
	for (uint32_t i = 1u; i <= 10u; i++) {
		CHECK_EQ(ring_buffer_put(&rb, UNTOUCHED), RingBufferStatus_Full);
		CHECK_EQ(rb.dropped, i);
		check_count(RING_BUFFER_SIZE);
	}

	/* freeing one slot makes room for exactly one byte */
	CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Ok);
	CHECK_EQ(byte, 0u);
	CHECK_EQ(ring_buffer_put(&rb, 0xA5u), RingBufferStatus_Ok);
	CHECK_EQ(ring_buffer_put(&rb, UNTOUCHED), RingBufferStatus_Full);
	CHECK_EQ(rb.dropped, 11u);

	/* the old bytes are intact and in order, and no rejected byte got in */
	for (uint32_t i = 1u; i < RING_BUFFER_SIZE; i++) {
		CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Ok);
		CHECK_EQ(byte, (uint8_t)i);
	}
	CHECK_EQ(ring_buffer_get(&rb, &byte), RingBufferStatus_Ok);
	CHECK_EQ(byte, 0xA5u);
	check_count(0u);

	/* draining doesn't clear the counter, init() does */
	CHECK_EQ(rb.dropped, 11u);
	ring_buffer_init(&rb);
	CHECK_EQ(rb.dropped, 0u);
}

/* ---- 5. Random operations against a reference model ----------------------- */

/* The model is a plain array whose oldest byte is always model[0]. A get shifts
   everything down by one. Slow, but with no indices to get wrong. */
static uint8_t  model[RING_BUFFER_SIZE];
static uint32_t model_count;
static uint32_t model_dropped;

static RingBufferStatus model_put(uint8_t byte)
{
	if (model_count == RING_BUFFER_SIZE) {
		model_dropped++;
		return RingBufferStatus_Full;
	}
	model[model_count] = byte;
	model_count++;
	return RingBufferStatus_Ok;
}

static RingBufferStatus model_get(uint8_t *byte)
{
	if (model_count == 0u) {
		return RingBufferStatus_Empty;
	}
	*byte = model[0];
	for (uint32_t i = 1u; i < model_count; i++) {
		model[i - 1u] = model[i];
	}
	model_count--;
	return RingBufferStatus_Ok;
}

/* xorshift32 pseudo-random generator. The seed is fixed, so a failure can be
   reproduced exactly. */
static uint32_t random_state = 0x12345678u;

static uint32_t random_next(void)
{
	random_state ^= random_state << 13;
	random_state ^= random_state >> 17;
	random_state ^= random_state << 5;
	return random_state;
}

static void test_random(void)
{
	uint32_t times_full = 0u;
	uint32_t times_empty = 0u;

	ring_buffer_init(&rb);
	model_count = 0u;
	model_dropped = 0u;

	for (uint32_t step = 0u; step < 20000u; step++) {
		uint32_t const r = random_next();
		/* Alternate between phases with mostly puts (3 in 4) and mostly gets, so
		   the buffer keeps travelling between full and empty. */
		bool const mostly_puts = ((step / 256u) & 1u) == 0u;
		bool const is_put = ((r & 3u) != 0u) == mostly_puts;

		if (is_put) {
			uint8_t const byte = (uint8_t)(r >> 8);
			RingBufferStatus const expected = model_put(byte);
			CHECK_EQ(ring_buffer_put(&rb, byte), expected);
			if (expected == RingBufferStatus_Full) {
				times_full++;
			}
		} else {
			uint8_t expected_byte = UNTOUCHED;
			uint8_t byte = UNTOUCHED;
			RingBufferStatus const expected = model_get(&expected_byte);
			CHECK_EQ(ring_buffer_get(&rb, &byte), expected);
			CHECK_EQ(byte, expected_byte);
			if (expected == RingBufferStatus_Empty) {
				times_empty++;
			}
		}
		check_count(model_count);
		CHECK_EQ(rb.dropped, model_dropped);
	}

	/* the run is only worth something if it actually hit both limits */
	CHECK_EQ((times_full > 100u), 1u);
	CHECK_EQ((times_empty > 100u), 1u);
}

/* ---- Entry point, called by test_main.c ----------------------------------- */

void run_ring_buffer_tests(void)
{
	test_empty();
	test_fill_and_drain();
	test_wrap_array();
	test_wrap_index_overflow();
	test_overflow();
	test_random();
}
