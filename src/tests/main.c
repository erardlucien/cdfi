// standart library
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// project's header
#include "invalid/invalid.h"
#include "tests/test_asserts.h"

#define MY_SIZEOF(list) (sizeof((list)) / sizeof((list[0])))

typedef struct {
  const char **list;
  size_t len;
} list_container_t;

typedef struct {
  invalid_t actual;
  invalid_t expected;
  list_container_t container;
} assert_invalid_t;

#define VA_ARGS_TO_LIST(...)                                                   \
  (const char *[]) { __VA_ARGS__, NULL }

#define COUNT_LIST_ITEM(...)                                                   \
  sizeof((const char *[]){__VA_ARGS__}) / sizeof(const char *)

#define REGISTER_LIST(...)                                                     \
  (list_container_t) {                                                         \
    VA_ARGS_TO_LIST(__VA_ARGS__), COUNT_LIST_ITEM(__VA_ARGS__)                 \
  }

#define LEN(list) (sizeof(list) / sizeof(list[0]))

int main(void) {
  assert_counter_t counter = {0, 0, 0};
  assert_invalid_t invalid_list[] = {
      {{NULL, 0},
       {NULL, 0},
       REGISTER_LIST("main", "main.c", "man.txt", "/home/dummy",
                     "scripts/main.js", "docs/intro")},
      {{NULL, 0}, {NULL, 1}, REGISTER_LIST("+")},
      {{NULL, 0},
       {NULL, 2},
       REGISTER_LIST("", "duplicate/src", "main.js", "docs/intro", "~",
                     "tutorial/index.html", ".m")}};

  tst_assert_t res = TST_ASSERT_OK;

  for (size_t i = 0; i < LEN(invalid_list); ++i) {
    count_invalid(&(invalid_list[i].actual), invalid_list[i].container.len,
                  invalid_list[i].container.list);
    res = TST_ASSERT_EQ_INT(&(invalid_list[i].actual.counter),
                            &(invalid_list[i].expected.counter), count_invalid,
                            i);
    count_assert(&counter, res);
  }

  if (counter.fail_count == 0 && counter.err_count == 0) {
    printf("%s All passed!%s\n", SUCCESS_CLR, RESET_CLR);
  }
  printf("Passed: %s%d %s %s, Failure: %s%d %s %s, Error: %s%d %s %s\n",
         SUCCESS_CLR, counter.succ_count, CHECK_MARK, RESET_CLR, FAILURE_CLR,
         counter.fail_count, CROSS_MARK, RESET_CLR, ERROR_CLR,
         counter.err_count, WARNING_SYM, RESET_CLR);
  return EXIT_SUCCESS;
}
