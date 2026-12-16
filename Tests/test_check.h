/**
  * @file    test_check.h
  * @brief   Check helper and results shared by every test file.
  *
  *          The uVision simulator has no console, so the results are kept in
  *          the g_* variables: add them to a Watch window. A pass is
  *          g_done = 1 and g_tests_failed = 0. On a PC, failures are printed.
  */

#ifndef TEST_CHECK_H
#define TEST_CHECK_H

#include <stdint.h>

/* ---- Results (watch these in the Keil debugger) --------------------------- */

extern volatile uint32_t g_tests_run;      /* number of checks executed              */
extern volatile uint32_t g_tests_failed;   /* number of checks that failed           */
extern const char * volatile g_fail_file;  /* source file of the FIRST failed check  */
extern volatile uint32_t g_fail_line;      /* source line of that check              */
extern volatile uint32_t g_fail_actual;    /* value that check got                   */
extern volatile uint32_t g_fail_expected;  /* value that check wanted                */
extern volatile uint32_t g_done;           /* 1 once every test has run              */

/* ---- Check helper --------------------------------------------------------- */

/* A function rather than a macro body, so each argument is evaluated once. */
void check_eq(uint32_t actual, uint32_t expected, const char *file, int line);

#define CHECK_EQ(actual, expected) \
	check_eq((actual), (expected), __FILE__, __LINE__)

/* ---- Test files, called by test_main.c ------------------------------------ */

void run_bit_manipulation_tests(void);
void run_ring_buffer_tests(void);

#endif /* TEST_CHECK_H */
