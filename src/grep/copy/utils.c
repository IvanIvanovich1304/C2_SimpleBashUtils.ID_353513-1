#include "s21_grep.h"

/**
 * @brief Читает строку из файла
 */
int portable_getline(char** lineptr, size_t* n, FILE* stream) {
  if (!lineptr || !n || !stream) {
    return -1;
  }

  const size_t INITIAL_SIZE = 128;
  const size_t GROWTH_FACTOR = 2;

  if (*lineptr == NULL || *n == 0) {
    *lineptr = (char*)malloc(INITIAL_SIZE);
    if (*lineptr == NULL) {
      return -1;
    }
    *n = INITIAL_SIZE;
  }

  size_t pos = 0;
  int c;

  while ((c = fgetc(stream)) != EOF) {
    if (pos + 1 >= *n) {
      size_t new_size = *n * GROWTH_FACTOR;
      char* new_ptr = (char*)realloc(*lineptr, new_size);
      if (new_ptr == NULL) {
        return -1;
      }
      *lineptr = new_ptr;
      *n = new_size;
    }

    (*lineptr)[pos++] = (char)c;

    if (c == '\n') {
      break;
    }
  }

  if (pos == 0 && c == EOF) {
    return -1;
  }

  (*lineptr)[pos] = '\0';
  return (int)pos;
}