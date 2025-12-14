#include "s21_cat.h"
#include <stdlib.h>
#include <string.h>

/**
 * @brief Основная функция программы cat
 * 
 * @param argc Количество аргументов
 * @param argv Массив аргументов
 * @return int Код завершения программы
 */
int main(int argc, char *argv[]) {
    CatOptions opts;
    int file_index = 1;
    int line_num = 1;

    // Обработка флагов
    process_options(argc, argv, &opts, &file_index);
    
    int exit_status = EXIT_SUCCESS;
    // Если файлы не указаны, читаем из stdin
    if (file_index >= argc) {
        cat_file(stdin, &opts, &line_num);
        exit_status = EXIT_SUCCESS;
    }

    // Обработка всех указанных файлов
    
    for (int i = file_index; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL) {
            fprintf(stderr, "cat: %s: No such file or directory\n", argv[i]);
            exit_status = EXIT_FAILURE;
            continue;
        }

        cat_file(fp, &opts, &line_num);
        
        if (fclose(fp) == EOF) {
            fprintf(stderr, "cat: error closing file '%s'\n", argv[i]);
            exit_status = EXIT_FAILURE;
        }
    }

    return exit_status;
}



