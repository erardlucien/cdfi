// standart library
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// project's header
#include "dirs/dir.h"
#include "files/file.h"
#include "invalid/invalid.h"

void count_invalid(invalid_t *invalid, int argc, const char **argv) {
  if (argc == 0 || argv == NULL || invalid == NULL) {
    return;
  }
  for (int i = 0; i < argc; ++i) {
    char *filename = NULL;
    char *dirpath = NULL;
    if (extract_filename(&filename, argv[i]) == FILE_NULL_POINTER) {
      invalid->counter = INVALID_COUNT;
      return;
    }
    if (extract_dirpath(&dirpath, argv[i]) == DIR_NULL_POINTER) {
      invalid->counter = INVALID_COUNT;
      free(filename);
      return;
    }

    if (validate_dir(dirpath) == DIR_INVALID && filename != NULL) {
      ++invalid->counter;
    } else if (filename == NULL && validate_dir(dirpath) == DIR_INVALID) {
      ++invalid->counter;
    } else if (dirpath == NULL && validate_filename(filename) == FILE_INVALID) {
      ++invalid->counter;
    }

    free(filename);
    free(dirpath);
  }
}

void allocate_invalid(invalid_t *invalid) {
  if (invalid == NULL) {
    return;
  }
  if (invalid->counter > 0) {
    invalid->invalid_paths = (char **)malloc(sizeof(char *) * invalid->counter);
  }
}

void insert_invalid(invalid_t *invalid, const char *invalid_path) {
  if (invalid_path == NULL) {
    return;
  }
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
  if (invalid == NULL || invalid->counter <= 0) {
    return;
  }
  for (int i = 0; i < invalid->counter; ++i) {
    free(invalid->invalid_paths[i]);
  }
  free(invalid->invalid_paths);
  invalid->invalid_paths = NULL;
}

// EOF
