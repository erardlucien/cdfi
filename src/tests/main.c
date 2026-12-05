// standart library
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
// project's header
#include "app/dirs/dir.h"
#include "app/files/file.h"
#include "asserts/asserts.h"

int main(void) {
  assert_dir_state_t assert_dir[] = {{validate_dir("?"), DIR_INVALID},
                                     {validate_dir(NULL), DIR_NULL_POINTER},
                                     {validate_dir("/"), DIR_OK},
                                     {validate_dir("+"), DIR_INVALID},
                                     {validate_dir("m"), DIR_OK},
                                     {validate_dir(".m"), DIR_OK},
                                     {validate_dir("/?m"), DIR_INVALID},
                                     {validate_dir("/.m"), DIR_OK}};
  assert_counter_t counter = {0, 0, 0};
  for (int i = 0; i < sizeof(assert_dir) / sizeof(assert_dir[i]); ++i) {
    assert_t res =
        ASSERT_EQ_DIR(assert_dir[i].actual, assert_dir[i].expected, i);
    count_assert(&counter, res);
  }

  assert_f_state_t assert_file[] = {
      {validate_filename(NULL), FILE_NULL_POINTER},
      {validate_filename(".m.txt"), FILE_INVALID},
      {validate_filename("+.txt"), FILE_INVALID},
      {validate_filename("."), FILE_INVALID},
      {validate_filename("Makefile"), FILE_OK}};
  for (int i = 0; i < sizeof(assert_dir) / sizeof(assert_dir[i]); ++i) {
    assert_t res =
        ASSERT_EQ_DIR(assert_dir[i].actual, assert_dir[i].expected, i);
    count_assert(&counter, res);
  }

  if (counter.fail_count == 0 && counter.err_count == 0) {
    printf("%s All passed!%s\n", SUCCESS_CLR, RESET_CLR);
  }
  printf("Passed: %s%d%s, Failure: %s%d%s, Error: %s%d%s\n", SUCCESS_CLR,
         counter.succ_count, RESET_CLR, FAILURE_CLR, counter.fail_count,
         RESET_CLR, ERROR_CLR, counter.err_count, RESET_CLR);
  if (counter.fail_count > 0 || counter.err_count > 0) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
