#include "s21_grep.h"

char* my_strdup(const char* str) {
  if (str == NULL) return NULL;

  size_t len = strlen(str) + 1;
  char* copy = (char*)malloc(len);
  if (copy) {
    memcpy(copy, str, len);
  }
  return copy;
}

/**
 * @brief Инициализирует структуру опций значениями по умолчанию
 */
void init_options(GrepOptions* opts) {
  opts->ignore_case = false;
  opts->invert_match = false;
  opts->count_only = false;
  opts->files_with_matches = false;
  opts->line_numbers = false;
  opts->use_regex = true;

  opts->patterns = NULL;
  opts->pattern_count = 0;
  opts->pattern_capacity = 0;

  opts->regexes = NULL;
  opts->regexes_compiled = NULL;
}

/**
 * @brief Добавляет шаблон в массив шаблонов
 */
void add_pattern(GrepOptions* opts, const char* pattern) {
  // Увеличиваем массив при необходимости
  if (opts->pattern_count >= opts->pattern_capacity) {
    int new_capacity =
        opts->pattern_capacity == 0 ? 4 : opts->pattern_capacity * 2;

    // Перераспределяем память для массивов
    char** new_patterns = realloc(opts->patterns, new_capacity * sizeof(char*));
    if (!new_patterns) {
      fprintf(stderr, "grep: memory allocation failed\n");
      exit(EXIT_FAILURE);
    }
    opts->patterns = new_patterns;

    // Инициализируем новые элементы как NULL
    for (int i = opts->pattern_capacity; i < new_capacity; i++) {
      opts->patterns[i] = NULL;
    }

    opts->pattern_capacity = new_capacity;
  }

  // Добавляем шаблон
  opts->patterns[opts->pattern_count] = my_strdup(pattern);
  if (!opts->patterns[opts->pattern_count]) {
    fprintf(stderr, "grep: memory allocation failed\n");
    exit(EXIT_FAILURE);
  }
  opts->pattern_count++;
}

/**
 * @brief Освобождает ресурсы
 */
void cleanup_options(GrepOptions* opts) {
  // Освобождаем регулярные выражения
  if (opts->regexes) {
    for (int i = 0; i < opts->pattern_count; i++) {
      if (opts->regexes_compiled && opts->regexes_compiled[i]) {
        regfree(&opts->regexes[i]);
      }
    }
    free(opts->regexes);
  }

  // Освобождаем шаблоны
  if (opts->patterns) {
    for (int i = 0; i < opts->pattern_count; i++) {
      if (opts->patterns[i]) {
        free(opts->patterns[i]);
      }
    }
    free(opts->patterns);
  }

  if (opts->regexes_compiled) {
    free(opts->regexes_compiled);
  }
}

/**
 * @brief Компилирует все регулярные выражения
 */
int compile_regexes(GrepOptions* opts) {
  if (opts->pattern_count == 0) {
    return -1;
  }

  // Выделяем память для массивов regex
  opts->regexes = malloc(opts->pattern_count * sizeof(regex_t));
  opts->regexes_compiled = malloc(opts->pattern_count * sizeof(bool));

  if (!opts->regexes || !opts->regexes_compiled) {
    fprintf(stderr, "grep: memory allocation failed\n");
    return -1;
  }

  // Инициализируем массив флагов
  for (int i = 0; i < opts->pattern_count; i++) {
    opts->regexes_compiled[i] = false;
  }

  int flags = REG_EXTENDED | REG_NOSUB;
  if (opts->ignore_case) {
    flags |= REG_ICASE;
  }

  for (int i = 0; i < opts->pattern_count; i++) {
    int result = regcomp(&opts->regexes[i], opts->patterns[i], flags);
    if (result != 0) {
      char error_buf[256];
      regerror(result, &opts->regexes[i], error_buf, sizeof(error_buf));
      fprintf(stderr, "grep: invalid regular expression '%s': %s\n",
              opts->patterns[i], error_buf);
      return result;
    }
    opts->regexes_compiled[i] = true;
  }

  return 0;
}

/**
 * @brief Проверяет, содержит ли строка любой из шаблонов
 */
bool contains_any_pattern(const char* line, int line_len,
                          const GrepOptions* opts) {
  if (opts->pattern_count == 0 || line_len == 0 || !opts->regexes_compiled) {
    return false;
  }

  // Проверяем каждый шаблон
  for (int i = 0; i < opts->pattern_count; i++) {
    if (!opts->regexes_compiled[i]) {
      continue;
    }

    // Ищем совпадение
    if (regexec(&opts->regexes[i], line, 0, NULL, 0) == 0) {
      return true;  // Нашли совпадение с одним из шаблонов
    }
  }

  return false;  // Не нашли совпадений ни с одним шаблоном
}

/**
 * @brief Обрабатывает одиночные флаги
 */
bool process_simple_flags(const char* arg, GrepOptions* opts) {
  if (strcmp(arg, "-i") == 0) {
    opts->ignore_case = true;
    return true;
  }
  if (strcmp(arg, "-v") == 0) {
    opts->invert_match = true;
    return true;
  }
  if (strcmp(arg, "-c") == 0) {
    opts->count_only = true;
    return true;
  }
  if (strcmp(arg, "-l") == 0) {
    opts->files_with_matches = true;
    return true;
  }
  if (strcmp(arg, "-n") == 0) {
    opts->line_numbers = true;
    return true;
  }
  if (strcmp(arg, "-E") == 0) {
    opts->use_regex = true;
    return true;
  }
  return false;
}

/**
 * @brief Обрабатывает флаг -e с шаблоном
 */
int process_e_flag(int argc, char* argv[], int current_idx, GrepOptions* opts) {
  if (current_idx + 1 < argc) {
    add_pattern(opts, argv[current_idx + 1]);
    return current_idx + 1;
  } else {
    fprintf(stderr, "grep: option requires an argument -- 'e'\n");
    exit(EXIT_FAILURE);
  }
}

/**
 * @brief Обрабатывает аргументы командной строки
 */
int process_options(int argc, char* argv[], GrepOptions* opts) {
  init_options(opts);

  for (int i = 1; i < argc; i++) {
    // Конец опций
    if (strcmp(argv[i], "--") == 0) {
      if (i + 1 < argc && opts->pattern_count == 0) {
        // Первый аргумент после "--" - это шаблон
        add_pattern(opts, argv[i + 1]);
        return i + 2;
      }
      return i + 1;
    }

    // Не опция (первый неопционный аргумент - это шаблон)
    if (argv[i][0] != '-') {
      if (opts->pattern_count == 0) {
        add_pattern(opts, argv[i]);
        return i + 1;
      } else {
        // Шаблон уже установлен, это имя файла
        return i;
      }
    }

    // Флаг -e
    if (strcmp(argv[i], "-e") == 0) {
      i = process_e_flag(argc, argv, i, opts);
      continue;
    }

    // Обработка одиночных флагов
    if (process_simple_flags(argv[i], opts)) {
      continue;
    }

    // Неизвестный флаг
    fprintf(stderr, "grep: invalid option -- '%s'\n", argv[i] + 1);
    exit(EXIT_FAILURE);
  }

  return argc;
}

/**
 * @brief Обрабатывает один файл
 */
int process_file(const char* filename, const GrepOptions* opts,
                 bool multiple_files) {
  FILE* fp = stdin;
  if (filename) {
    fp = fopen(filename, "r");
    if (!fp) {
      fprintf(stderr, "grep: %s: No such file or directory\n", filename);
      return -1;
    }
  }

  char* line = NULL;
  size_t line_len = 0;
  int read;
  int line_number = 0;
  int match_count = 0;
  bool file_has_match = false;

  while ((read = portable_getline(&line, &line_len, fp)) != -1) {
    line_number++;

    // Удаляем символ новой строки
    int actual_len = read;
    if (read > 0 && line[read - 1] == '\n') {
      line[read - 1] = '\0';
      actual_len--;
    }

    bool matches = contains_any_pattern(line, actual_len, opts);

    // Применяем инверсию (-v)
    if (opts->invert_match) {
      matches = !matches;
    }

    if (matches) {
      match_count++;
      file_has_match = true;

      if (opts->files_with_matches) {
        free(line);
        if (filename) fclose(fp);

        if (filename) {
          printf("%s\n", filename);
        }
        return 0;
      }

      if (!opts->count_only) {
        if (multiple_files && filename) {
          printf("%s:", filename);
        }

        if (opts->line_numbers) {
          printf("%d:", line_number);
        }

        printf("%s\n", line);
      }
    }
  }

  if (line) free(line);
  if (filename) fclose(fp);

  if (opts->count_only) {
    if (multiple_files && filename) {
      printf("%s:", filename);
    }
    printf("%d\n", match_count);
  }

  if (opts->files_with_matches && !file_has_match) {
    return 1;
  }

  if (opts->count_only || opts->files_with_matches) {
    return file_has_match ? 0 : 1;
  }

  return match_count > 0 ? 0 : 1;
}

/**
 * @brief Основная функция программы grep
 */
int main(int argc, char* argv[]) {
  if (argc < 2) {
    fprintf(stderr, "Usage: %s [OPTION]... PATTERN [FILE]...\n", argv[0]);
    fprintf(stderr, "Try '%s --help' for more information.\n", argv[0]);
    return 2;
  }

  GrepOptions opts;
  int file_index = process_options(argc, argv, &opts);

  if (opts.pattern_count == 0) {
    fprintf(stderr, "grep: pattern not specified\n");
    return 2;
  }

  // Компилируем регулярные выражения
  if (compile_regexes(&opts) != 0) {
    cleanup_options(&opts);
    return 2;
  }

  int num_files = argc - file_index;
  bool multiple_files = (num_files > 1);
  int exit_status = 1;
  int files_processed = 0;

  if (num_files == 0) {
    int result = process_file(NULL, &opts, false);
    if (result >= 0) {
      exit_status = (result > 0) ? 1 : 0;
    }
  } else {
    for (int i = file_index; i < argc; i++) {
      int result = process_file(argv[i], &opts, multiple_files);
      if (result >= 0) {
        files_processed++;
        if (result == 0 && exit_status == 1) {
          exit_status = 0;
        }
      }
    }

    if (files_processed == 0) {
      exit_status = 2;
    }
  }

  cleanup_options(&opts);
  return exit_status;
}