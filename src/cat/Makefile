CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic -g

TARGET = s21_cat
SOURCES = s21_cat.c
OBJS = $(SOURCES:.c=.o)
HEADERS = s21_cat.h
TEST_SCRIPT = ../cat_test/test_cat.sh

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f $(OBJS) $(TARGET)

rebuild: clean all

test: $(TARGET)
	chmod +x $(TEST_SCRIPT)
	./$(TEST_SCRIPT)
	

style:
	clang-format -i *.c *.h

leak: $(TARGET)
	chmod +x $(TEST_SCRIPT)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TEST_SCRIPT)

.PHONY: all clean rebuild test style leak