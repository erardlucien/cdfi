#ifndef MY_TEST_ASSERT_H_
#define MY_TEST_ASSERT_H_
// standart library
#include <stddef.h>

#define SUCCESS_CLR "\033[38;5;46m"
#define FAILURE_CLR "\033[38;5;196m"
#define ERROR_CLR "\033[38;5;226m"
#define RESET_CLR "\033[0m"
#define CHECK_MARK "\xE2\x9C\x94"
#define CROSS_MARK "\xE2\x9C\x96"
#define WARNING_SYM "\xE2\x9A\xA0"

typedef enum {
  TST_ASSERT_OK = 0,
  TST_ASSERT_NULL_PTR = -1,
  TST_ASSERT_UNKNOWN_ERR = -2,
  TST_ASSERT_FAILURE = -4,
  TST_ASSERT_ERR = -5,
} tst_assert_t;

typedef struct {
  int err_count;
  int fail_count;
  int succ_count;
  int test_count;
} assert_counter_t;

typedef void (*fptr)(void);

#define STRINGIFY(val) #val
#define DSTRINGIFY(val) STRINGIFY((val))

#define TST_ASSERT_EQ_ENUM(actual, expected, fn, index, enum_type)             \
  assert_eq_enum((int *)(actual), (int *)(expected),                           \
                 (fn == NULL ? "NULL" : #fn), (index), __LINE__, #enum_type)

tst_assert_t assert_eq_enum(int *actual, int *expected, const char *fname,
                            size_t index, int line, const char *enum_type);

#define TST_ASSERT_EQ_STR(actual, expected, index)                             \
  assert_eq_str((char *)(actual), (char *)(expected), index, __LINE__)

tst_assert_t assert_eq_str(char *actual, char *expected, size_t index,
                           int line);

#define TST_ASSERT_EQ_INT(actual, expected, index)                             \
  assert_eq_int((int *)(actual), (int *)(expected), index, __LINE__)

tst_assert_t assert_eq_int(int *actual, int *expected, size_t index, int line);

extern void count_assert(assert_counter_t *pcounter, tst_assert_t res);
#endif // !MY_TEST_ASSERT_H_
