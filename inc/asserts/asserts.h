#ifndef MY_ASSERT_H_
#define MY_ASSERT_H_
// standart library
#include <stdbool.h>
// project's header
#include "app/dirs/dir.h"

#define SUCCESS_CLR "\033[38;5;46m"
#define FAILURE_CLR "\033[38;5;196m"
#define ERROR_CLR "\033[38;5;226m"
#define RESET_CLR "\033[0m"

typedef enum {
  ASSERT_OK = 0,
  ASSERT_NULL_PTR = -1,
  ASSERT_UNKNOWN_ERR = -2,
  ASSERT_FAILURE = -4,
  ASSERT_ERR = -5,
} assert_t;

typedef struct {
  int err_count;
  int fail_count;
  int succ_count;
} assert_counter_t;

typedef struct {
  dir_t actual;
  dir_t expected;
} assert_dir_t;

#define ASSERT_EQ_DIR(actual, expected, index)                                 \
  assert_eq_dir(((actual) == (expected)), actual, expected, __LINE__, index)

extern assert_t assert_eq_dir(bool expression, dir_t actual, dir_t expected,
                              int line, int index);
extern void count_assert(assert_counter_t *pcounter, assert_t res);
#endif // !MY_ASSERT_H_
