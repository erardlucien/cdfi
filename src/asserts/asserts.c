// standart library
#include <stdio.h>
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

  printf("%s[FAILURE]: epected: %d, but got: %d at line %d, index: %d%s\n",
         FAILURE_CLR, actual, expected, line, index, RESET_CLR);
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

  printf("%s[FAILURE]: epected: %d, but got: %d at line %d, index: %d%s\n",
         FAILURE_CLR, actual, expected, line, index, RESET_CLR);
  return ASSERT_FAILURE;
  /***************************************************************************
    printf("%s[ERROR]: %s == %s at line %d%s\n", ERROR_CLR, actual, expected,
           line, RESET_CLR);
    return ASSERT_UNKNOWN_ERR;
  *****************************************************************************/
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
