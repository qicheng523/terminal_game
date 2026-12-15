CC      := gcc
INC     := -Iinclude

# Strict C11 flags (zero warnings allowed)
WARN_FLAGS := -std=c11 -Wall -Wextra -Werror -Wpedantic
ASAN_FLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer -g
VG_FLAGS   := -g -O0

CFLAGS      := $(WARN_FLAGS) $(ASAN_FLAGS) $(INC)
CFLAGS_VG   := $(WARN_FLAGS) $(VG_FLAGS) $(INC)

BUILD_DIR   := build
TEST_MAZE   := $(BUILD_DIR)/test_maze
TEST_MAZE_VG := $(BUILD_DIR)/test_maze_vg

MAZE_SRCS   := src/maze.c

.PHONY: all test test-maze test-init test-cell test-gen memcheck memcheck-init clean help

all: test

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TEST_MAZE): tests/test_maze.c $(MAZE_SRCS) include/maze.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_maze.c $(MAZE_SRCS) -o $@

test-maze: $(TEST_MAZE)
	./$(TEST_MAZE)

test-init: $(TEST_MAZE)
	./$(TEST_MAZE) init

test-cell: $(TEST_MAZE)
	./$(TEST_MAZE) cell

test-gen: $(TEST_MAZE)
	./$(TEST_MAZE) gen

test: test-maze

# Valgrind cannot run ASan-instrumented binaries; compile a dedicated debug binary.
$(TEST_MAZE_VG): tests/test_maze.c $(MAZE_SRCS) include/maze.h | $(BUILD_DIR)
	$(CC) $(CFLAGS_VG) tests/test_maze.c $(MAZE_SRCS) -o $@

memcheck: $(TEST_MAZE_VG)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(TEST_MAZE_VG)

memcheck-init: $(TEST_MAZE_VG)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(TEST_MAZE_VG) init

clean:
	rm -rf $(BUILD_DIR)

help:
	@echo "Available targets:"
	@echo "  make test       - Build and run maze unit tests with ASan + UBSan"
	@echo "  make test-maze  - Build and run tests/test_maze.c with ASan + UBSan"
	@echo "  make memcheck   - Build without ASan and run Valgrind full leak check"
	@echo "  make clean      - Remove build/ artifacts"
