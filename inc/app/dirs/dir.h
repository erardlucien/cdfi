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
} dir_state_t;

dir_state_t validate_dir(const char *dirpath);
dir_state_t create_dir(const char *dirpath);
dir_state_t extract_dirpath(char *dirpath, const char *filepath);
dir_state_t retrieve_dir_part(char *part, char *copy_dirpath);
#endif // !DIR_H_
