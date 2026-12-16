/**
  * @file    test_main.c
  * @brief   Runs every unit test. The same files build two ways, unchanged:
  *          - Keil "Tests" target, run in the uVision simulator. Read the g_*
  *            variables (test_check.h) in a Watch window.
  *          - On a PC with gcc, from the project folder:
  *              gcc -std=c11 -Wall -Wextra -Wconversion -Wsign-conversion
  *                  -Wshadow -Wpedantic -I Core/Inc -I Tests
  *                  Tests/test_main.c Tests/test_check.c
  *                  Tests/test_bit_manipulation.c Tests/test_ring_buffer.c
  *                  Core/Src/ring_buffer.c -o run_tests
  *            Add -fsanitize=address,undefined on Linux or WSL. It prints every
  *            failure and returns non-zero if any check failed.
  */

#include "test_check.h"

#ifndef __ARMCC_VERSION
#include <stdio.h>
#endif

int main(void)
{
	run_bit_manipulation_tests();
	run_ring_buffer_tests();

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
