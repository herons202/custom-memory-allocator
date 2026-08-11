CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -fPIC
SRC = src/my_allocator.c
TEST_SRC = tests/test_main.c

all: test_runner libmy_allocator.so

test_runner: $(SRC) $(TEST_SRC)
	$(CC) $(CFLAGS) $^ -o $@

libmy_allocator.so: $(SRC)
	$(CC) $(CFLAGS) -shared $^ -o $@

clean:
	rm -f test_runner libmy_allocator.so
