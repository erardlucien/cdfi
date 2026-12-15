// standart library
#include <stdlib.h>
// project's header
#include "files/file.h"

file_state_t create_file(const char *filepath) { return FILE_OK; }

file_state_t validate_filename(const char *filename) { return FILE_OK; }

file_state_t extract_filename(char **filename, const char *filepath) {
  if (filepath == NULL) {
    return FILE_NULL_POINTER;
  }
  return FILE_OK;
}

void convert_file_state_to_str(file_state_t state, char **pstr) {
  switch (state) {
  case FILE_OK:
    *pstr = FILE_STR(FILE_OK);
    break;
  case FILE_INVALID:
    *pstr = FILE_STR(FILE_INVALID);
    break;
  case FILE_NULL_POINTER:
    *pstr = FILE_STR(FILE_NULL_POINTER);
    break;
  case FILE_UNKNOWN_ERR:
    *pstr = FILE_STR(FILE_UNKNOWN_ERR);
    break;
  default:
    break;
  }
}
