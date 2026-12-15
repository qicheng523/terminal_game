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

static void carve(Maze *m, int r, int c)
{
    maze_set_cell(m, r, c, '.');
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    int dirs[4] = {0, 1, 2, 3};
    for (int i = 3; i > 0; i--)
    {
        int j = rand() % (i + 1);
        int tmp = dirs[i];
        dirs[i] = dirs[j];
        dirs[j] = tmp;
    }
    for (int k = 0; k < 4; k++)
    {
        int d = dirs[k];
        int mr = r + dr[d];
        int mc = c + dc[d];
        int nr = r + dr[d] * 2;
        int nc = c + dc[d] * 2;
        if (nr >= 1 && nr <= m->rows - 2 && nc >= 1 && nc <= m->cols - 2 && maze_cell(m, nr, nc) == '#')
        {
            maze_set_cell(m, mr, mc, '.');
            carve(m, nr, nc);
        }
    }  
}

int maze_generate(Maze *m, unsigned seed)
{
    if (m == NULL || m->grid == NULL || m->rows < 3 || m->cols < 3)
    {
        return 0;
    }
    memset(m->grid, '#', (size_t)m->rows * (size_t)m->cols);
    srand(seed);
    carve(m, m->start_r, m->start_c);
    if (m->goal_c % 2 == 0 && m->goal_r % 2 == 0)
    {
        maze_set_cell(m, m->goal_r - 1, m->goal_c, '.');
    }
    maze_set_cell(m, m->start_r, m->start_c, 'S');
    maze_set_cell(m, m->goal_r, m->goal_c, 'E');
    return 1;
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