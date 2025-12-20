CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic

# Имена файлов
SRCS = s21_grep.c utils.c
OBJS = $(SRCS:.c=.o)
TARGET = s21_grep
HEADER = s21_grep.h

# Цели по умолчанию
all: $(TARGET)

# Сборка основной программы
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Компиляция объектных файлов
%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

# Очистка
clean:
	rm -f $(OBJS) $(TARGET)

# Пересборка
rebuild: clean all

# Тестирование
test_1: $(TARGET)
	./$(TARGET) -E '\b[1-9][0-9]{3,}\b|\b1[1-9][0-9]{2}\b|\b2[0-9]{3}\b' ../grep_test/test_grep.txt
test_2: $(TARGET)
	./$(TARGET) -e "apple" -e "banana" ../grep_test/test_grep2.txt
test_3: $(TARGET)
	./$(TARGET) -c -v "excluded" ../grep_test/test_grep2.txt
test_4: $(TARGET)
	./$(TARGET) -n -i "error" ../grep_test/test_grep2.txt
test_5: $(TARGET)
	./$(TARGET) -n 'cat' ../grep_test/test_grep*.txt
test_6: $(TARGET)
	./$(TARGET) -l 'cat' ../grep_test/test_grep*.txt
	 
# Стиль кода (если используется cppcheck или clang-format)
style:
	clang-format -i *.c *.h

# Проверка на утечки памяти (если установлен valgrind)
leak_1: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) -E '\b[1-9][0-9]{3,}\b|\b1[1-9][0-9]{2}\b|\b2[0-9]{3}\b' ../grep_test/test_grep.txt 2>&1
leak_2: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) -e "apple" -e "banana" ../grep_test/test_grep2.txt 2>&1
leak_3: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) -c -v "excluded" ../grep_test/test_grep2.txt 2>&1

.PHONY: all clean rebuild test style leak