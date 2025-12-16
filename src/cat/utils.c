#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_cat.h"

/**
 * @brief Инициализирует структуру CatOptions нулевыми значениями
 *
 * @param opts Указатель на структуру CatOptions
 */
void init_options(CatOptions* opts) {
  opts->number_lines = false;
  opts->number_nonblank = false;
  opts->show_ends = false;
  opts->show_tabs = false;
  opts->squeeze_blank = false;
  opts->show_nonprinting = false;
  opts->show_ends_v = false;
}

/**
 * @brief Обрабатывает комбинированные флаги
 *
 * @param arg Аргумент командной строки
 * @param opts Указатель на структуру CatOptions
 * @return true Если аргумент был комбинированным флагом
 * @return false Если аргумент не комбинированный флаг
 */
bool process_combined_flags(const char* arg, CatOptions* opts) {
  bool processed = false;

  if (strcmp(arg, "-A") == 0) {
    opts->show_nonprinting = true;
    opts->show_ends = true;
    opts->show_tabs = true;
    processed = true;
  } else if (strcmp(arg, "-e") == 0) {
    opts->show_nonprinting = true;
    opts->show_ends = true;
    processed = true;
  } else if (strcmp(arg, "-t") == 0) {
    opts->show_nonprinting = true;
    opts->show_tabs = true;
    processed = true;
  }

  return processed;
}

bool process_gnu_flags(const char* arg, CatOptions* opts) {
  // Проверяем GNU-style флаги (--number и т.д.)
  bool processed = false;

  if (strcmp(arg, "--number") == 0) {
    if (!opts->number_nonblank) {
      opts->number_lines = true;
      processed = true;
    }
  }
  if (strcmp(arg, "--number-nonblank") == 0) {
    opts->number_nonblank = true;
    opts->number_lines = false;
    processed = true;
  }
  if (strcmp(arg, "--squeeze-blank") == 0) {
    opts->squeeze_blank = true;
    processed = true;
  }
  if (strcmp(arg, "--show-ends") == 0) {
    opts->show_ends = true;
    processed = true;
  }
  if (strcmp(arg, "--show-tabs") == 0) {
    opts->show_tabs = true;
    processed = true;
  }
  if (strcmp(arg, "--show-nonprinting") == 0) {
    opts->show_nonprinting = true;
    processed = true;
  }

  return processed;
}

bool process_simple_flags(const char* arg, CatOptions* opts) {
  // Одиночные флаги

  bool processed = false;

  if (strcmp(arg, "-n") == 0) {
    if (!opts->number_nonblank) {
      opts->number_lines = true;
      processed = true;
    }
  }
  if (strcmp(arg, "-b") == 0) {
    opts->number_nonblank = true;
    opts->number_lines = false;  // -b имеет приоритет над -n
    processed = true;
  }
  if (strcmp(arg, "-E") == 0) {
    opts->show_ends = true;
    processed = true;
  }
  if (strcmp(arg, "-T") == 0) {
    opts->show_tabs = true;
    // -T НЕ включает -v, он только показывает табы как ^I
    processed = true;
  }
  if (strcmp(arg, "-v") == 0) {
    opts->show_nonprinting = true;
    processed = true;
  }
  if (strcmp(arg, "-s") == 0) {
    opts->squeeze_blank = true;
    processed = true;
  }
  return processed;
}
/**
 * @brief Обрабатывает аргументы командной строки
 *
 * @param argc Количество аргументов
 * @param argv Массив аргументов
 * @param opts Указатель на структуру CatOptions
 * @param file_index Указатель на индекс первого файлового аргумента
 */
void process_options(int argc, char* argv[], CatOptions* opts,
                     int* file_index) {
  init_options(opts);

  for (int i = 1; i < argc; i++) {
    // Конец опций
    if (strcmp(argv[i], "--") == 0) {
      *file_index = i + 1;
      return;
    }

    // Не опция
    if (argv[i][0] != '-') {
      *file_index = i;
      return;
    }

    // GNU-style флаги (--number и т.д.)
    if (process_gnu_flags(argv[i], opts)) {
      continue;
    }

    if (process_simple_flags(argv[i], opts)) {
      continue;
    }
    // Комбинированные флаги
    if (process_combined_flags(argv[i], opts)) {
      continue;
    }

    fprintf(stderr, "%s: invalid option -- '%s'\n", argv[0], argv[i] + 1);
    exit(EXIT_FAILURE);
  }

  *file_index = argc;  // Нет файловых аргументов
}

/* Функция для обработки одного символа со всеми флагами визуализации.
 * Возвращает строку для вывода и её длину.
 * Безопасно обрабатывает все комбинации флагов.
 */
void process_char(unsigned char c, const CatOptions* opts, char output[5],
                  int* out_len) {
  // По умолчанию выводим сам символ
  output[0] = c;
  *out_len = 1;

  // Приоритет флагов:
  // 1. -t (табуляции) имеет приоритет над -v
  // 2. -E (концы строк) обрабатывается отдельно для \n
  // 3. -v обрабатывает все непечатаемые символы

  if (c == '\n' && opts->show_ends) {
    // Специальная обработка конца строки
    output[0] = '$';
    output[1] = '\n';
    *out_len = 2;
    return;
  }

  if (c == '\t' && opts->show_tabs) {
    output[0] = '^';
    output[1] = 'I';
    *out_len = 2;
    return;
  }

  if (!opts->show_nonprinting) {
    // Без -v выводим обычный символ
    return;
  }

  // Обработка с флагом -v (show_nonprinting)
  if (c == '\n') {
    // \n уже обработан с -E, но если только -v без -E
    putchar('\n');
    *out_len = 1;
  } else if (c < 32 && c != '\t') {
    // Управляющие символы (кроме табуляции)
    output[0] = '^';
    output[1] = c + 64;
    *out_len = 2;
  } else if (c == 127) {
    // DEL
    output[0] = '^';
    output[1] = '?';
    *out_len = 2;
  } else if (c >= 128) {
    // Символы с высоким битом
    if (c == 255) {
      output[0] = 'M';
      output[1] = '-';
      output[2] = '^';
      output[3] = '?';
      *out_len = 4;
    } else if (c < 160) {
      // 128-159
      output[0] = 'M';
      output[1] = '-';
      if (c < 128 + 32) {
        output[2] = '^';
        output[3] = c - 64;
        *out_len = 4;
      } else {
        output[2] = c - 128;
        *out_len = 3;
      }
    } else {
      // 160-254
      output[0] = 'M';
      output[1] = '-';
      if (c < 128 + 32) {
        output[2] = '^';
        output[3] = c - 64;
        *out_len = 4;
      } else {
        output[2] = c - 128;
        *out_len = 3;
      }
    }
  }
  // Для обычных печатаемых символов и \t (без -t) остаётся значение по
  // умолчанию
}

/* Основная функция обработки файла.
 * Управляет потоком чтения, нумерацией строк и сжатием пустых строк.
 */
void cat_file(FILE* fp, const CatOptions* opts, int* line_num_ptr) {
  int c;
  bool at_start_of_line = true;
  bool last_char_was_newline = false;
  int consecutive_blank_lines = 0;
  char char_output[5];
  int output_len;

  while ((c = getc(fp)) != EOF) {
    unsigned char uc = (unsigned char)c;

    // Обработка сжатия пустых строк (-s)
    if (opts->squeeze_blank) {
      if (uc == '\n') {
        if (last_char_was_newline) {
          consecutive_blank_lines++;
          if (consecutive_blank_lines > 1) {
            // Пропускаем лишние пустые строки
            at_start_of_line = true;  // Следующий символ будет началом строки
            continue;
          }
        } else {
          consecutive_blank_lines = 0;
        }
        last_char_was_newline = true;
      } else {
        last_char_was_newline = false;
        consecutive_blank_lines = 0;
      }
    }

    // Нумерация строк в начале строки
    if (at_start_of_line) {
      if (opts->number_lines) {
        printf("%6d\t", (*line_num_ptr)++);
      } else if (opts->number_nonblank && uc != '\n') {
        printf("%6d\t", (*line_num_ptr)++);
      }
      at_start_of_line = false;
    }

    // Обработка символа согласно флагам
    process_char(uc, opts, char_output, &output_len);

    // Вывод обработанного символа
    for (int i = 0; i < output_len; i++) {
      putchar(char_output[i]);
    }

    // Обновление состояния начала строки
    if (uc == '\n') {
      at_start_of_line = true;
    }
  }

  // Принудительный перевод строки в конце файла, если файл не заканчивается \n
  if (!at_start_of_line) {
    putchar('\n');
  }
}
