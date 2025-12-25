#include "s21_cat.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void init_options(CatOptions* opts) {
  opts->number_lines = false;
  opts->number_nonblank = false;
  opts->show_ends = false;
  opts->show_tabs = false;
  opts->squeeze_blank = false;
  opts->show_nonprinting = false;
}

bool process_combined_flags(const char* arg, CatOptions* opts) {
  bool processed = false;

  if (strcmp(arg, "-A") == 0) {
    opts->show_nonprinting = true;
    opts->show_ends = true;
    opts->show_tabs = true;
    processed = true;
  } else if (strcmp(arg, "-e") == 0) {
    // -e эквивалентно -vE
    opts->show_nonprinting = true;
    opts->show_ends = true;
    // show_tabs НЕ устанавливается (в отличие от -A)
    processed = true;
  } else if (strcmp(arg, "-t") == 0) {
    // -t эквивалентно -vT
    opts->show_nonprinting = true;
    opts->show_tabs = true;
    processed = true;
  }

  return processed;
}

bool process_gnu_flags(const char* arg, CatOptions* opts) {
  if (strcmp(arg, "--number") == 0) {
    opts->number_lines = true;
    if (opts->number_nonblank) {
      opts->number_lines = false;
    }
    return true;
  } else if (strcmp(arg, "--number-nonblank") == 0) {
    opts->number_nonblank = true;
    opts->number_lines = false;
    return true;
  } else if (strcmp(arg, "--squeeze-blank") == 0) {
    opts->squeeze_blank = true;
    return true;
  } else if (strcmp(arg, "--show-ends") == 0) {
    opts->show_ends = true;
    return true;
  } else if (strcmp(arg, "--show-tabs") == 0) {
    opts->show_tabs = true;
    return true;
  } else if (strcmp(arg, "--show-nonprinting") == 0) {
    opts->show_nonprinting = true;
    return true;
  }

  return false;
}

bool process_simple_flags(const char* arg, CatOptions* opts) {
  bool processed = false;

  if (strcmp(arg, "-n") == 0) {
    if (!opts->number_nonblank) {
      opts->number_lines = true;
    }
    processed = true;
  } else if (strcmp(arg, "-b") == 0) {
    opts->number_nonblank = true;
    opts->number_lines = false;
    processed = true;
  } else if (strcmp(arg, "-E") == 0) {
    opts->show_ends = true;
    processed = true;
  } else if (strcmp(arg, "-T") == 0) {
    opts->show_tabs = true;
    processed = true;
  } else if (strcmp(arg, "-v") == 0) {
    opts->show_nonprinting = true;
    processed = true;
  } else if (strcmp(arg, "-s") == 0) {
    opts->squeeze_blank = true;
    processed = true;
  }

  return processed;
}

void process_options(int argc, char* argv[], CatOptions* opts,
                     int* file_index) {
  init_options(opts);

  bool file_found = false;

  for (int i = 1; i < argc; i++) {
    // Конец опций
    if (strcmp(argv[i], "--") == 0) {
      *file_index = i + 1;
      file_found = true;
      break;
    }

    // Не опция
    if (argv[i][0] != '-') {
      *file_index = i;
      file_found = true;
      break;
    }

    bool processed = false;

    // GNU-style флаги (--number и т.д.)
    if (!processed) processed = process_gnu_flags(argv[i], opts);

    // Сначала пробуем комбинированные флаги (-A, -e, -t)
    if (!processed) processed = process_combined_flags(argv[i], opts);

    // Потом простые флаги
    if (!processed) processed = process_simple_flags(argv[i], opts);

    if (!processed) {
      fprintf(stderr, "%s: invalid option -- '%s'\n", argv[0], argv[i] + 1);
      exit(EXIT_FAILURE);
    }
  }

  if (!file_found) {
    *file_index = argc;
  }
}

void process_char(unsigned char c, const CatOptions* opts, char output[5],
                  int* out_len) {
  // По умолчанию выводим сам символ
  output[0] = c;
  *out_len = 1;

  // Порядок обработки ВАЖЕН для соответствия GNU cat:
  // 1. Сначала флаг -E (show_ends) для \n
  // 2. Потом флаг -T (show_tabs) для \t
  // 3. Потом флаг -v (show_nonprinting) для остальных непечатаемых,
  //    НО с исключениями для \t и \n если они уже обработаны

  // 1. Обработка конца строки с флагом -E
  if (c == '\n' && opts->show_ends) {
    if (opts->show_nonprinting) {
      // Для -e (show_nonprinting + show_ends): \n -> $\n
      output[0] = '$';
      output[1] = '\n';
      *out_len = 2;
    } else {
      // Для -E без -v: \n -> $\n
      output[0] = '$';
      output[1] = '\n';
      *out_len = 2;
    }
    return;
  }

  // 2. Обработка табуляции с флагом -T
  if (c == '\t' && opts->show_tabs) {
    if (opts->show_nonprinting) {
      // Для -t (show_nonprinting + show_tabs): \t -> ^I
      output[0] = '^';
      output[1] = 'I';
      *out_len = 2;
    } else {
      // Для -T без -v: \t -> ^I
      output[0] = '^';
      output[1] = 'I';
      *out_len = 2;
    }
    return;
  }

  // 3. Обработка флага -v (show_nonprinting) для остальных символов
  if (opts->show_nonprinting) {
    // Исключения: \t и \n обрабатываются выше, если соответствующие флаги
    // установлены Если show_nonprinting=true но show_tabs=false, табуляция
    // обрабатывается здесь Если show_nonprinting=true но show_ends=false,
    // перевод строки обрабатывается здесь

    if (c == '\n' && !opts->show_ends) {
      // Перевод строки при -v без -E
      // В GNU cat при флаге -v перевод строки выводится как есть
      output[0] = '\n';
      *out_len = 1;
      return;
    }

    // Обработка остальных непечатаемых символов
    if (c < 32 && c != 9 && c != 10 &&
        c != 13) {  // ASCII 0-31, кроме \t(9), \n(10), \r(13)
      output[0] = '^';
      output[1] =
          c +
          64;  // Например, ^A для 1, ^B для 2, ..., ^Z для 26, ^[ для 27 (ESC)
      *out_len = 2;
    } else if (c == 127) {  // DEL
      output[0] = '^';
      output[1] = '?';
      *out_len = 2;
    } else if (c > 127 && c < 160) {  // 128-159 (M-^@ to M-^_)
      output[0] = 'M';
      output[1] = '-';
      output[2] = '^';
      output[3] = (c - 128) + 64;
      *out_len = 4;
    } else if (c >= 160) {  // 160-255 (M- to M-ÿ)
      if (c == 255) {
        // Особый случай: 255 (ÿ) показывается как M-^?
        output[0] = 'M';
        output[1] = '-';
        output[2] = '^';
        output[3] = '?';
        *out_len = 4;
      } else if (c == 173) {
        // Мягкий перенос - непечатаемый
        output[0] = 'M';
        output[1] = '-';
        output[2] = '^';
        output[3] = '?';
        *out_len = 4;
      } else {
        output[0] = 'M';
        output[1] = '-';
        output[2] = c - 128;
        *out_len = 3;
      }
    }
    // Для печатаемых символов (32-126, 10, 13, 9) и символов >=160 (которые
    // обрабатываются выше) output остается как есть (*out_len = 1)
  }
}

void cat_file(FILE* fp, const CatOptions* opts, int* line_num_ptr,
              bool is_first_file) {
  int c;
  bool at_start_of_line = true;
  bool last_char_was_newline = false;
  int consecutive_blank_lines = 0;
  char char_output[5];
  int output_len;

  if (!is_first_file) {
    at_start_of_line = true;
  }

  while ((c = getc(fp)) != EOF) {
    unsigned char uc = (unsigned char)c;
    bool skip_char = false;

    // Обработка сжатия пустых строк (-s)
    if (opts->squeeze_blank) {
      if (uc == '\n') {
        if (last_char_was_newline) {
          consecutive_blank_lines++;
          if (consecutive_blank_lines > 1) {
            at_start_of_line = true;
            skip_char = true;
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

    if (!skip_char) {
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
  }
}

int main(int argc, char* argv[]) {
  CatOptions opts;
  int file_index = 1;
  int line_num = 1;
  int exit_status = EXIT_SUCCESS;

  process_options(argc, argv, &opts, &file_index);

  if (file_index >= argc) {
    cat_file(stdin, &opts, &line_num, true);
  } else {
    for (int i = file_index; i < argc; i++) {
      FILE* fp = fopen(argv[i], "r");
      if (fp == NULL) {
        fprintf(stderr, "%s: %s: No such file or directory\n", argv[0],
                argv[i]);
        exit_status = EXIT_FAILURE;
      } else {
        bool is_first_file = (i == file_index);
        cat_file(fp, &opts, &line_num, is_first_file);

        // Обеспечиваем закрытие файла даже при ошибке fclose
        int close_result = fclose(fp);
        if (close_result == EOF) {
          fprintf(stderr, "%s: error closing file '%s'\n", argv[0], argv[i]);
          exit_status = EXIT_FAILURE;
        }
      }
    }
  }

  return exit_status;
}
