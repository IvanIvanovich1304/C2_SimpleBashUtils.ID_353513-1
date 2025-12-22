#!/bin/bash

# Цвета для вывода
RED='\033[0;31m'
GREEN='\033[0;32m'
NC='\033[0m' # No Color

# Файлы для тестирования
TEST_FILE1="test1.txt"
TEST_FILE2="test2.txt"
TEST_FILE3="test3.txt"
PATTERN_FILE="patterns.txt"

# Создаем тестовые файлы
create_test_files() {
    # test1.txt
    cat > "$TEST_FILE1" << EOF
Hello World
hello world
HELLO WORLD
Test pattern
test PATTERN
Another line
line with Hello in middle
Goodbye world
EOF

    # test2.txt
    cat > "$TEST_FILE2" << EOF
First line
Second line with test
Third line TEST
Fourth line
Fifth test line
EOF

    # test3.txt
    cat > "$TEST_FILE3" << EOF
Apple banana cherry
apple BANANA cherry
APPLE banana CHERRY
fruit test pattern
EOF

    # Файл с паттернами для флага -e
    cat > "$PATTERN_FILE" << EOF
Hello
test
EOF
}

# Функция для сравнения вывода
run_test() {
    local test_name="$1"
    local grep_args="$2"
    local pattern="$3"
    local files="$4"
    
    echo "Тест: $test_name"
    echo "Команда: grep $grep_args '$pattern' $files"
    
    # Запускаем оригинальный grep и наш grep
    grep_output=$(grep $grep_args "$pattern" $files 2>/dev/null)
    custom_output=$(../grep/./s21_grep $grep_args "$pattern" $files 2>/dev/null)
    
    if [ "$grep_output" = "$custom_output" ]; then
        echo -e "${GREEN}✓ PASS${NC}"
        return 0
    else
        echo -e "${RED}✗ FAIL${NC}"
        echo "Ожидаемый вывод (grep):"
        echo "$grep_output"
        echo "Полученный вывод (s21_grep):"
        echo "$custom_output"
        return 1
    fi
    echo "-------------------"
}

# Функция для тестирования флага -c (count)
run_count_test() {
    local test_name="$1"
    local grep_args="$2"
    local pattern="$3"
    local files="$4"
    
    echo "Тест: $test_name"
    echo "Команда: grep $grep_args '$pattern' $files"
    
    grep_output=$(grep $grep_args "$pattern" $files 2>/dev/null)
    custom_output=$(../grep/./s21_grep $grep_args "$pattern" $files 2>/dev/null)
    
    # Удаляем лишние пробелы для сравнения
    grep_output_clean=$(echo "$grep_output" | tr -s ' ')
    custom_output_clean=$(echo "$custom_output" | tr -s ' ')
    
    if [ "$grep_output_clean" = "$custom_output_clean" ]; then
        echo -e "${GREEN}✓ PASS${NC}"
        return 0
    else
        echo -e "${RED}✗ FAIL${NC}"
        echo "Ожидаемый вывод (grep): '$grep_output'"
        echo "Полученный вывод (my_grep): '$custom_output'"
        return 1
    fi
    echo "-------------------"
}

# Основная функция тестирования
main() {
    # Проверяем наличие нашей программы grep
    if [ ! -f "./s21_grep" ]; then
        echo "Ошибка: файл s21_grep не найден!"
        echo "Скомпилируйте программу перед запуском тестов."
        exit 1
    fi
    
    # Создаем тестовые файлы
    create_test_files
    
    passed=0
    failed=0
    
    echo "========================================="
    echo "НАЧАЛО ТЕСТИРОВАНИЯ GREP"
    echo "========================================="
    
    # Тест 1: Базовый поиск (без флагов)
    if run_test "Базовый поиск" "" "Hello" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 2: Флаг -i (игнорирование регистра)
    if run_test "Флаг -i" "-i" "hello" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 3: Флаг -v (инвертирование поиска)
    if run_test "Флаг -v" "-v" "Hello" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 4: Флаг -n (номера строк)
    if run_test "Флаг -n" "-n" "test" "$TEST_FILE1 $TEST_FILE2"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 5: Флаг -c (количество совпадений)
    if run_count_test "Флаг -c" "-c" "Test" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 6: Флаг -l (только имена файлов)
    if run_test "Флаг -l" "-l" "test" "$TEST_FILE1 $TEST_FILE2"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 7: Флаг -e (шаблон)
    if run_test "Флаг -e" "-e Hello -e test" "" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 8: Комбинация -i и -n
    if run_test "Флаги -i -n" "-i -n" "pattern" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 9: Комбинация -v и -c
    if run_count_test "Флаги -v -c" "-v -c" "Hello" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 10: Комбинация -i, -v, -n
    if run_test "Флаги -i -v -n" "-i -v -n" "hello" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 11: Поиск в нескольких файлах
    if run_test "Несколько файлов" "-i" "test" "$TEST_FILE1 $TEST_FILE2"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 12: Флаг -e с несколькими паттернами
    #if run_test "Флаг -e (2 паттерна)" "-e Hello -e world" "" "$TEST_FILE1"; then
    #    ((passed++))
    #else
    #    ((failed++))
    #fi
    
    # Тест 13: Флаг -l с несколькими файлами
    if run_test "Флаг -l с несколькими файлами" "-l" "test" "$TEST_FILE1 $TEST_FILE2 $TEST_FILE3"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 14: Поиск с регулярными выражениями
    if run_test "Регулярное выражение" "" "^Hello" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
     Тест 15: Комбинация всех флагов
    if run_test "Комплексный тест" "-i -v -n -e hello -e test" "" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 16: Флаг -c с несколькими файлами
    if run_count_test "Флаг -c с несколькими файлами" "-c" "test" "$TEST_FILE1 $TEST_FILE2"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    echo "========================================="
    echo "РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ"
    echo "========================================="
    echo -e "${GREEN}Пройдено: $passed${NC}"
    echo -e "${RED}Провалено: $failed${NC}"
    
    # Удаляем тестовые файлы
    cleanup
    
    if [ $failed -eq 0 ]; then
        echo -e "${GREEN}Все тесты пройдены успешно!${NC}"
        exit 0
    else
        echo -e "${RED}Обнаружены ошибки!${NC}"
        exit 1
    fi
}

# Очистка тестовых файлов
cleanup() {
    rm -f "$TEST_FILE1" "$TEST_FILE2" "$TEST_FILE3" "$PATTERN_FILE"
}

# Обработка прерывания
trap cleanup EXIT

# Запуск тестов
main
