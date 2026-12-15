// standart library
#include <stdlib.h>
// project's header
#include "dirs/dir.h"

dir_state_t validate_dir(const char *dirpath) { return DIR_OK; }

dir_state_t create_dir(const char *dpath) { return DIR_OK; }

dir_state_t extract_dirpath(char **dirpath, const char *filepath) {
  if (filepath == NULL) {
    return DIR_NULL_POINTER;
  }
  return DIR_OK;
}

dir_state_t find_index_sep(int *pindex, const char *filepath) { return DIR_OK; }

dir_state_t retrieve_dir_part(char **part, const char *dirpath, int sep_i) {
  return DIR_OK;
}

void convert_dir_state_to_str(dir_state_t state, char **pstr) {
  switch (state) {
  case DIR_OK:
    *pstr = DIR_STR(DIR_OK);
    break;
  case DIR_INVALID:
    *pstr = DIR_STR(DIR_INVALID);
    break;
  case DIR_NULL_POINTER:
    *pstr = DIR_STR(DIR_NULL_POINTER);
    break;
  case DIR_EXIST_ALREADY:
    *pstr = DIR_STR(DIR_EXIST_ALREADY);
    break;
  case DIR_SEP_NOT_FOUND:
    *pstr = DIR_STR(DIR_SEP_NOT_FOUND);
    break;
  case DIR_UNKNOW_ERROR:
    *pstr = DIR_STR(DIR_UNKNOW_ERROR);
    break;
  }
}
