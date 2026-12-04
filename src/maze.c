#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "maze.h"



int maze_init(Maze *m, int rows, int cols)
{
    if (m == NULL || rows <= 3 || cols <= 3)
    {
        return 0;
    }
    m->rows = rows;
    m->cols = cols;
    int total = m->rows * m->cols;
    m->grid = (char *)malloc(total * sizeof(char));
    if (m->grid == NULL)
    {
        return 0;
    }
    memset(m->grid, '#', total);
    m->start_r = 1;
    m->start_c = 1;
    m->goal_r = rows - 2;
    m->goal_c = cols - 2;
    return 1;
}

void maze_free(Maze *m)
{
    if (m == NULL)
    {
        return;
    }
    if (m->grid != NULL)
    {
        free(m->grid);
        m->grid = NULL;
    }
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