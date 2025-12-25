#include "s21_grep.h"

/**
 * @brief Читает строку из файла
 */
int portable_getline(char** lineptr, size_t* n, FILE* stream) {
  int result = -1;  // Единая переменная для результата

  if (lineptr && n && stream) {
    const size_t INITIAL_SIZE = 128;
    const size_t GROWTH_FACTOR = 2;

    // Инициализация буфера
    if (*lineptr == NULL || *n == 0) {
      char* new_buf = (char*)malloc(INITIAL_SIZE);
      if (new_buf != NULL) {
        *lineptr = new_buf;
        *n = INITIAL_SIZE;
      }
    }

    if (*lineptr && *n > 0) {
      size_t pos = 0;
      int c;
      int error_flag = 0;

      while (!error_flag && (c = fgetc(stream)) != EOF) {
        // Проверка необходимости увеличения буфера
        if (pos + 1 >= *n) {
          // Проверка на переполнение
          if (*n > SIZE_MAX / GROWTH_FACTOR) {
            error_flag = 1;
            break;
          }

          size_t new_size = *n * GROWTH_FACTOR;
          char* new_ptr = (char*)realloc(*lineptr, new_size);
          if (new_ptr == NULL) {
            error_flag = 1;
            break;
          }
          *lineptr = new_ptr;
          *n = new_size;
        }

        (*lineptr)[pos++] = (char)c;

        if (c == '\n') {
          break;
        }
      }

      if (!error_flag) {
        // Проверка ошибок чтения
        if (ferror(stream)) {
          error_flag = 1;
        }
        // Проверка на EOF без данных
        else if (pos == 0 && c == EOF) {
          error_flag = 1;
          result = -1;  // EOF без данных
        } else {
          (*lineptr)[pos] = '\0';
          result = (int)pos;  // Успешное чтение
        }
      }

      // Очистка в случае ошибки
      if (error_flag && *lineptr) {
        free(*lineptr);
        *lineptr = NULL;
        *n = 0;
      }
    }
  }

  return result;
}