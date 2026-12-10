#ifndef INVALID_H_
// standart library
// project's header

#define INVALID_COUNT -1

typedef struct {
  char **invalid_paths;
  int counter;
} invalid_t;

void count_invalid(invalid_t *invalid, int argc, const char **argv);
void allocate_invalid(invalid_t *invalid);
void insert_invalid(invalid_t *invalid, const char *invalid_path);
void free_invalid(invalid_t *invalid);
#endif // !INVALID_H_
