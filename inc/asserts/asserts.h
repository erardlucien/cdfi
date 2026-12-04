#ifndef MY_ASSERT_H_
#define MY_ASSERT_H_
// standart library
#include <stdbool.h>

typedef enum {
  ASSERT_OK = 0,
  ASSERT_NULL_PTR = -1,
  ASSERT_UNKNOW_ERR = -2,
  ASSERT_FAILURE = -4,
  ASSERT_ERR = -5,
} assert_t;

#define ASSERT_EQ(expression)                                                  \
  return assert_eq_impl((expression), #expression, __LINE__)

assert_t assert_eq_impl(bool expression, char *expression_str, int line);
#endif // !MY_ASSERT_H_
