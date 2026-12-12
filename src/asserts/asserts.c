// standart library
#include <stdio.h>
#include <string.h>
// project's header
#include "asserts/asserts.h"

assert_t assert_eq_int(int *actual, int *expected, char *fname, int line) {
  if (strncmp(fname, "NULL", strlen(fname) + 1) == 0) {
    fprintf(
        stderr,
        "%s[ERROR] Null-Pointer in %s at line %d, tested function: %s %s%s\n",
        ERROR_CLR, STRINGIFY(fname), line, fname, WARNING_SYM, RESET_CLR);
    return ASSERT_NULL_PTR;
  }

  if (actual == expected) {
    fprintf(stderr, "%s[ERROR] %s and %s the same variable%s%s", ERROR_CLR,
            STRINGIFY(actual), STRINGIFY(expected), WARNING_SYM, RESET_CLR);
    return ASSERT_ERR;
  }

  if (*actual != *expected) {
    fprintf(
        stderr,
        "%s[FAILURE] %s: %d, but %s: %d at line %d, tested function: %s %s%s\n",
        FAILURE_CLR, STRINGIFY(actual), *actual, STRINGIFY(expected), *expected,
        line, fname, CROSS_MARK, RESET_CLR);
    return ASSERT_FAILURE;
  }

  return ASSERT_OK;
}

assert_t assert_eq_str(char *actual, char *expected, int line) {

  if (actual == expected && actual == NULL) {
    return ASSERT_OK;
  }

  if ((actual != NULL && expected != NULL) &&
      strncmp(actual, expected, strlen(actual) + 1) == 0) {
    return ASSERT_OK;
  }

  if (actual == expected) {
    fprintf(stderr, "%s[ERROR] %s and %s the same variable%s%s", ERROR_CLR,
            STRINGIFY(actual), STRINGIFY(expected), WARNING_SYM, RESET_CLR);
    return ASSERT_ERR;
  }

  fprintf(stderr, "%s[FAILURE] %s: %s, but %s: %s at line %d, %s%s\n",
          FAILURE_CLR, STRINGIFY(actual), actual, STRINGIFY(expected), expected,
          line, CROSS_MARK, RESET_CLR);
  return ASSERT_FAILURE;
}
