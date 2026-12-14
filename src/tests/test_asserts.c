// standart library
#include <stdio.h>
#include <string.h>
// project's header
#include "dirs/dir.h"
#include "files/file.h"
#include "invalid/invalid.h"
#include "tests/test_asserts.h"

tst_assert_t assert_eq_enum(int *actual, int *expected, const char *fname,
                            size_t index, int line, const char *enum_type) {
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
        "%s[ERROR] %s and %s the same variable at line %d, at index: %zu%s%s\n",
        ERROR_CLR, STRINGIFY(actual), STRINGIFY(expected), line, index,
        WARNING_SYM, RESET_CLR);
    return TST_ASSERT_ERR;
  }

  if (*actual != *expected) {
    char *actual_str = NULL;
    char *expected_str = NULL;
    char *enum_type_list[] = {"dir_state_t", "file_state_t", "invalid_state_t"};
    if (strncmp(enum_type, enum_type_list[0], strlen(enum_type) + 1) == 0) {
      convert_dir_state_to_str(*actual, &actual_str);
      convert_dir_state_to_str(*expected, &expected_str);
    } else if (strncmp(enum_type, enum_type_list[1], strlen(enum_type) + 1) ==
               0) {
      convert_file_state_to_str(*actual, &actual_str);
      convert_file_state_to_str(*expected, &expected_str);
    } else if (strncmp(enum_type, enum_type_list[2], strlen(enum_type) + 1) ==
               0) {
      invalid_state_to_str(*actual, &actual_str);
      invalid_state_to_str(*expected, &expected_str);
    }

    if (actual_str == NULL) {
      fprintf(stderr, "%s[ERROR] Unknown value in actual: %d%s%s\n", ERROR_CLR,
              *actual, WARNING_SYM, RESET_CLR);
    }
    if (expected_str == NULL) {
      fprintf(stderr, "%s[ERROR] Unknown value in expected: %d%s%s\n",
              ERROR_CLR, *expected, WARNING_SYM, RESET_CLR);
    }
    fprintf(stderr,
            "%s[FAILURE] %s: %s, but %s: %s at line %d, at index: %zu, tested "
            "function: "
            "%s %s%s\n",
            FAILURE_CLR, STRINGIFY(actual), actual_str, STRINGIFY(expected),
            expected_str, line, index, fname, CROSS_MARK, RESET_CLR);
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
        "%s[ERROR] %s and %s the same variable at line %d, at index: %zu%s%s\n",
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

tst_assert_t assert_eq_int(int *actual, int *expected, size_t index, int line) {

  if (actual == expected && actual == NULL) {
    return TST_ASSERT_OK;
  }

  if ((actual != NULL && expected != NULL) && *actual == *expected) {
    return TST_ASSERT_OK;
  }

  if (actual == expected) {
    fprintf(
        stderr,
        "%s[ERROR] %s and %s the same variable at line %d, at index: %zu%s%s\n",
        ERROR_CLR, STRINGIFY(actual), STRINGIFY(expected), line, index,
        WARNING_SYM, RESET_CLR);
    return TST_ASSERT_ERR;
  }

  fprintf(stderr,
          "%s[FAILURE] %s: %d, but %s: %d at line %d, at index: %zu,%s%s\n",
          FAILURE_CLR, STRINGIFY(actual), *actual, STRINGIFY(expected),
          *expected, line, index, CROSS_MARK, RESET_CLR);
  return TST_ASSERT_FAILURE;
}

void count_assert(assert_counter_t *pcounter, tst_assert_t res) {
  switch (res) {
  case TST_ASSERT_OK:
    ++pcounter->succ_count;
    ++pcounter->test_count;
    break;
  case TST_ASSERT_FAILURE:
    ++pcounter->fail_count;
    ++pcounter->test_count;
    break;
  default:
    ++pcounter->err_count;
    ++pcounter->test_count;
    break;
  }
}
