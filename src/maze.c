#include "maze.h"

int maze_init(Maze *m, int rows, int cols)
{
    (void)m; (void)rows; (void)cols;
    return 0;
}

void maze_free(Maze *m)
{
    (void)m;
}

int maze_generate(Maze *m, unsigned seed)
{
    (void)m; (void)seed;
    return 0;
}

char maze_cell(const Maze *m, int r, int c)
{
    (void)m; (void)r; (void)c;
    return '\0';
}

int  maze_set_cell(Maze *m, int r, int c, char ch)
{
    (void)m; (void)r; (void)c; (void)ch;
    return 0;
}

int maze_save(const Maze *m, const char *path)
{
    (void)m; (void)path;
    return 0;
}

int maze_load(Maze *m, const char *path)
{
    (void)m; (void)path;
    return 0;
}