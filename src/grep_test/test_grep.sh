#!/bin/bash

# Цвета для вывода
RED='\033[0;31m'
GREEN='\033[0;32m'
NC='\033[0m' # No Color

# Файлы для тестирования
TEST_FILE1="test1.txt"
TEST_FILE2="test2.txt"
TEST_FILE3="test3.txt"
TEST_FILE4="test4.txt"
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

# test4.txt
    cat > "$TEST_FILE4" << EOF
# 1. Поиск email-адресов
# Команда: grep -E '\b[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}\b' grep_test_cases.txt
# Ожидаемый вывод:
# user1:john.doe@example.com:active:2025-01-15
# user2:jane_smith123@domain.org:inactive:2024-11-20
# user3:bob.jones@site.net:active:2 Newton St, London
# user4:alice@test.co.uk:suspended:Room 404, Building A
# user5:test.user+tag@sub.domain.com:active:Floor 3, Office 12

# 2. Поиск строк с ошибкой (ERROR)
# Команда: grep 'ERROR' grep_test_cases.txt
# Ожидаемый вывод:
# log_20250110:ERROR:Connection timeout at 10:15:30
# log_20250113:ERROR:Authentication failed for user5

# 3. Поиск IP-адресов
# Команда: grep -E '\b([0-9]{1,3}\.){3}[0-9]{1,3}\b' grep_test_cases.txt
# Ожидаемый вывод:
# IP: 192.168.1.100, Port: 8080
# IP: 10.0.0.1, Port: 443
# IP: 172.16.254.1, Port: 22

# 4. Поиск версий ПО (формат X.Y.Z)
# Команда: grep -E 'Version [0-9]+\.[0-9]+\.[0-9]+' grep_test_cases.txt
# Ожидаемый вывод:
# Version 1.2.3 (build 4567)
# Version 0.9.5 (beta)


# 5. Поиск строк с датами в формате ГГГГ-ММ-ДД
# Команда: grep -E '[0-9]{4}-[0-9]{2}-[0-9]{2}' grep_test_cases.txt
# Ожидаемый вывод:
# user1:john.doe@example.com:active:2025-01-15
# user2:jane_smith123@domain.org:inactive:2024-11-20

# 6. Поиск строк, начинающихся с "log_"
# Команда: grep '^log_' grep_test_cases.txt
# Ожидаемый вывод:
# log_20250110:ERROR:Connection timeout at 10:15:30
# log_20250111:WARNING:Disk space low (85%)
# log_20250112:INFO:Backup completed at 02:00:00
# log_20250113:ERROR:Authentication failed for user5


# 7. Поиск строк, содержащих "active" (без учёта регистра)
# Команда: grep -i 'active' grep_test_cases.txt
# Ожидаемый вывод:
# user1:john.doe@example.com:active:2025-01-15
# user3:bob.jones@site.net:active:2 Newton St, London
# user5:test.user+tag@sub.domain.com:active:Floor 3, Office 12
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
    if [ ! -f "../grep/./s21_grep" ]; then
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
    if run_test "Флаг -e (2 паттерна)" "-e Hello -e world" "" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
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

    # Тест 14: Поиск с регулярными выражениями
    if run_test "Регулярное выражение" " -E" "^log_" "$TEST_FILE4"; then
        ((passed++))
    else
        ((failed++))
    fi

    # Тест 15: Поиск с регулярными выражениями
    if run_test "Регулярное выражение" " -E" "Version [0-9]+\.[0-9]+\.[0-9]+" "$TEST_FILE4"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 16: Комбинация всех флагов
    if run_test "Комплексный тест" "-i -v -n -e hello -e test" "" "$TEST_FILE1"; then
        ((passed++))
    else
        ((failed++))
    fi
    
    # Тест 17: Флаг -c с несколькими файлами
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
           
    
}

# Очистка тестовых файлов
cleanup() {
    rm -f "$TEST_FILE1" "$TEST_FILE2" "$TEST_FILE3" "$TEST_FILE4" "$PATTERN_FILE"
}

# Обработка прерывания
trap cleanup EXIT

# Запуск тестов
main
