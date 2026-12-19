#include <stdio.h>
#include "maze.h"
#include "solver.h"

static int g_passed = 0;
static int g_failed = 0;

#define CHECK(cond, msg)                                                      \
    do {                                                                      \
        if (cond) {                                                           \
            g_passed++;                                                       \
        } else {                                                              \
            g_failed++;                                                       \
            printf("  [FAIL] %s (line %d): %s\n", __func__, __LINE__, (msg)); \
        }                                                                     \
    } while (0)

static void poison_path(Path *p, int *dummy_ptr)
{
    p->steps = dummy_ptr;
    p->length = 999;
}

static int is_walkable(char ch)
{
    return ch == '.' || ch == 'S' || ch == 'E';
}

static int int_abs_diff(int a, int b)
{
    return a >= b ? (a - b) : (b - a);
}

static void verify_valid_path(const Maze *m, const Path *p)
{
    CHECK(p->steps != NULL, "valid Path must have non-NULL steps");
    CHECK(p->length >= 1, "valid Path must have length >= 1");
    if (p->steps == NULL || p->length < 1) {
        return;
    }

    int total = m->rows * m->cols;
    int start_idx = m->start_r * m->cols + m->start_c;
    int goal_idx = m->goal_r * m->cols + m->goal_c;

    CHECK(p->steps[0] == start_idx, "path must start at (start_r, start_c)");
    CHECK(p->steps[p->length - 1] == goal_idx, "path must end at (goal_r, goal_c)");

    int all_walkable = 1;
    int all_adjacent = 1;
    for (int i = 0; i < p->length; i++) {
        int idx = p->steps[i];
        if (idx < 0 || idx >= total) {
            all_walkable = 0;
            all_adjacent = 0;
            break;
        }
        int r = idx / m->cols;
        int c = idx % m->cols;
        if (!is_walkable(maze_cell(m, r, c))) {
            all_walkable = 0;
        }
        if (i > 0) {
            int prev = p->steps[i - 1];
            int pr = prev / m->cols;
            int pc = prev % m->cols;
            int dist = int_abs_diff(r, pr) + int_abs_diff(c, pc);
            if (dist != 1) {
                all_adjacent = 0;
            }
        }
    }

    CHECK(all_walkable, "every cell along path must be in bounds and walkable");
    CHECK(all_adjacent, "consecutive path steps must be 4-neighbor adjacent");
}

static void test_solver_null_and_invalid(void)
{
    printf("[Test] solver_bfs & path_free: NULL, empty maze, blocked start/goal\n");

    int sentinel = 42;

    /* path_free(NULL) must not crash */
    path_free(NULL);

    Path p;
    poison_path(&p, &sentinel);
    CHECK(solver_bfs(NULL, &p) == 0, "solver_bfs(NULL, &p) must return 0");
    CHECK(p.steps == NULL && p.length == 0, "failed solver_bfs must reset Path to empty");
    path_free(&p);

    Maze empty = {0, 0, NULL, 0, 0, 0, 0};
    poison_path(&p, &sentinel);
    CHECK(solver_bfs(&empty, &p) == 0, "solver_bfs on empty maze must return 0");
    CHECK(p.steps == NULL && p.length == 0, "failed solver_bfs on empty maze must reset Path");
    path_free(&p);

    Maze m;
    if (!maze_init(&m, 5, 5)) {
        CHECK(0, "maze_init failed");
        return;
    }
    CHECK(solver_bfs(&m, NULL) == 0, "solver_bfs(&m, NULL) must return 0");

    /* Uncarved maze: start and goal are both '#' */
    poison_path(&p, &sentinel);
    CHECK(solver_bfs(&m, &p) == 0, "solver_bfs with blocked start/goal must return 0");
    CHECK(p.steps == NULL && p.length == 0, "blocked start/goal must reset Path");
    path_free(&p);

    /* Start walkable, goal still blocked '#' */
    maze_set_cell(&m, m.start_r, m.start_c, 'S');
    poison_path(&p, &sentinel);
    CHECK(solver_bfs(&m, &p) == 0, "solver_bfs with blocked goal must return 0");
    CHECK(p.steps == NULL && p.length == 0, "blocked goal must reset Path");
    path_free(&p);

    maze_free(&m);
}

static void test_solver_min_3x3(void)
{
    printf("[Test] solver_bfs: 3x3 minimum size (start == goal) & path_free double-free\n");

    Maze m;
    if (!maze_init(&m, 3, 3)) {
        CHECK(0, "3x3 maze_init failed");
        return;
    }
    CHECK(maze_generate(&m, 1u) == 1, "3x3 maze_generate must succeed");

    Path p;
    CHECK(solver_bfs(&m, &p) == 1, "3x3 solver_bfs must return 1");
    CHECK(p.length == 1, "3x3 path length must be 1 when start == goal");
    if (p.steps != NULL && p.length >= 1) {
        CHECK(p.steps[0] == 1 * 3 + 1, "3x3 single step must be index 4 (1,1)");
    }
    verify_valid_path(&m, &p);

    path_free(&p);
    CHECK(p.steps == NULL && p.length == 0, "path_free must reset steps=NULL and length=0");
    path_free(&p);
    CHECK(p.steps == NULL && p.length == 0, "double path_free must be safe");

    maze_free(&m);
}

static void test_solver_unsolvable(void)
{
    printf("[Test] solver_bfs: unsolvable 5x5 maze\n");

    Maze m;
    if (!maze_init(&m, 5, 5)) {
        CHECK(0, "5x5 maze_init failed");
        return;
    }
    maze_set_cell(&m, 1, 1, 'S');
    maze_set_cell(&m, 1, 2, '.');
    maze_set_cell(&m, 3, 3, 'E');

    int sentinel = 7;
    Path p;
    poison_path(&p, &sentinel);
    CHECK(solver_bfs(&m, &p) == 0, "unsolvable maze must return 0");
    CHECK(p.steps == NULL && p.length == 0, "unsolvable maze must leave Path empty");
    path_free(&p);

    maze_free(&m);
}

static void test_solver_shortest_path_optimality(void)
{
    printf("[Test] solver_bfs: shortest path optimality (length 5 vs detour 13)\n");

    Maze m;
    if (!maze_init(&m, 7, 7)) {
        CHECK(0, "7x7 maze_init failed");
        return;
    }
    m.start_r = 1;
    m.start_c = 1;
    m.goal_r = 1;
    m.goal_c = 5;

    /* Short top corridor: (1,1)->(1,2)->(1,3)->(1,4)->(1,5) => length 5 */
    for (int c = 1; c <= 5; c++) {
        maze_set_cell(&m, 1, c, '.');
    }
    /* Long bottom detour: down col 1 to row 5, across row 5 to col 5, up col 5 to row 1 => length 13 */
    for (int r = 2; r <= 5; r++) {
        maze_set_cell(&m, r, 1, '.');
        maze_set_cell(&m, r, 5, '.');
    }
    for (int c = 1; c <= 5; c++) {
        maze_set_cell(&m, 5, c, '.');
    }
    maze_set_cell(&m, m.start_r, m.start_c, 'S');
    maze_set_cell(&m, m.goal_r, m.goal_c, 'E');

    Path p;
    CHECK(solver_bfs(&m, &p) == 1, "7x7 dual-path maze must return 1");
    CHECK(p.length == 5, "BFS must pick shortest path of length 5 (not 13)");
    verify_valid_path(&m, &p);

    path_free(&p);
    maze_free(&m);
}

static void test_solver_generated_and_level1(void)
{
    printf("[Test] solver_bfs: level1.map + generated odd/even mazes\n");

    Maze m;
    Path p;

    CHECK(maze_load(&m, "assets/levels/level1.map") == 1, "load level1.map for solver");
    if (m.grid != NULL) {
        CHECK(solver_bfs(&m, &p) == 1, "level1.map must be solvable");
        CHECK(p.length > 1, "level1.map path length must be > 1");
        verify_valid_path(&m, &p);
        path_free(&p);
    }
    maze_free(&m);

    const int dims[][2] = {
        {9, 11},
        {8, 10},
        {15, 15}
    };
    const unsigned seeds[] = {42u, 99u, 2026u};

    for (size_t i = 0; i < 3; i++) {
        if (!maze_init(&m, dims[i][0], dims[i][1])) {
            CHECK(0, "maze_init failed in generated solver test");
            continue;
        }
        CHECK(maze_generate(&m, seeds[i]) == 1, "maze_generate must succeed");
        CHECK(solver_bfs(&m, &p) == 1, "generated maze must be solvable by BFS");
        verify_valid_path(&m, &p);
        path_free(&p);
        maze_free(&m);
    }
}

int main(void)
{
    printf("=== BFS 寻路引擎自测套件 (Virtual Teammate B) ===\n");

    test_solver_null_and_invalid();
    test_solver_min_3x3();
    test_solver_unsolvable();
    test_solver_shortest_path_optimality();
    test_solver_generated_and_level1();

    printf("\n=== 汇总: %d passed, %d failed ===\n", g_passed, g_failed);
    return g_failed == 0 ? 0 : 1;
}
