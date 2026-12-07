// standart library
#include <stdio.h>
#include <string.h>
// project's header
#include "app/files/file.h"
#include "asserts/asserts.h"

assert_t assert_eq_dir(bool expression, dir_state_t actual,
                       dir_state_t expected, int line, int index) {

  if (expression) {
    printf("%s[PASSED]: %d == %d at line %d, index: %d%s\n", SUCCESS_CLR,
           actual, expected, line, index, RESET_CLR);
    return ASSERT_OK;
  }

  printf("%s[FAILURE]: expected: %d, but got: %d at line %d, index: %d%s\n",
         FAILURE_CLR, expected, actual, line, index, RESET_CLR);
  return ASSERT_FAILURE;
  /***************************************************************************
    printf("%s[ERROR]: %s == %s at line %d%s\n", ERROR_CLR, actual, expected,
           line, RESET_CLR);
    return ASSERT_UNKNOWN_ERR;
  *****************************************************************************/
}

assert_t assert_eq_file(bool expression, file_state_t actual,
                        file_state_t expected, int line, int index) {

  if (expression) {
    printf("%s[PASSED]: %d == %d at line %d, index: %d%s\n", SUCCESS_CLR,
           actual, expected, line, index, RESET_CLR);
    return ASSERT_OK;
  }

  printf("%s[FAILURE]: expected: %d, but got: %d at line %d, index: %d%s\n",
         FAILURE_CLR, expected, actual, line, index, RESET_CLR);
  return ASSERT_FAILURE;
  /***************************************************************************
    printf("%s[ERROR]: %s == %s at line %d%s\n", ERROR_CLR, actual, expected,
           line, RESET_CLR);
    return ASSERT_UNKNOWN_ERR;
  *****************************************************************************/
}

assert_t assert_eq_str(char *actual, char *expected, int line, int index) {
  if (actual == NULL && expected == actual) {
    printf("%s[PASSED]: Null-Pointer-Comparison at line %d, index: %d%s\n",
           SUCCESS_CLR, line, index, RESET_CLR);
    return ASSERT_OK;
  }

  if ((actual == NULL || expected == NULL) && actual != expected) {
    printf("%s[ERROR]: Null-Pointer at line %d, index: %d%s\n", ERROR_CLR, line,
           index, RESET_CLR);
    return ASSERT_NULL_PTR;
  }
  if (strncmp(actual, expected, strlen(actual) + 1) == 0) {

    printf("%s[PASSED]: %s == %s at line %d, index: %d%s\n", SUCCESS_CLR,
           actual, expected, line, index, RESET_CLR);
    return ASSERT_OK;
  }

  printf("%s[FAILURE]: expected: %s, but got: %s at line %d, index: %d%s\n",
         FAILURE_CLR, expected, actual, line, index, RESET_CLR);
  return ASSERT_FAILURE;
}

assert_t assert_eq_ival(int actual, int expected, int line, int index) {
  if (actual == expected) {

    printf("%s[PASSED]: %d == %d at line %d, index: %d%s\n", SUCCESS_CLR,
           actual, expected, line, index, RESET_CLR);
    return ASSERT_OK;
  }

  printf("%s[FAILURE]: expected: %d, but got: %d at line %d, index: %d%s\n",
         FAILURE_CLR, expected, actual, line, index, RESET_CLR);
  return ASSERT_FAILURE;
}

void count_assert(assert_counter_t *pcounter, assert_t res) {
  switch (res) {
  case ASSERT_OK:
    ++pcounter->succ_count;
    break;
  case ASSERT_FAILURE:
    ++pcounter->fail_count;
    break;
  default:
    ++pcounter->err_count;
    break;
  }
}
