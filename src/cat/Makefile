CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -D_GNU_SOURCE
TARGET = s21_cat
SOURCES = s21_cat.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all clean test rebuild install uninstall

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

rebuild: clean all

test: $(TARGET)
	@echo "Running s21_cat tests..."
	@bash test.bash

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

uninstall:
	rm -f /usr/local/bin/$(TARGET)

style:
	clang-format -style=Google -n *.c *.h

leaks: $(TARGET)
	valgrind --tool=memcheck --leak-check=yes ./$(TARGET) test.txt