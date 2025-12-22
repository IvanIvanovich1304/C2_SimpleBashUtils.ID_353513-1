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

  // Инициализация буфера
  if (*lineptr == NULL || *n == 0) {
    char* new_buf = (char*)malloc(INITIAL_SIZE);
    if (new_buf == NULL) {
      return -1;
    }
    *lineptr = new_buf;
    *n = INITIAL_SIZE;
  }

  size_t pos = 0;
  int c;

  while ((c = fgetc(stream)) != EOF) {
    // Проверка необходимости увеличения буфера
    if (pos + 1 >= *n) {
      // Проверка на переполнение
      if (*n > SIZE_MAX / GROWTH_FACTOR) {
        free(*lineptr);
        *lineptr = NULL;
        *n = 0;
        return -1;
      }

      size_t new_size = *n * GROWTH_FACTOR;
      char* new_ptr = (char*)realloc(*lineptr, new_size);
      if (new_ptr == NULL) {
        free(*lineptr);  // ВАЖНО: освобождаем старую память
        *lineptr = NULL;
        *n = 0;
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

  // Обработка EOF
  if (ferror(stream)) {
    free(*lineptr);
    *lineptr = NULL;
    *n = 0;
    return -1;
  }

  if (pos == 0 && c == EOF) {
    return -1;  // EOF без данных
  }

  (*lineptr)[pos] = '\0';
  return (int)pos;
}