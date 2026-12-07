CC = gcc
AR = ar

CFLAGS = -Wall -Wextra -Iheaders

TARGET = libimplcc20.a
OBJECTS = src/implcc20.o

TEST_SOURCE = library_example/main.c
TEST_BINARY = main

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(AR) rcs $@ $^

src/implcc20.o: src/implcc20.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	$(CC) $(TEST_SOURCE) -L. -limplcc20 -I./headers -o $(TEST_BINARY)
	./$(TEST_BINARY)

clean:
	rm -f $(OBJECTS) $(TARGET) $(TEST_BINARY)

.PHONY: all test clean
