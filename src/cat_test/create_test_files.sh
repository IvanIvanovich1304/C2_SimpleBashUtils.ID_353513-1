#!/bin/bash
# create_test_files.sh - создание тестовых файлов для cat

# 1. Простой файл
echo "Создаем test1.txt..."
cat > test1.txt << EOF
Line 1
Line 2
Line 3
Line 4
Line 5
EOF

# 2. Файл с пустыми строками
echo "Создаем test2.txt..."
cat > test2.txt << EOF
First line

Third line after empty


Multiple empty lines above
EOF

# 3. Файл с табами и непечатаемыми символами
echo "Создаем test3.txt..."
cat > test3.txt << 'EOF'
Line with tab:	tab here
Line with control chars:
Special: ^A^B^C
End of lines with $ signs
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
