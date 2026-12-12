// standart library
#include <stdio.h>
#include <string.h>
// project's header
#include "tests/test_asserts.h"

tst_assert_t assert_eq_int(int *actual, int *expected, char *fname,
                           size_t index, int line) {
  if (strncmp(fname, "NULL", strlen(fname) + 1) == 0) {
    fprintf(stderr,
            "%s[ERROR] Null-Pointer in %s at line %d, at index: %zu, tested "
            "function: "
            "%s %s%s\n",
            ERROR_CLR, STRINGIFY(fname), line, index, fname, WARNING_SYM,
            RESET_CLR);
    return TST_ASSERT_NULL_PTR;
  }

  if (actual == expected) {
    fprintf(
        stderr,
        "%s[ERROR] %s and %s the same variable at line %d, at index: %zu%s%s",
        ERROR_CLR, STRINGIFY(actual), STRINGIFY(expected), line, index,
        WARNING_SYM, RESET_CLR);
    return TST_ASSERT_ERR;
  }

  if (*actual != *expected) {
    fprintf(stderr,
            "%s[FAILURE] %s: %d, but %s: %d at line %d, at index: %zu, tested "
            "function: "
            "%s %s%s\n",
            FAILURE_CLR, STRINGIFY(actual), *actual, STRINGIFY(expected),
            *expected, line, index, fname, CROSS_MARK, RESET_CLR);
    return TST_ASSERT_FAILURE;
  }

  return TST_ASSERT_OK;
}

tst_assert_t assert_eq_str(char *actual, char *expected, size_t index,
                           int line) {

  if (actual == expected && actual == NULL) {
    return TST_ASSERT_OK;
  }

  if ((actual != NULL && expected != NULL) &&
      strncmp(actual, expected, strlen(actual) + 1) == 0) {
    return TST_ASSERT_OK;
  }

  if (actual == expected) {
    fprintf(
        stderr,
        "%s[ERROR] %s and %s the same variable at line %d, at index: %zu%s%s",
        ERROR_CLR, STRINGIFY(actual), STRINGIFY(expected), line, index,
        WARNING_SYM, RESET_CLR);
    return TST_ASSERT_ERR;
  }

  fprintf(stderr,
          "%s[FAILURE] %s: %s, but %s: %s at line %d, at index: %zu,%s%s\n",
          FAILURE_CLR, STRINGIFY(actual), actual, STRINGIFY(expected), expected,
          line, index, CROSS_MARK, RESET_CLR);
  return TST_ASSERT_FAILURE;
}

void count_assert(assert_counter_t *pcounter, tst_assert_t res) {
  switch (res) {
  case TST_ASSERT_OK:
    ++pcounter->succ_count;
    break;
  case TST_ASSERT_FAILURE:
    ++pcounter->fail_count;
    break;
  default:
    ++pcounter->err_count;
    break;
  }
}
