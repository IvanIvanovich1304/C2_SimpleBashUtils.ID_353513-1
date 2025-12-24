#ifndef S21_CAT_H
#define S21_CAT_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
  bool number_lines;     // нумерация строк (-n)
  bool number_nonblank;  // нумерация непустых строк (-b)
  bool show_ends;        // отображение конца строк (-E)
  bool show_tabs;        // отображение табуляций (-t, -T)
  bool squeeze_blank;    // сжатие пустых строк (-s)
  bool show_nonprinting;  // отображение непечатаемых символов (-v)
  bool show_ends_v;  // отображение конца строк с -v (-e)
} CatOptions;

void init_options(CatOptions* opts);
bool process_combined_flags(const char* arg, CatOptions* opts);
bool process_gnu_flags(const char* arg, CatOptions* opts);
bool process_simple_flags(const char* arg, CatOptions* opts);
void process_options(int argc, char* argv[], CatOptions* opts, int* file_index);
void process_char(unsigned char c, const CatOptions* opts, char output[5],
                  int* out_len);
void cat_file(FILE* fp, const CatOptions* opts, int* line_num_ptr,
              bool is_first_file);

#endif  // S21_CAT_H