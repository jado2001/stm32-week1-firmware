/**
  * @file    test_bit_manipulation.c
  * @brief   Unit tests for Core/Inc/bit_manipulation.h (Week 1, task 1).
  *
  *          Covers the cases the exercise asks for:
  *          1. Bit 0 and bit 31.
  *          2. A field at the top of the register.
  *          3. A value too large for its field, which must not spill into
  *             neighbouring bits.
  *          4. Setting a bit that is already set, and clearing one that is
  *             already clear.
  *          plus the worked examples from the course notes (reg = 0xB6).
  *
  *          The same file builds two ways, unchanged:
  *          - Keil "Tests" target, run in the uVision simulator. There is no
  *            console, so the results are kept in the g_* variables below:
  *            add them to a Watch window.
  *          - On a PC with gcc (a real host test), from the project folder:
  *              gcc -std=c11 -Wall -Wextra -Wconversion -Wsign-conversion
  *                  -I Core/Inc Tests/test_bit_manipulation.c -o test_bits
  *            It prints every failure and returns non-zero if any failed.
  *
  *          Every check compares the WHOLE 32-bit result, not just the bit
  *          being changed, so a helper that disturbs other bits is caught.
  */

#include <stdint.h>
#include "bit_manipulation.h"

/* __ARMCC_VERSION is defined by the Arm compiler (Keil), not by PC gcc. */
#ifndef __ARMCC_VERSION
#include <stdio.h>
#endif

/* ---- Results (watch these in the Keil debugger) --------------------------- */

volatile uint32_t g_tests_run;      /* number of checks executed              */
volatile uint32_t g_tests_failed;   /* number of checks that failed           */
volatile uint32_t g_fail_line;      /* source line of the FIRST failed check  */
volatile uint32_t g_fail_actual;    /* value that check got                   */
volatile uint32_t g_fail_expected;  /* value that check wanted                */
volatile uint32_t g_done;           /* 1 once every test has run              */

/* ---- Check helper --------------------------------------------------------- */

/* A function rather than a macro body, so each argument is evaluated once. */
static void check_eq(uint32_t actual, uint32_t expected, int line)
{
	g_tests_run++;
	if (actual != expected) {
		g_tests_failed++;
		if (g_fail_line == 0u) {
			g_fail_line     = (uint32_t)line;
			g_fail_actual   = actual;
			g_fail_expected = expected;
		}
#ifndef __ARMCC_VERSION
		printf("FAIL %s:%d: got 0x%08lX, expected 0x%08lX\n", __FILE__, line,
		       (unsigned long)actual, (unsigned long)expected);
#endif
	}
}

#define CHECK_EQ(actual, expected) check_eq((actual), (expected), __LINE__)

/* ---- Test fields ---------------------------------------------------------- */

#define TOP_FIELD_POS     28u
#define TOP_FIELD_MASK    (0xFu << TOP_FIELD_POS)    /* bits 31:28 */
#define TOP_BIT_POS       31u
#define TOP_BIT_MASK      (0x1u << TOP_BIT_POS)      /* bit 31     */
#define MID_FIELD_POS     8u
#define MID_FIELD_MASK    (0xFu << MID_FIELD_POS)    /* bits 11:8  */
#define LOW_FIELD_POS     0u
#define LOW_FIELD_MASK    (0x3u << LOW_FIELD_POS)    /* bits 1:0   */
#define MODE_POS          2u
#define MODE_MASK         (0x3u << MODE_POS)         /* bits 3:2 (course notes) */

/* ---- 1. Bit 0 and bit 31 -------------------------------------------------- */

static void test_bit0_and_bit31(void)
{
	uint32_t r;

	/* set: from all zeros only the target bit may become 1 */
	r = 0x00000000u; set_bit(&r, 0u);  CHECK_EQ(r, 0x00000001u);
	r = 0x00000000u; set_bit(&r, 31u); CHECK_EQ(r, 0x80000000u);

	/* clear: from all ones only the target bit may become 0 */
	r = 0xFFFFFFFFu; clear_bit(&r, 0u);  CHECK_EQ(r, 0xFFFFFFFEu);
	r = 0xFFFFFFFFu; clear_bit(&r, 31u); CHECK_EQ(r, 0x7FFFFFFFu);

	/* toggle: flips the bit both ways, and twice gets back to the start */
	r = 0x00000000u;
	toggle_bit(&r, 0u);  CHECK_EQ(r, 0x00000001u);
	toggle_bit(&r, 31u); CHECK_EQ(r, 0x80000001u);
	toggle_bit(&r, 0u);  CHECK_EQ(r, 0x80000000u);
	toggle_bit(&r, 31u); CHECK_EQ(r, 0x00000000u);

	r = 0xFFFFFFFFu;
	toggle_bit(&r, 31u); CHECK_EQ(r, 0x7FFFFFFFu);
	toggle_bit(&r, 0u);  CHECK_EQ(r, 0x7FFFFFFEu);

	/* test: must return exactly 0 or 1, never 0x80000000 */
	CHECK_EQ(test_bit(0x00000001u, 0u),  1u);
	CHECK_EQ(test_bit(0xFFFFFFFEu, 0u),  0u);
	CHECK_EQ(test_bit(0x80000000u, 31u), 1u);
	CHECK_EQ(test_bit(0x7FFFFFFFu, 31u), 0u);
	CHECK_EQ(test_bit(0x80000000u, 0u),  0u);   /* looks at the right bit */
	CHECK_EQ(test_bit(0x00000001u, 31u), 0u);
}

/* ---- 2. A field at the top of the register -------------------------------- */

static void test_field_at_top(void)
{
	uint32_t r;

	/* write into an empty register, then read it back */
	r = 0x00000000u;
	write_bits(&r, TOP_FIELD_MASK, TOP_FIELD_POS, 0xAu);
	CHECK_EQ(r, 0xA0000000u);
	CHECK_EQ(read_bits(r, TOP_FIELD_MASK, TOP_FIELD_POS), 0xAu);

	/* write into a full register: the lower 28 bits must stay 1 */
	r = 0xFFFFFFFFu;
	write_bits(&r, TOP_FIELD_MASK, TOP_FIELD_POS, 0x5u);
	CHECK_EQ(r, 0x5FFFFFFFu);
	CHECK_EQ(read_bits(r, TOP_FIELD_MASK, TOP_FIELD_POS), 0x5u);

	/* overwrite an existing value: old field bits must be cleared first */
	r = 0xF1234567u;
	write_bits(&r, TOP_FIELD_MASK, TOP_FIELD_POS, 0x3u);
	CHECK_EQ(r, 0x31234567u);

	/* read only sees the field, whatever is below it */
	CHECK_EQ(read_bits(0x0FFFFFFFu, TOP_FIELD_MASK, TOP_FIELD_POS), 0x0u);
	CHECK_EQ(read_bits(0xF0000000u, TOP_FIELD_MASK, TOP_FIELD_POS), 0xFu);

	/* one-bit field in bit 31 */
	r = 0x12345678u;
	write_bits(&r, TOP_BIT_MASK, TOP_BIT_POS, 1u);
	CHECK_EQ(r, 0x92345678u);
	CHECK_EQ(read_bits(r, TOP_BIT_MASK, TOP_BIT_POS), 1u);
	write_bits(&r, TOP_BIT_MASK, TOP_BIT_POS, 0u);
	CHECK_EQ(r, 0x12345678u);
}

/* ---- 3. A value too large for its field ----------------------------------- */

static void test_value_too_large(void)
{
	uint32_t r;

	/* course-notes example: mode = 5 (101) into the 2-bit MODE field.
	   Bit 4 belongs to another field and must stay 0. */
	r = 0xA2u;
	write_bits(&r, MODE_MASK, MODE_POS, 5u);
	CHECK_EQ(r, 0xA6u);                                  /* not 0xB6 */
	CHECK_EQ(read_bits(r, MODE_MASK, MODE_POS), 1u);     /* 5 & 0x3  */

	/* every bit of the value set: only the 4 field bits may change */
	r = 0x00000000u;
	write_bits(&r, MID_FIELD_MASK, MID_FIELD_POS, 0xFFFFFFFFu);
	CHECK_EQ(r, 0x00000F00u);

	/* one bit too big (0x10 needs 5 bits): the field becomes 0 and the
	   neighbour above (bit 12) must keep its 1 */
	r = 0xFFFFFFFFu;
	write_bits(&r, MID_FIELD_MASK, MID_FIELD_POS, 0x10u);
	CHECK_EQ(r, 0xFFFFF0FFu);

	/* top field: extra bits fall off the end and nothing below changes */
	r = 0x00000000u;
	write_bits(&r, TOP_FIELD_MASK, TOP_FIELD_POS, 0x1Fu);
	CHECK_EQ(r, 0xF0000000u);

	r = 0x0ABCDEF0u;
	write_bits(&r, TOP_FIELD_MASK, TOP_FIELD_POS, 0xFFFFFFFFu);
	CHECK_EQ(r, 0xFABCDEF0u);

	/* bottom field: must not spill upward into bit 2 */
	r = 0x00000000u;
	write_bits(&r, LOW_FIELD_MASK, LOW_FIELD_POS, 0x7u);
	CHECK_EQ(r, 0x00000003u);
}

/* ---- 4. Setting an already-set bit, clearing an already-clear bit --------- */

static void test_already_set_or_clear(void)
{
	uint32_t r;

	/* bits 0, 15 and 31 already set: setting them again changes nothing */
	r = 0x80008001u;
	set_bit(&r, 0u);  CHECK_EQ(r, 0x80008001u);
	set_bit(&r, 15u); CHECK_EQ(r, 0x80008001u);
	set_bit(&r, 31u); CHECK_EQ(r, 0x80008001u);

	/* bits 0, 15 and 31 already clear: clearing them again changes nothing */
	r = 0x7FFF7FFEu;
	clear_bit(&r, 0u);  CHECK_EQ(r, 0x7FFF7FFEu);
	clear_bit(&r, 15u); CHECK_EQ(r, 0x7FFF7FFEu);
	clear_bit(&r, 31u); CHECK_EQ(r, 0x7FFF7FFEu);

	/* the same call twice in a row gives the same result as once */
	r = 0x00000000u;
	set_bit(&r, 5u);
	set_bit(&r, 5u);
	CHECK_EQ(r, 0x00000020u);
	clear_bit(&r, 5u);
	clear_bit(&r, 5u);
	CHECK_EQ(r, 0x00000000u);

	/* multi-bit versions */
	r = 0x0000FF00u; set_bits(&r, 0x00000F00u);   CHECK_EQ(r, 0x0000FF00u);
	r = 0x00FF00FFu; clear_bits(&r, 0x0000FF00u); CHECK_EQ(r, 0x00FF00FFu);

	/* writing the value a field already holds changes nothing */
	r = 0xA6u;
	write_bits(&r, MODE_MASK, MODE_POS, 1u);
	CHECK_EQ(r, 0xA6u);
}

/* ---- Worked examples from the course notes (each starts at 0xB6) ---------- */

static void test_course_examples(void)
{
	uint32_t r;

	r = 0xB6u; set_bit(&r, 0u);    CHECK_EQ(r, 0xB7u);
	r = 0xB6u; clear_bit(&r, 1u);  CHECK_EQ(r, 0xB4u);
	r = 0xB6u; toggle_bit(&r, 7u); CHECK_EQ(r, 0x36u);
	CHECK_EQ(test_bit(0xB6u, 2u), 1u);
	CHECK_EQ(test_bit(0xB6u, 0u), 0u);

	/* MODE field, bits 3:2 */
	CHECK_EQ(read_bits(0xB6u, MODE_MASK, MODE_POS), 1u);
	r = 0xB6u;
	write_bits(&r, MODE_MASK, MODE_POS, 2u);
	CHECK_EQ(r, 0xBAu);
}

/* ---- Remaining multi-bit helpers and volatile access ---------------------- */

static void test_multi_bit_helpers(void)
{
	uint32_t r;
	volatile uint32_t v;   /* behaves like a hardware register */

	r = 0x00000000u; set_bits(&r, 0x30u);   CHECK_EQ(r, 0x00000030u);
	r = 0x0000000Fu; set_bits(&r, 0x30u);   CHECK_EQ(r, 0x0000003Fu);
	r = 0x000000FFu; clear_bits(&r, 0x30u); CHECK_EQ(r, 0x000000CFu);

	r = 0x000000F0u;
	toggle_bits(&r, 0x3Cu); CHECK_EQ(r, 0x000000CCu);
	toggle_bits(&r, 0x3Cu); CHECK_EQ(r, 0x000000F0u);   /* twice = back */

	/* a volatile object, like &GPIOA->ODR, is accepted without a cast */
	v = 0x00000000u;
	set_bit(&v, 5u);
	CHECK_EQ(v, 0x00000020u);
	write_bits(&v, MID_FIELD_MASK, MID_FIELD_POS, 2u);
	CHECK_EQ(v, 0x00000220u);
	CHECK_EQ(test_bit(v, 5u), 1u);
}

/* ---- Entry point ---------------------------------------------------------- */

int main(void)
{
	test_bit0_and_bit31();
	test_field_at_top();
	test_value_too_large();
	test_already_set_or_clear();
	test_course_examples();
	test_multi_bit_helpers();

	g_done = 1u;

#ifdef __ARMCC_VERSION
	/* Nothing to return to on the target: stop here and read the results. */
	while (1) {
	}
#else
	printf("%lu checks, %lu failed\n", (unsigned long)g_tests_run,
	       (unsigned long)g_tests_failed);
	return (g_tests_failed == 0u) ? 0 : 1;
#endif
}
