#include <limits.h>
#include <stdio.h>
#include <string.h>
#include "maze.h"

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

static void poison_maze(Maze *m, char *dummy_ptr)
{
    m->rows = 999;
    m->cols = 888;
    m->grid = dummy_ptr;
    m->start_r = 77;
    m->start_c = 66;
    m->goal_r = 55;
    m->goal_c = 44;
}

static void test_init_null_and_invalid_dims(void)
{
    printf("[Test] maze_init: NULL & invalid dimensions (0x0, 1x1, 2x2, negative)\n");

    CHECK(maze_init(NULL, 5, 5) == 0, "NULL Maze* must return 0");
    CHECK(maze_init(NULL, 0, 0) == 0, "NULL Maze* with 0x0 must return 0");

    const int bad_dims[][2] = {
        {0, 0},
        {0, 5},
        {5, 0},
        {1, 1},
        {2, 2},
        {2, 5},
        {5, 2},
        {-1, 5},
        {5, -1},
        {-3, -3},
        {INT_MIN, 5},
        {5, INT_MIN},
        {INT_MIN, INT_MIN}
    };

    char sentinel = 'X';
    size_t count = sizeof(bad_dims) / sizeof(bad_dims[0]);
    for (size_t i = 0; i < count; i++) {
        Maze m;
        poison_maze(&m, &sentinel);
        int ok = maze_init(&m, bad_dims[i][0], bad_dims[i][1]);
        CHECK(ok == 0, "invalid dimension must return 0");
        CHECK(m.grid == NULL, "failed maze_init must clear m.grid to NULL (no wild pointer)");
        CHECK(m.rows == 0 && m.cols == 0, "failed maze_init must reset rows/cols to 0");
        /* Safe to call maze_free even after failed init */
        maze_free(&m);
    }
}

static void test_init_overflow_defense(void)
{
    printf("[Test] maze_init: integer overflow / huge allocation defense\n");

    const int overflow_dims[][2] = {
        {50000, 50000},     /* 2.5e9 > INT_MAX (signed 32-bit overflow!) */
        {65536, 65536},     /* 2^32 wraps to 0 in 32-bit int! */
        {INT_MAX, 3},
        {3, INT_MAX},
        {INT_MAX, INT_MAX}
    };

    char sentinel = 'Y';
    size_t count = sizeof(overflow_dims) / sizeof(overflow_dims[0]);
    for (size_t i = 0; i < count; i++) {
        Maze m;
        poison_maze(&m, &sentinel);
        int ok = maze_init(&m, overflow_dims[i][0], overflow_dims[i][1]);
        CHECK(ok == 0, "overflowing / huge dimension must be rejected safely");
        CHECK(m.grid == NULL, "rejected overflow init must leave m.grid == NULL");
        CHECK(m.rows == 0 && m.cols == 0, "rejected overflow init must leave rows/cols == 0");
        maze_free(&m);
    }
}

static void test_init_min_valid_3x3(void)
{
    printf("[Test] maze_init: minimum valid size 3x3\n");

    Maze m;
    int ok = maze_init(&m, 3, 3);
    CHECK(ok == 1, "3x3 must be accepted as minimum legal size");
    if (ok == 1) {
        CHECK(m.grid != NULL, "3x3 grid must be non-NULL");
        CHECK(m.rows == 3 && m.cols == 3, "3x3 rows/cols must be 3");
        CHECK(m.start_r == 1 && m.start_c == 1, "3x3 start must be (1, 1)");
        CHECK(m.goal_r == 1 && m.goal_c == 1, "3x3 goal must be (1, 1)");
        int all_wall = 1;
        for (int i = 0; i < 9; i++) {
            if (m.grid[i] != '#') {
                all_wall = 0;
                break;
            }
        }
        CHECK(all_wall, "all 9 cells in 3x3 must be initialized to '#'");
    }
    maze_free(&m);
}

static void test_init_rectangular_and_free_lifecycle(void)
{
    printf("[Test] maze_init & maze_free: rectangular 5x7, metadata reset, double-free, re-init\n");

    /* NULL free must not crash */
    maze_free(NULL);

    Maze m;
    int ok = maze_init(&m, 5, 7);
    CHECK(ok == 1, "5x7 init must succeed");
    if (ok == 1) {
        CHECK(m.grid != NULL, "5x7 grid must be non-NULL");
        CHECK(m.rows == 5 && m.cols == 7, "5x7 rows/cols must match");
        CHECK(m.start_r == 1 && m.start_c == 1, "5x7 start must be (1, 1)");
        CHECK(m.goal_r == 3 && m.goal_c == 5, "5x7 goal must be (3, 5)");

        int all_wall = 1;
        for (int i = 0; i < 5 * 7; i++) {
            if (m.grid[i] != '#') {
                all_wall = 0;
                break;
            }
        }
        CHECK(all_wall, "all 35 cells in 5x7 must be initialized to '#'");
    }

    maze_free(&m);
    CHECK(m.grid == NULL, "maze_free must set grid = NULL");
    CHECK(m.rows == 0 && m.cols == 0, "maze_free must reset rows/cols to 0");

    /* Double / triple free defense */
    maze_free(&m);
    maze_free(&m);
    CHECK(m.grid == NULL, "double free must keep grid == NULL");

    /* Clean re-initialization after free */
    ok = maze_init(&m, 7, 5);
    CHECK(ok == 1, "re-init after free (7x5) must succeed");
    if (ok == 1) {
        CHECK(m.rows == 7 && m.cols == 5, "re-init rows/cols must be 7x5");
        CHECK(m.goal_r == 5 && m.goal_c == 3, "re-init goal must be (5, 3)");
    }
    maze_free(&m);
}

static void test_cell_get_and_set(void)
{
    printf("[Test] maze_cell & maze_set_cell: bounds, NULL, freed maze, non-square indexing\n");

    /* NULL and empty/freed Maze checks */
    CHECK(maze_cell(NULL, 0, 0) == '\0', "maze_cell(NULL) must return '\\0'");
    CHECK(maze_set_cell(NULL, 0, 0, '.') == 0, "maze_set_cell(NULL) must return 0");

    Maze empty = {0, 0, NULL, 0, 0, 0, 0};
    CHECK(maze_cell(&empty, 0, 0) == '\0', "maze_cell on empty maze must return '\\0'");
    CHECK(maze_set_cell(&empty, 0, 0, '.') == 0, "maze_set_cell on empty maze must return 0");

    Maze m;
    if (!maze_init(&m, 5, 7)) {
        CHECK(0, "5x7 init failed, skipping cell tests");
        return;
    }

    /* Initial read */
    CHECK(maze_cell(&m, 0, 0) == '#', "initial (0,0) must be '#'");
    CHECK(maze_cell(&m, 4, 6) == '#', "initial (4,6) must be '#'");

    /* Out-of-bounds reads */
    CHECK(maze_cell(&m, -1, 0) == '\0', "r < 0 must return '\\0'");
    CHECK(maze_cell(&m, 0, -1) == '\0', "c < 0 must return '\\0'");
    CHECK(maze_cell(&m, 5, 0) == '\0', "r == rows must return '\\0'");
    CHECK(maze_cell(&m, 0, 7) == '\0', "c == cols must return '\\0'");
    CHECK(maze_cell(&m, 100, 100) == '\0', "large out-of-bounds must return '\\0'");

    /* Out-of-bounds writes */
    CHECK(maze_set_cell(&m, -1, 0, '.') == 0, "set r < 0 must return 0");
    CHECK(maze_set_cell(&m, 0, -1, '.') == 0, "set c < 0 must return 0");
    CHECK(maze_set_cell(&m, 5, 0, '.') == 0, "set r == rows must return 0");
    CHECK(maze_set_cell(&m, 0, 7, '.') == 0, "set c == cols must return 0");

    /* Non-square row-major check: write distinct values to every cell */
    for (int r = 0; r < m.rows; r++) {
        for (int c = 0; c < m.cols; c++) {
            char ch = (char)('a' + ((r * m.cols + c) % 26));
            CHECK(maze_set_cell(&m, r, c, ch) == 1, "valid maze_set_cell must return 1");
        }
    }
    for (int r = 0; r < m.rows; r++) {
        for (int c = 0; c < m.cols; c++) {
            char expected = (char)('a' + ((r * m.cols + c) % 26));
            CHECK(maze_cell(&m, r, c) == expected, "maze_cell must read back exact row-major char");
        }
    }

    maze_free(&m);

    /* Post-free access defense */
    CHECK(maze_cell(&m, 1, 1) == '\0', "maze_cell after maze_free must return '\\0'");
    CHECK(maze_set_cell(&m, 1, 1, '.') == 0, "maze_set_cell after maze_free must return 0");
}

static int is_walkable(char ch)
{
    return ch == '.' || ch == 'S' || ch == 'E';
}

static int verify_connected_bfs(const Maze *m)
{
    if (m == NULL || m->grid == NULL || m->rows < 3 || m->cols < 3) {
        return 0;
    }
    int total = m->rows * m->cols;
    unsigned char visited[4096];
    int queue[4096];
    if (total > 4096) {
        return 0;
    }
    memset(visited, 0, (size_t)total);

    int start_idx = m->start_r * m->cols + m->start_c;
    int goal_idx = m->goal_r * m->cols + m->goal_c;
    if (!is_walkable(maze_cell(m, m->start_r, m->start_c)) ||
        !is_walkable(maze_cell(m, m->goal_r, m->goal_c))) {
        return 0;
    }

    int head = 0, tail = 0;
    visited[start_idx] = 1;
    queue[tail++] = start_idx;

    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    while (head < tail) {
        int cur = queue[head++];
        if (cur == goal_idx) {
            return 1;
        }
        int r = cur / m->cols;
        int c = cur % m->cols;
        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (nr >= 0 && nr < m->rows && nc >= 0 && nc < m->cols) {
                int nidx = nr * m->cols + nc;
                if (!visited[nidx] && is_walkable(maze_cell(m, nr, nc))) {
                    visited[nidx] = 1;
                    queue[tail++] = nidx;
                }
            }
        }
    }
    return 0;
}

static void check_generated_maze(int rows, int cols, unsigned seed)
{
    Maze m1, m2;
    if (!maze_init(&m1, rows, cols) || !maze_init(&m2, rows, cols)) {
        CHECK(0, "maze_init failed in generate test");
        maze_free(&m1);
        maze_free(&m2);
        return;
    }

    CHECK(maze_generate(&m1, seed) == 1, "maze_generate must return 1");
    CHECK(maze_generate(&m2, seed) == 1, "second maze_generate with same seed must return 1");

    /* Determinism check */
    CHECK(memcmp(m1.grid, m2.grid, (size_t)rows * (size_t)cols) == 0,
          "same seed must produce identical maze");

    /* Outer border must remain all '#' */
    int border_ok = 1;
    for (int r = 0; r < rows; r++) {
        if (maze_cell(&m1, r, 0) != '#' || maze_cell(&m1, r, cols - 1) != '#') {
            border_ok = 0;
        }
    }
    for (int c = 0; c < cols; c++) {
        if (maze_cell(&m1, 0, c) != '#' || maze_cell(&m1, rows - 1, c) != '#') {
            border_ok = 0;
        }
    }
    CHECK(border_ok, "outer border of generated maze must be all '#'");

    /* Every cell must be a valid character */
    int chars_ok = 1;
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            char ch = maze_cell(&m1, r, c);
            if (ch != '#' && ch != '.' && ch != 'S' && ch != 'E') {
                chars_ok = 0;
            }
        }
    }
    CHECK(chars_ok, "all cells must be valid chars ('#', '.', 'S', 'E')");

    /* Start and goal must be walkable and connected */
    CHECK(is_walkable(maze_cell(&m1, m1.start_r, m1.start_c)), "start cell must be walkable");
    CHECK(is_walkable(maze_cell(&m1, m1.goal_r, m1.goal_c)), "goal cell must be walkable");
    CHECK(verify_connected_bfs(&m1) == 1, "start must be connected to goal");

    maze_free(&m1);
    maze_free(&m2);
}

static void test_generate(void)
{
    printf("[Test] maze_generate: NULL/empty defense, border, determinism, connectivity (odd & even)\n");

    CHECK(maze_generate(NULL, 42u) == 0, "maze_generate(NULL) must return 0");
    Maze empty = {0, 0, NULL, 0, 0, 0, 0};
    CHECK(maze_generate(&empty, 42u) == 0, "maze_generate on empty maze must return 0");

    /* 3x3 minimum size */
    check_generated_maze(3, 3, 1u);
    /* Odd dimensions */
    check_generated_maze(9, 11, 42u);
    check_generated_maze(15, 15, 2026u);
    /* Even dimensions (tricky: goal_r/goal_c may be even!) */
    check_generated_maze(8, 10, 99u);
    check_generated_maze(10, 8, 12345u);
}

static int write_raw_file(const char *path, const char *content)
{
    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        return 0;
    }
    size_t len = strlen(content);
    size_t written = fwrite(content, 1, len, fp);
    int rc = fclose(fp);
    return written == len && rc == 0;
}

static void check_roundtrip(int rows, int cols, unsigned seed, const char *tmp_path)
{
    Maze orig;
    Maze loaded;
    if (!maze_init(&orig, rows, cols)) {
        CHECK(0, "maze_init failed in roundtrip test");
        maze_free(&orig);
        return;
    }
    CHECK(maze_generate(&orig, seed) == 1, "maze_generate must succeed for roundtrip");
    CHECK(maze_save(&orig, tmp_path) == 1, "maze_save must return 1");

    char sentinel = 'Z';
    poison_maze(&loaded, &sentinel);
    CHECK(maze_load(&loaded, tmp_path) == 1, "maze_load must return 1");
    CHECK(loaded.rows == orig.rows && loaded.cols == orig.cols, "roundtrip rows/cols must match");
    CHECK(loaded.start_r == orig.start_r && loaded.start_c == orig.start_c,
          "roundtrip start coords must match");
    CHECK(loaded.goal_r == orig.goal_r && loaded.goal_c == orig.goal_c,
          "roundtrip goal coords must match");
    if (loaded.grid != NULL && orig.grid != NULL &&
        loaded.rows == orig.rows && loaded.cols == orig.cols) {
        CHECK(memcmp(loaded.grid, orig.grid, (size_t)rows * (size_t)cols) == 0,
              "roundtrip grid cells must match byte-for-byte");
    }

    maze_free(&orig);
    maze_free(&loaded);
    remove(tmp_path);
}

static void test_io(void)
{
    printf("[Test] maze_save & maze_load: NULL/invalid/corrupt defense, level1.map, roundtrip\n");

    const char *corrupt_path = "/tmp/test_maze_corrupt.map";
    const char *roundtrip_path = "/tmp/test_maze_roundtrip.map";
    char sentinel = 'Q';

    /* 1) NULL / empty / nonexistent defenses */
    Maze empty = {0, 0, NULL, 0, 0, 0, 0};
    CHECK(maze_save(NULL, roundtrip_path) == 0, "maze_save(NULL, path) must return 0");
    CHECK(maze_save(&empty, roundtrip_path) == 0, "maze_save(empty, path) must return 0");

    Maze valid;
    if (maze_init(&valid, 5, 5)) {
        CHECK(maze_save(&valid, NULL) == 0, "maze_save(m, NULL) must return 0");
        CHECK(maze_save(&valid, "") == 0, "maze_save(m, \"\") must return 0");
        maze_free(&valid);
    }

    CHECK(maze_load(NULL, "assets/levels/level1.map") == 0, "maze_load(NULL, path) must return 0");

    Maze m;
    poison_maze(&m, &sentinel);
    CHECK(maze_load(&m, NULL) == 0, "maze_load(m, NULL) must return 0");
    CHECK(m.grid == NULL && m.rows == 0 && m.cols == 0,
          "failed maze_load(NULL path) must reset Maze to empty");
    maze_free(&m);

    poison_maze(&m, &sentinel);
    CHECK(maze_load(&m, "") == 0, "maze_load(m, \"\") must return 0");
    CHECK(m.grid == NULL && m.rows == 0 && m.cols == 0,
          "failed maze_load(empty path) must reset Maze to empty");
    maze_free(&m);

    poison_maze(&m, &sentinel);
    CHECK(maze_load(&m, "/tmp/definitely_nonexistent_maze_12345.map") == 0,
          "maze_load on nonexistent file must return 0");
    CHECK(m.grid == NULL && m.rows == 0 && m.cols == 0,
          "failed maze_load(missing file) must reset Maze to empty");
    maze_free(&m);

    /* 2) Corrupt file format defenses */
    const char *corrupt_cases[] = {
        /* Truncated grid */
        "3 3\n1 1 1 1\n###\n#S#\n",
        /* Invalid cell character 'X' */
        "3 3\n1 1 1 1\n###\n#X#\n###\n",
        /* Too small dimensions 2x2 */
        "2 2\n1 1 1 1\n##\n##\n",
        /* Out-of-bounds goal coordinates */
        "3 3\n1 1 3 1\n###\n#S#\n###\n",
        /* Non-numeric header */
        "abc def\n1 1 1 1\n###\n#S#\n###\n"
    };
    size_t n_corrupt = sizeof(corrupt_cases) / sizeof(corrupt_cases[0]);
    for (size_t i = 0; i < n_corrupt; i++) {
        CHECK(write_raw_file(corrupt_path, corrupt_cases[i]) == 1,
              "helper must write corrupt test map");
        poison_maze(&m, &sentinel);
        CHECK(maze_load(&m, corrupt_path) == 0, "maze_load must reject corrupt map");
        CHECK(m.grid == NULL && m.rows == 0 && m.cols == 0,
              "rejected corrupt maze_load must leave Maze empty with no leak");
        maze_free(&m);
    }
    remove(corrupt_path);

    /* 3) Load assets/levels/level1.map */
    poison_maze(&m, &sentinel);
    int loaded_lvl = maze_load(&m, "assets/levels/level1.map");
    CHECK(loaded_lvl == 1, "maze_load(\"assets/levels/level1.map\") must return 1");
    if (loaded_lvl == 1) {
        CHECK(m.rows == 11 && m.cols == 13, "level1.map must be 11x13");
        CHECK(m.start_r == 1 && m.start_c == 1, "level1.map start must be (1,1)");
        CHECK(m.goal_r == 9 && m.goal_c == 11, "level1.map goal must be (9,11)");
        CHECK(maze_cell(&m, 1, 1) == 'S', "level1.map (1,1) must be 'S'");
        CHECK(maze_cell(&m, 9, 11) == 'E', "level1.map (9,11) must be 'E'");
        CHECK(verify_connected_bfs(&m) == 1, "level1.map must be solvable");
    }
    maze_free(&m);

    /* 4) Round-trip save -> load consistency (odd & even dimensions) */
    check_roundtrip(9, 11, 42u, roundtrip_path);
    check_roundtrip(8, 10, 99u, roundtrip_path);
}

int main(int argc, char **argv)
{
    int run_init = 1;
    int run_cell = 1;
    int run_gen = 1;
    int run_io = 1;

    if (argc > 1) {
        if (strcmp(argv[1], "init") == 0) {
            run_cell = 0;
            run_gen = 0;
            run_io = 0;
        } else if (strcmp(argv[1], "cell") == 0) {
            run_init = 0;
            run_gen = 0;
            run_io = 0;
        } else if (strcmp(argv[1], "gen") == 0) {
            run_init = 0;
            run_cell = 0;
            run_io = 0;
        } else if (strcmp(argv[1], "io") == 0) {
            run_init = 0;
            run_cell = 0;
            run_gen = 0;
        }
    }

    printf("=== 迷宫引擎极端边界自测套件 (Virtual Teammate B) ===\n");
    if (run_init) {
        test_init_null_and_invalid_dims();
        test_init_overflow_defense();
        test_init_min_valid_3x3();
        test_init_rectangular_and_free_lifecycle();
    }
    if (run_cell) {
        test_cell_get_and_set();
    }
    if (run_gen) {
        test_generate();
    }
    if (run_io) {
        test_io();
    }

    printf("\n=== 汇总: %d passed, %d failed ===\n", g_passed, g_failed);
    return g_failed == 0 ? 0 : 1;
}
