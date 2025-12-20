CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic

TARGET = s21_cat
SOURCES = s21_cat.c utils.c
OBJS = $(SOURCES:.c=.o)
HEADERS = s21_cat.h

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f $(OBJS) $(TARGET)

rebuild: clean all

test: $(TARGET)
	@echo "Running basic tests..."
	@echo "Test 1: Search for pattern in file"
	@echo "hello world" > test1.txt
	@echo "test line" >> test1.txt
	@./$(TARGET) "hello" test1.txt || true
	@rm -f test1.txt

style:
	clang-format -i *.c *.h

leak: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) ../cat_test/test.txt 2>&1

.PHONY: all clean rebuild test style leak