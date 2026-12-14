#ifndef FILE_H_
#define FILE_H_
typedef struct {
  char **filepath_list;
  int count;
} file_container_t;

typedef enum {
  FILE_OK = 0,
  FILE_INVALID = -1,
  FILE_UNKNOWN_ERR = -2,
  FILE_NULL_POINTER = -3,
} file_state_t;

#define FILE_STR(enum_val) #enum_val

extern file_state_t create_file(const char *filepath);
extern file_state_t validate_filename(const char *filename);
extern file_state_t extract_filename(char **filename, const char *filepath);
extern void convert_file_state_to_str(file_state_t state, char **pstr);
#endif // !FILE_H_
