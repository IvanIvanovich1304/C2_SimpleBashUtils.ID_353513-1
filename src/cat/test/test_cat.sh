#!/bin/bash

# Цвета для вывода
RED='\033[0;31m'
GREEN='\033[0;32m'
NC='\033[0m' # No Color

# create_test_files.sh - создание тестовых файлов для cat

# 1. Простой файл
echo "Создаем test1.txt..."
cat > test1.txt << EOF
The quick brown fox jumps over the lazy dog.
This sentence contains all letters of the English alphabet.

Testing line breaks:
First line
Second line
Third line

Special characters: !@#$%^&*()_+-=[]{}|;:',.<>?
Numbers: 1234567890

End of file.
EOF

# 2. Файл с пустыми строками
echo "Создаем test2.txt..."
cat > test2.txt << EOF
First line with text.

Line after an empty line.




Multiple empty lines above.

Line after multiple empties.
Last line with text.
EOF

# 3. Файл с табами и непечатаемыми символами
echo "Создаем test3.txt..."
cat > test3.txt << 'EOF'
Line with tab:	tab here
Line with control chars:
Special: ^A^B^C
End of lines with $ signs

This is a test file to check the cat command.
It contains various whitespace and control characters.

1. Tabs:
Column1	Column2	Column3
A	B	C
Alpha	Beta	Gamma

2. Spaces at end of line (invisible).   
And spaces at the beginning (indent).

3. Line feeds and carriage returns.
(Here the line "ends" and a new one begins.)
Another line after an empty one.

4. Non-printable characters in text:
Bell (ASCII 7): 
Vertical tab (ASCII 11): 
Form feed (ASCII 12): (may cause a page break)

5. Mixed indentation: [TAB][SPACE][SPACE]Indented with tab then spaces.
    Indented with spaces only.

6. Special word boundaries: spaced	out	with	tabs.
EOF

# Добавляем непечатаемые символы
echo -e "Line with bell\a" >> test3.txt
echo -e "Line with backspace\b" >> test3.txt
echo -e "Line with vertical tab\v" >> test3.txt
echo -e "Line with form feed\f" >> test3.txt

# 4. Пустой файл
echo "Создаем empty.txt..."
touch empty.txt

# 5. Большой файл для тестирования
echo "Создаем large.txt..."
for i in {1..1000}; do
    if (( i % 50 == 0 )); then
        echo  # Пустая строка
    elif (( i % 25 == 0 )); then
        echo -e "Line $i with\ttab"  # Строка с табом
    else
        echo "Line $i"  # Обычная строка
    fi
done > large.txt

echo "Тестовые файлы созданы:"
ls -la test*.txt empty.txt large.txt

# Проверяем наличие файлов для тестирования
test_files=("test1.txt" "test2.txt" "test3.txt" "empty.txt")
for file in "${test_files[@]}"; do
    if [[ ! -f "$file" ]]; then
        echo "Создаем тестовый файл: $file"
        # Создаем тестовые файлы
        echo "Line 1" > test1.txt
        echo -e "Line 1\n\nLine 2\n\n\nLine 3" > test2.txt
        echo -e "Line 1\tTab\nLine 2" > test3.txt
        touch empty.txt
        break
    fi
done

# Массив флагов для тестирования
flags=("-b" "--number-nonblank" "-e" "-E" "-n" "--number" "-s" "--squeeze-blank" "-t" "-T" "v")

# Массив комбинаций флагов (для тестирования нескольких флагов одновременно)
flag_combinations=(
    "-b -e"
    "-b -n"
    "-e -n"
    "-s -n"
    "-b -e -t"
    "-b -s -n"     
)

# Функция для сравнения вывода
compare_output() {
    local cat_output="$1"
    local s21_cat_output="$2"
    local flags_desc="$3"
    
    if diff -q "$cat_output" "$s21_cat_output" > /dev/null 2>&1; then
        echo -e "${GREEN}✓ Успех${NC} с флагами: $flags_desc"
        return 0
    else
        echo -e "${RED}✗ Ошибка${NC} с флагами: $flags_desc"
        echo "Различия:"
        diff "$cat_output" "$s21_cat_output" | head -20
        return 1
    fi
}

# Счетчики успешных и неудачных тестов
success_count=0
fail_count=0

echo "=== Начинаем тестирование cat vs s21_cat ==="
echo

# Тестирование отдельных флагов
echo "1. Тестирование отдельных флагов:"
echo "---------------------------------"

for flag in "${flags[@]}"; do
    for test_file in "${test_files[@]}"; do
        # Создаем временные файлы для вывода
        cat_output=$(mktemp)
        s21_cat_output=$(mktemp)
        
        # Запускаем оригинальный cat
        cat $flag "$test_file" > "$cat_output" 2>/dev/null || true
        
        # Запускаем s21_cat
        ./s21_cat $flag "$test_file" > "$s21_cat_output" 2>/dev/null || true
        
        # Сравниваем вывод
        if compare_output "$cat_output" "$s21_cat_output" "$flag $test_file"; then
            ((success_count++))
        else
            ((fail_count++))
        fi
        
        # Удаляем временные файлы
        rm -f "$cat_output" "$s21_cat_output"
    done
done

echo
echo "2. Тестирование комбинаций флагов:"
echo "----------------------------------"

for combo in "${flag_combinations[@]}"; do
    for test_file in "${test_files[@]}"; do
        # Создаем временные файлы для вывода
        cat_output=$(mktemp)
        s21_cat_output=$(mktemp)
        
        # Запускаем оригинальный cat
        cat $combo "$test_file" > "$cat_output" 2>/dev/null || true
        
        # Запускаем s21_cat
        ./s21_cat $combo "$test_file" > "$s21_cat_output" 2>/dev/null || true
        
        # Сравниваем вывод
        if compare_output "$cat_output" "$s21_cat_output" "$combo $test_file"; then
            ((success_count++))
        else
            ((fail_count++))
        fi
        
        # Удаляем временные файлы
        rm -f "$cat_output" "$s21_cat_output"
    done
done

echo
echo "3. Тестирование со стандартным вводом:"
echo "--------------------------------------"

# Тестирование с pipe
test_string="Hello\nWorld\n\nTest"
for flag in "${flags[@]:0:6}"; do  # Берем только основные флаги
    cat_output=$(mktemp)
    s21_cat_output=$(mktemp)
    
    echo -e "$test_string" | cat $flag > "$cat_output" 2>/dev/null
    echo -e "$test_string" | ./s21_cat $flag > "$s21_cat_output" 2>/dev/null
    
    if compare_output "$cat_output" "$s21_cat_output" "$flag (stdin)"; then
        ((success_count++))
    else
        ((fail_count++))
    fi
    
    rm -f "$cat_output" "$s21_cat_output"
done

echo
echo "4. Специальные тесты:"
echo "---------------------"

# Тест с несколькими файлами
cat_output=$(mktemp)
s21_cat_output=$(mktemp)
cat -n test1.txt test2.txt > "$cat_output"
./s21_cat -n test1.txt test2.txt > "$s21_cat_output"
if compare_output "$cat_output" "$s21_cat_output" "-n с несколькими файлами"; then
    ((success_count++))
else
    ((fail_count++))
fi
rm -f "$cat_output" "$s21_cat_output"

# Тест с несуществующим файлом
cat_output=$(mktemp)
s21_cat_output=$(mktemp)
cat -n nonexistent.txt test1.txt 2>/dev/null > "$cat_output" || true
./s21_cat -n nonexistent.txt test1.txt 2>/dev/null > "$s21_cat_output" || true
if compare_output "$cat_output" "$s21_cat_output" "с несуществующим файлом"; then
    ((success_count++))
else
    ((fail_count++))
fi
rm -f "$cat_output" "$s21_cat_output"

echo
echo "=== Результаты тестирования ==="
echo "Успешных тестов: $success_count"
echo "Неудачных тестов: $fail_count"
echo "Всего тестов: $((success_count + fail_count))"

cleanup() {
    rm -f "test1.txt" "test2.txt" "test3.txt" "empty.txt" "large.txt"
}

trap cleanup EXIT
