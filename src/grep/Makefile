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
test: $(TARGET)
	@echo "Running basic tests..."
	@echo "Test 1: Search for pattern in file"
	@echo "hello world" > test1.txt
	@echo "test line" >> test1.txt
	@./$(TARGET) "hello" test1.txt || true
	@rm -f test1.txt

# Стиль кода (если используется cppcheck или clang-format)
style:
	clang-format -i *.c *.h

# Проверка на утечки памяти (если установлен valgrind)
leak: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) "pattern" test.txt 2>&1

.PHONY: all clean rebuild test style leak