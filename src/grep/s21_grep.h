#ifndef S21_GREP_H
#define S21_GREP_H

#include <ctype.h>
#include <regex.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Структура для хранения опций grep */
typedef struct {
  bool ignore_case;   // -i: игнорировать регистр
  bool invert_match;  // -v: инвертировать совпадение
  bool count_only;  // -c: выводить только количество строк
  bool files_with_matches;  // -l: выводить только имена файлов с совпадениями
  bool line_numbers;        // -n: выводить номера строк
  bool use_regex;  // Использовать регулярные выражения

  char** patterns;       // Массив шаблонов для поиска
  int pattern_count;     // Количество шаблонов
  int pattern_capacity;  // Вместимость массива шаблонов

  regex_t* regexes;  // Массив скомпилированных регулярных выражений
  bool* regexes_compiled;  // Флаги компиляции для каждого regex
} GrepOptions;

// Вспомогательная структура для сканирования
typedef struct {
  const char* filename;
  const GrepOptions* opts;
  bool multiple_files;
  int line_number;
  int match_count;
  bool file_has_match;
} MatchScanner;

/* Функции из utils.c */
int portable_getline(char** lineptr, size_t* n, FILE* stream);

/* Функции из s21_grep.c */
char* my_strdup(const char* str);
void init_options(GrepOptions* opts);
void add_pattern(GrepOptions* opts, const char* pattern);
void cleanup_options(GrepOptions* opts);
int compile_regex(GrepOptions* opts);
bool contains_pattern(const char* line, int line_len, const GrepOptions* opts);
bool process_simple_flags(const char* arg, GrepOptions* opts);
int process_e_flag(int argc, char* argv[], int current_idx, GrepOptions* opts);
int process_options(int argc, char* argv[], GrepOptions* opts);
int process_file(const char* filename, char* argv[], const GrepOptions* opts,
                 bool multiple_files);
int scan_file_for_matches(FILE* fp, const char* filename,
                          const GrepOptions* opts, bool multiple_files);
int execute_file_scan(MatchScanner* scanner, FILE* fp);
bool process_line(MatchScanner* scanner, char* line, int length);
void print_matched_line(MatchScanner* scanner, const char* line);
int finalize_scan_result(MatchScanner* scanner);
int main(int argc, char* argv[]);

#endif /* S21_GREP_H */