#ifndef DIR_H_
#define DIR_H_
// standart library
// project's header

typedef enum {
  DIR_SUCCESS = 0,
  DIR_INVALID = -1,
  DIR_NULL_POINTER = -2,
  DIR_EXIST_ALREADY = -3,
  DIR_UNKNOW_ERROR = -4,
} dir_t;

dir_t validate_dir(char *dirpath);
dir_t create_dir(char *dirpath);
#endif // !DIR_H_
