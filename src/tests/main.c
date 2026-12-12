// standart library
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// project's header
#include "dirs/dir.h"
#include "files/file.h"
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

typedef struct {
  dir_state_t actual;
  dir_state_t expected;
} assert_dir_t;

#define VA_ARGS_TO_CLIST(...)                                                  \
  (const char *[]) { __VA_ARGS__, NULL }

#define COUNT_LIST_ITEM(...)                                                   \
  sizeof((const char *[]){__VA_ARGS__}) / sizeof(const char *)

#define REGISTER_LIST(...)                                                     \
  (list_container_t) {                                                         \
    VA_ARGS_TO_CLIST(__VA_ARGS__), COUNT_LIST_ITEM(__VA_ARGS__)                \
  }

#define VA_ARGS_TO_LIST(...)                                                   \
  (char *[]) { __VA_ARGS__, NULL }

#define LEN(list) (sizeof(list) / sizeof(list[0]))

int main(void) {
  assert_counter_t counter = {0, 0, 0};
  assert_invalid_t invalid_list[] = {
      {{NULL, 0},
       {NULL, 0},
       REGISTER_LIST("main", "main.c", "man.txt", "/home/dummy",
                     "scripts/main.js", "docs/intro")},
      {{NULL, 0}, {VA_ARGS_TO_LIST("+"), 1}, REGISTER_LIST("+")},
      {{NULL, 0},
       {VA_ARGS_TO_LIST("~", ".m"), 2},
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

  for (size_t i = 0; i < LEN(invalid_list); ++i) {
    allocate_invalid(&(invalid_list[i].actual));
    for (int j = 0; j < invalid_list[i].container.len; ++j) {
      char *dirpath = NULL;
      char *filename = NULL;
      extract_dirpath(&dirpath, invalid_list[i].container.list[j]);
      extract_filename(&filename, invalid_list[i].container.list[j]);
      if ((dirpath != NULL || filename != NULL) &&
          invalid_list[i].container.list[j] != NULL) {
        if (dirpath == NULL && validate_filename(filename) == FILE_INVALID) {
          insert_invalid(&(invalid_list[i].actual),
                         invalid_list[i].container.list[j]);
        } else if (filename == NULL && validate_dir(dirpath)) {
          insert_invalid(&(invalid_list[i].actual),
                         invalid_list[i].container.list[j]);
        } else if (validate_dir(dirpath) == DIR_INVALID &&
                   validate_filename(filename) == FILE_INVALID) {
          insert_invalid(&(invalid_list[i].actual),
                         invalid_list[i].container.list[j]);
        }
      }
      if (dirpath != NULL) {
        free(dirpath);
      }
      if (filename != NULL) {
        free(filename);
      }
    }
  }

  for (size_t i = 0; i < LEN(invalid_list); ++i) {
    if (invalid_list[i].actual.invalid_paths == NULL) {
      res = TST_ASSERT_EQ_STR(invalid_list[i].actual.invalid_paths,
                              invalid_list[i].expected.invalid_paths, i);
      count_assert(&counter, res);
    } else {
      for (int j = 0; j < invalid_list[i].expected.counter; ++j) {
        char *actual = invalid_list[i].actual.invalid_paths == NULL
                           ? NULL
                           : invalid_list[i].actual.invalid_paths[j];
        res = TST_ASSERT_EQ_STR(actual,
                                invalid_list[i].expected.invalid_paths[j], i);
        count_assert(&counter, res);
      }
      if (invalid_list[i].actual.invalid_paths != NULL) {
        free_invalid(&(invalid_list[i].actual));
      }
    }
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
