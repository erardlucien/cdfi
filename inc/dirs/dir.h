#ifndef DIR_H_
#define DIR_H_
// standart library
// project's header

typedef struct {
  char **dirpath_list;
  int counter;
} dirt_container_t;

typedef enum {
  DIR_OK = 0,
  DIR_INVALID = -1,
  DIR_NULL_POINTER = -2,
  DIR_EXIST_ALREADY = -3,
  DIR_UNKNOW_ERROR = -4,
  DIR_SEP_NOT_FOUND = -5,
} dir_state_t;

extern dir_state_t validate_dir(const char *dirpath);
extern dir_state_t create_dir(const char *dirpath);
extern dir_state_t extract_dirpath(char **dirpath, const char *filepath);
extern dir_state_t find_index_sep(int *pindex, const char *filepath);
extern dir_state_t retrieve_dir_part(char **part, const char *dirpath,
                                     int sep_i);
#endif // !DIR_H_
