#include "s21_cat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/**
 * @brief Инициализирует структуру CatOptions нулевыми значениями
 * 
 * @param opts Указатель на структуру CatOptions
 */
void init_options(CatOptions *opts) {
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
bool process_combined_flags(const char *arg, CatOptions *opts) {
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

bool process_gnu_flags(const char *arg, CatOptions *opts) {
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

bool process_simple_flags(const char *arg, CatOptions *opts) {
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
void process_options(int argc, char *argv[], CatOptions *opts, int *file_index) {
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

/**
 * @brief Отображает символ с учетом флагов
 * 
 * @param c Символ для отображения
 * @param opts Указатель на структуру CatOptions
 */
void print_char_with_v(unsigned char c, const CatOptions *opts) {
    // Обработка табуляций для -t и -T
    if (c == '\t' && opts->show_tabs) {
        printf("^I");
        return;
    }

    // Без -v выводим обычный символ
    if (!opts->show_nonprinting) {
        putchar(c);
        return;
    }

    // Обработка непечатаемых символов с -v
    if (c == '\n') {
        // Специальная обработка конца строки
        if (opts->show_ends_v) {
            putchar('$');
            putchar('\n');
        } else if (opts->show_ends) {
            putchar('$');
            putchar(c);
        } else {
            putchar(c);
        }
    } else if (c == '\t') {
        putchar(c);  // Табы уже обработаны выше
    } else if (c < 32) {
        // Управляющие символы
        putchar('^');
        putchar(c + 64);
    } else if (c == 127) {
        // DEL
        printf("^?");
    } else if (c > 127 && c < 160) {
        // Символы с высоким битом (128-159)
        putchar('M');
        putchar('-');
        if (c < 128 + 32) {
            putchar('^');
            putchar(c - 64);
        } else {
            putchar(c - 128);
        }
    } else if (c >= 160) {
        // Символы с высоким битом (>= 160)
        if (c < 255) {
            putchar('M');
            putchar('-');
            if (c < 128 + 32) {
                putchar('^');
                putchar(c - 64);
            } else {
                putchar(c - 128);
            }
        } else {
            // 255
            putchar('M');
            putchar('-');
            printf("^?");
        }
    } else {
        // Обычные печатаемые символы
        putchar(c);
    }
}

/**
 * @brief Обрабатывает один файл
 * 
 * @param fp Указатель на файл
 * @param opts Указатель на структуру CatOptions
 * @param line_num_ptr Указатель на счетчик строк
 */
void cat_file(FILE *fp, const CatOptions *opts, int *line_num_ptr) {
    int c;
    bool at_start_line = true;
    bool last_char_was_newline = false;
    int consecutive_blank_lines = 0;

    while ((c = getc(fp)) != EOF) {
        unsigned char uc = (unsigned char)c;

        // Обработка сжатия пустых строк (-s)
        if (opts->squeeze_blank) {
            if (uc == '\n') {
                if (last_char_was_newline) {
                    consecutive_blank_lines++;
                    if (consecutive_blank_lines >= 2) {
                        continue;  // Пропускаем лишние пустые строки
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
        if (at_start_line) {
            if (opts->number_lines) {
                printf("%6d\t", (*line_num_ptr)++);
            } else if (opts->number_nonblank && uc != '\n') {
                printf("%6d\t", (*line_num_ptr)++);
            }
            at_start_line = false;
        }

        // Обработка конца строки для -E (без -v)
        if (opts->show_ends && !opts->show_nonprinting && uc == '\n') {
            putchar('$');
        }

        // Вывод символа с учетом всех флагов
        if (opts->show_nonprinting || opts->show_tabs) {
            print_char_with_v(uc, opts);
        } else {
            putchar(uc);
        }

        // Сброс флага начала строки
        if (uc == '\n') {
            at_start_line = true;
        }
    }
}