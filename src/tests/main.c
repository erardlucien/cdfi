// standart library
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
  printf("----Test for validate_dir-----\n");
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
  printf("----Test for validate_filename-----\n");
  for (int i = 0; i < sizeof(assert_dir) / sizeof(assert_dir[i]); ++i) {
    assert_t res =
        ASSERT_EQ_DIR(assert_dir[i].actual, assert_dir[i].expected, i);
    count_assert(&counter, res);
  }

  char *text = NULL;
  char *expected_text = NULL;
  int sep_i = 0;
  assert_retriever_t assert_retriever[] = {
      {&text, "m", "m/d/Makefile", DIR_OK, {1, DIR_OK}},
      {&text, "m/d", "m/d/Makefile", DIR_OK, {3, DIR_OK}},
      {&text, ".", ".", DIR_OK, {0, DIR_OK}},
      {&text, NULL, "m.txt", DIR_INVALID, {0, DIR_SEP_NOT_FOUND}},
      {&text, NULL, NULL, DIR_NULL_POINTER, {0, DIR_NULL_POINTER}}};
  printf("----Test for retrieve_dir_part-----\n");
  for (int i = 0; i < sizeof(assert_retriever) / sizeof(assert_retriever[0]);
       ++i) {
    assert_t res =
        ASSERT_EQ_DIR(find_index_sep(&sep_i, assert_retriever[i].filepath),
                      assert_retriever[i].assert_sep.expected, i);
    count_assert(&counter, res);
    res = ASSERT_EQ_INT_VAL(sep_i,
                            assert_retriever[i].assert_sep.expected_sep_i, i);
    count_assert(&counter, res);
    res = ASSERT_EQ_DIR(retrieve_dir_part(assert_retriever[i].input,
                                          assert_retriever[i].filepath, sep_i),
                        assert_retriever[i].expected, i);
    count_assert(&counter, res);
    if (assert_retriever[i].expected_part != NULL) {
      expected_text = (char *)malloc(
          sizeof(char) * (strlen(assert_retriever[i].expected_part) + 1));
      snprintf(expected_text, strlen(assert_retriever[i].expected_part) + 1,
               "%s", assert_retriever[i].expected_part);
    }
    res = ASSERT_EQ_STR(text, expected_text, i);
    count_assert(&counter, res);
    if (text != NULL) {
      free(text);
    }
    if (expected_text != NULL) {
      free(expected_text);
    }
    text = NULL;
    expected_text = NULL;
  }

  if (counter.fail_count == 0 && counter.err_count == 0) {
    printf("%s All passed!%s\n", SUCCESS_CLR, RESET_CLR);
  }
  printf("Passed: %s%d %s %s, Failure: %s%d %s %s, Error: %s%d %s %s\n",
         SUCCESS_CLR, counter.succ_count, CHECK_MARK, RESET_CLR, FAILURE_CLR,
         counter.fail_count, CROSS_MARK, RESET_CLR, ERROR_CLR,
         counter.err_count, WARNING_SYM, RESET_CLR);
  if (counter.fail_count > 0 || counter.err_count > 0) {
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
