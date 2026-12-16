/**
  * @file    test_check.c
  * @brief   Check helper and results shared by every test file.
  */

#include "test_check.h"

/* __ARMCC_VERSION is defined by the Arm compiler (Keil), not by PC gcc. */
#ifndef __ARMCC_VERSION
#include <stdio.h>
#endif

volatile uint32_t g_tests_run;
volatile uint32_t g_tests_failed;
const char * volatile g_fail_file;
volatile uint32_t g_fail_line;
volatile uint32_t g_fail_actual;
volatile uint32_t g_fail_expected;
volatile uint32_t g_done;

void check_eq(uint32_t actual, uint32_t expected, const char *file, int line)
{
	g_tests_run = g_tests_run + 1u;
	if (actual != expected) {
		g_tests_failed = g_tests_failed + 1u;
		if (g_fail_line == 0u) {
			g_fail_file     = file;
			g_fail_line     = (uint32_t)line;
			g_fail_actual   = actual;
			g_fail_expected = expected;
		}
#ifndef __ARMCC_VERSION
		printf("FAIL %s:%d: got 0x%08lX, expected 0x%08lX\n", file, line,
		       (unsigned long)actual, (unsigned long)expected);
#endif
	}
}
