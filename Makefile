CC      := gcc
INC     := -Iinclude

# Strict C11 flags (zero warnings allowed)
WARN_FLAGS := -std=c11 -Wall -Wextra -Werror -Wpedantic
ASAN_FLAGS := -fsanitize=address,undefined -fno-omit-frame-pointer -g
VG_FLAGS   := -g -O0

CFLAGS      := $(WARN_FLAGS) $(ASAN_FLAGS) $(INC)
CFLAGS_VG   := $(WARN_FLAGS) $(VG_FLAGS) $(INC)

BUILD_DIR      := build
TEST_MAZE      := $(BUILD_DIR)/test_maze
TEST_MAZE_VG   := $(BUILD_DIR)/test_maze_vg
TEST_SOLVER    := $(BUILD_DIR)/test_solver
TEST_SOLVER_VG := $(BUILD_DIR)/test_solver_vg
GAME_BIN       := $(BUILD_DIR)/maze
GAME_BIN_VG    := $(BUILD_DIR)/maze_vg

MAZE_SRCS      := src/maze.c src/maze_io.c
SOLVER_SRCS    := src/solver.c
UI_SRCS        := src/ui.c
MAIN_SRC       := src/main.c
ALL_GAME_SRCS  := $(MAIN_SRC) $(UI_SRCS) $(SOLVER_SRCS) $(MAZE_SRCS)

.PHONY: all test test-maze test-init test-cell test-gen test-io test-solver check-ui game run memcheck memcheck-maze memcheck-init memcheck-solver memcheck-game clean help

all: game test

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

test-io: $(TEST_MAZE)
	./$(TEST_MAZE) io

$(TEST_SOLVER): tests/test_solver.c $(SOLVER_SRCS) $(MAZE_SRCS) include/solver.h include/maze.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_solver.c $(SOLVER_SRCS) $(MAZE_SRCS) -o $@

test-solver: $(TEST_SOLVER)
	./$(TEST_SOLVER)

test: test-maze test-solver

check-ui: src/ui.c include/ui.h include/maze.h include/solver.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c src/ui.c -o $(BUILD_DIR)/ui.o

$(GAME_BIN): $(ALL_GAME_SRCS) include/ui.h include/solver.h include/maze.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(ALL_GAME_SRCS) -o $@

game: $(GAME_BIN)

run: $(GAME_BIN)
	./$(GAME_BIN)

# Valgrind cannot run ASan-instrumented binaries; compile a dedicated debug binary.
$(TEST_MAZE_VG): tests/test_maze.c $(MAZE_SRCS) include/maze.h | $(BUILD_DIR)
	$(CC) $(CFLAGS_VG) tests/test_maze.c $(MAZE_SRCS) -o $@

$(TEST_SOLVER_VG): tests/test_solver.c $(SOLVER_SRCS) $(MAZE_SRCS) include/solver.h include/maze.h | $(BUILD_DIR)
	$(CC) $(CFLAGS_VG) tests/test_solver.c $(SOLVER_SRCS) $(MAZE_SRCS) -o $@

$(GAME_BIN_VG): $(ALL_GAME_SRCS) include/ui.h include/solver.h include/maze.h | $(BUILD_DIR)
	$(CC) $(CFLAGS_VG) $(ALL_GAME_SRCS) -o $@

memcheck-maze: $(TEST_MAZE_VG)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(TEST_MAZE_VG)

memcheck-init: $(TEST_MAZE_VG)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(TEST_MAZE_VG) init

memcheck-solver: $(TEST_SOLVER_VG)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(TEST_SOLVER_VG)

memcheck-game: $(GAME_BIN_VG)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./$(GAME_BIN_VG)

memcheck: memcheck-maze memcheck-solver

clean:
	rm -rf $(BUILD_DIR)

help:
	@echo "Available targets:"
	@echo "  make all             - Build game binary and run all unit tests (maze + solver)"
	@echo "  make test            - Build and run all unit tests (maze + solver) with ASan + UBSan"
	@echo "  make test-maze       - Build and run tests/test_maze.c with ASan + UBSan"
	@echo "  make test-io         - Build and run maze_save/maze_load I/O tests"
	@echo "  make test-solver     - Build and run tests/test_solver.c with ASan + UBSan"
	@echo "  make check-ui        - Compile-check src/ui.c with strict warnings"
	@echo "  make game            - Build playable terminal maze binary (build/maze)"
	@echo "  make run             - Build and launch the terminal maze game"
	@echo "  make memcheck        - Build without ASan and run Valgrind on maze + solver tests"
	@echo "  make memcheck-maze   - Run Valgrind leak check on maze tests"
	@echo "  make memcheck-solver - Run Valgrind leak check on solver tests"
	@echo "  make memcheck-game   - Run interactive game under Valgrind leak check"
	@echo "  make clean           - Remove build/ artifacts"
