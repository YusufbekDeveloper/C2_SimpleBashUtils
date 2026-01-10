CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic
TARGET = s21_grep
SOURCES = s21_grep.c
OBJECTS = $(SOURCES:.c=.o)
HEADERS = s21_grep.h

.PHONY: all clean test rebuild

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

rebuild: clean all

test: $(TARGET)
	bash test_grep.bash

# Install dependencies (if needed)
install:
	@echo "No additional dependencies required"

# Linting
lint:
	@echo "Running basic syntax check..."
	$(CC) $(CFLAGS) -fsyntax-only $(SOURCES)

# Memory check (requires valgrind)
memcheck: $(TARGET)
	valgrind --tool=memcheck --leak-check=full --track-origins=yes ./$(TARGET) -e "test" test_file.txt

# Debug build
debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

# Style check (basic)
style:
	@echo "Please run cpplint or similar tool for complete style checking"
	@echo "Checking for basic formatting issues..."
	@grep -n "	" *.c *.h || echo "No tabs found (good)"
	@grep -n " $$" *.c *.h || echo "No trailing spaces found (good)"