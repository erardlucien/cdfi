#ifndef INVALID_H_
// standart library
// project's header

typedef struct {
  char **invalid_paths;
  int counter;
} invalid_t;

typedef enum {
  INVALID_OK = 0,
  INVALID_COUNT = -1,
  INVALID_UNKNOW_ERR = -2,
  INVALID_NULL_PTR = -3,
} invalid_state_t;

#define INVALID_STR(enum_val) #enum_val

extern invalid_state_t count_invalid(invalid_t *invalid, int argc,
                                     const char **argv);
extern void allocate_invalid(invalid_t *invalid);
extern invalid_state_t insert_invalid(invalid_t *invalid,
                                      const char *invalid_path);
extern void free_invalid(invalid_t *invalid);
extern void invalid_state_to_str(invalid_state_t state, char **pstr);
#endif // !INVALID_H_
