CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = s21_cat
SOURCES = s21_cat.c utils.c
HEADERS = s21_cat.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: all clean