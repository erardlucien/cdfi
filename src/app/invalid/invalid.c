// standart library
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// project's header
#include "app/dirs/dir.h"
#include "app/files/file.h"
#include "app/invalid/invalid.h"

void count_invalid(invalid_t *invalid, int argc, const char **argv) {
  if (argc == 0 || argv == NULL) {
    return;
  }
  for (int i = 0; i < argc; ++i) {
    char *filename = NULL;
    if (extract_filename(&filename, argv[i]) == FILE_NULL_POINTER) {
      invalid->counter = INVALID_COUNT;
      return;
    }
    if (validate_dir(argv[i]) == DIR_INVALID && filename != NULL &&
        validate_filename(filename) == FILE_INVALID) {
      ++invalid->counter;
    } else if (validate_dir(argv[i]) == DIR_INVALID) {
      ++invalid->counter;
    } else if (validate_filename(filename) == FILE_INVALID) {
      ++invalid->counter;
    }
    free(filename);
  }
}

void allocate_invalid(invalid_t *invalid) {
  if (invalid->counter > 0) {
    invalid->invalid_paths = (char **)malloc(sizeof(char *) * invalid->counter);
  }
}

void insert_invalid(invalid_t *invalid, const char *invalid_path) {
  int i = 0;
  while (i < invalid->counter && invalid->invalid_paths[i] != NULL) {
    ++i;
  }

  if (i < invalid->counter) {
    size_t size = strlen(invalid_path);
    invalid->invalid_paths[i] = (char *)malloc(sizeof(char) * size);
    snprintf(invalid->invalid_paths[i], size, "%s", invalid_path);
  }
}

void free_invalid(invalid_t *invalid) {
  if (invalid->counter <= 0) {
    return;
  }
  for (int i = 0; i < invalid->counter; ++i) {
    free(invalid->invalid_paths[i]);
  }
  free(invalid->invalid_paths);
}

// EOF
