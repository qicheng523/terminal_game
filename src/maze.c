#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "maze.h"



int maze_init(Maze *m, int rows, int cols)
{
    if (m == NULL)
    {
        return 0;
    }
    m->grid = NULL;
    m->rows = 0;
    m->cols = 0;
    m->start_r = 0;
    m->start_c = 0;
    m->goal_r = 0;
    m->goal_c = 0;
    if (rows < 3 || cols < 3)
    {
        return 0;
    }
    if (rows > INT_MAX / cols)
    {
        return 0;
    }
    size_t total = (size_t)rows * (size_t)cols;
    char *buf = malloc(total);
    if (buf == NULL)
    {
        return 0;
    }
    m->rows = rows;
    m->cols = cols;
    m->grid = buf;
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
    m->start_c = 0;
    m->start_r = 0;
    m->goal_c = 0;
    m->goal_r = 0;
    m->rows = 0;
    m->cols = 0;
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
    if (m == NULL || m->grid == NULL)
    {
        return '\0';
    }
    if (r < 0 || r >= m->rows || c < 0 || c >= m->cols)
    {
        return '\0';
    }
    size_t index = 0;
    index = (size_t)r * (size_t)m->cols + (size_t)c;
    return m->grid[index];
}

int maze_set_cell(Maze *m, int r, int c, char ch)
{
    if (m == NULL || m->grid == NULL)
    {
        return 0;
    }
    if (r < 0 || r >= m->rows || c < 0 || c >= m->cols)
    {
        return 0;
    }
    size_t index = 0;
    index = (size_t)r * (size_t)m->cols + (size_t)c;
    m->grid[index] = ch;
    return 1;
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