// standart library
// project's header
#include "app/dirs/dir.h"

dir_state_t validate_dir(const char *dirpath) { return DIR_OK; }

dir_state_t create_dir(const char *dpath) { return DIR_OK; }

dir_state_t extract_dirpath(char *dirpath, const char *filepath) {
  return DIR_OK;
}

dir_state_t find_index_sep(int *pindex, const char *filepath) { return DIR_OK; }

dir_state_t retrieve_dir_part(char **part, const char *dirpath, int sep_i) {
  return DIR_OK;
}
