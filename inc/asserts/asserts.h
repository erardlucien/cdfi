#ifndef MY_ASSERT_H_
#define MY_ASSERT_H_

#define SUCCESS_CLR "\033[38;5;46m"
#define FAILURE_CLR "\033[38;5;196m"
#define ERROR_CLR "\033[38;5;226m"
#define RESET_CLR "\033[0m"
#define CHECK_MARK "\xE2\x9C\x94"
#define CROSS_MARK "\xE2\x9C\x96"
#define WARNING_SYM "\xE2\x9A\xA0"

typedef enum {
  ASSERT_OK = 0,
  ASSERT_NULL_PTR = -1,
  ASSERT_UNKNOWN_ERR = -2,
  ASSERT_FAILURE = -4,
  ASSERT_ERR = -5,
} assert_t;

typedef void (*fptr)(void);

#define STRINGIFY(val) #val
#define DSTRINGIFY(val) STRINGIFY((val))

#define ASSERT_EQ_INT(actual, expected, fn)                                    \
  assert_eq_int((int *)(actual), (int *)(expected),                            \
                (fn == NULL ? "NULL" : #fn), __LINE__)

assert_t assert_eq_int(int *actual, int *expected, char *fname, int line);

#define ASSERT_EQ_STR(actual, expected)                                        \
  assert_eq_str((char *)(actual), (char *)(expected), __LINE__)

assert_t assert_eq_str(char *actual, char *expected, int line);

#endif // !MY_ASSERT_H_
