#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include "maze.h"
#include "solver.h"

void path_free(Path *p)
{
    if (p == NULL)
    {
        return; 
    }
    free(p->steps);
    p->steps = NULL;
    p->length = 0;
}

static int is_walkable(char ch)
{
    if (ch == '.' || ch == 'S' || ch == 'E')
    {
        return 1;
    }
    return 0;
}

int solver_bfs(const Maze *m, Path *out)
{
    if (out == NULL)
    {
        return 0;
    }
    out->steps = NULL;
    out->length = 0;
    if (m == NULL || m->grid == NULL || m->rows < 3 || m->cols < 3)
    {
        return 0;
    }
    if (m->start_c < 0 || m->start_c >= m->cols || m->start_r < 0 || m->start_r >= m->rows || m->goal_c < 0 || m->goal_c >= m->cols || m->goal_r < 0 || m->goal_r >= m->rows)
    {
        return 0;
    }
    if (is_walkable(maze_cell(m, m->start_r, m->start_c)) == 0)
    {
        return 0;
    }
    if (is_walkable(maze_cell(m, m->goal_r, m->goal_c)) == 0)
    {
        return 0;
    }
    if (m->rows > INT_MAX / m->cols)
    {
        return 0;
    }
    size_t total = (size_t)m->rows * (size_t)m->cols;
    int *queue = NULL;
    queue = malloc(total * sizeof(int));
    unsigned char *visited = NULL;
    visited = calloc(total, sizeof(unsigned char));
    int *parent = malloc(total * sizeof(int));
    if (queue == NULL || parent == NULL || visited == NULL)
    {
        free(queue);
        free(visited);
        free(parent);
        return 0;
    }
    for (size_t i = 0; i < total; i++)
    {
        parent[i] = -1;
    }

    int start_idx = m->start_r * m->cols + m->start_c;
    int goal_idx = m->goal_r * m->cols + m->goal_c;
    int head = 0, tail = 0, found = 0;
    visited[start_idx] = 1;
    queue[tail++] = start_idx;
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    while (head < tail)
    {
        int cur = queue[head++];
        if (cur == goal_idx)
        {
            found = 1;
            break;
        }
        int r = cur / m->cols;
        int c = cur % m->cols;
        for (int d = 0; d < 4; d++)
        {
            int nr = r + dr[d];
            int nc = c + dc[d];
            if (is_walkable(maze_cell(m, nr, nc)))
            {
                int nidx = nr * m->cols + nc;
                if (!visited[nidx])
                {
                    visited[nidx] = 1;
                    parent[nidx] = cur;
                    queue[tail++] = nidx;
                }
            }
        }
    }
    if (found == 0)
    {
        free(queue);
        free(visited);
        free(parent);
        return 0;
    }
    int length = 0;
    int cur = goal_idx;
    while(cur != -1)
    {
        length++;
        cur = parent[cur];
    }
    int *steps = malloc((size_t)length * sizeof(int));
    if (steps == NULL)
    {
        free(queue);
        free(visited);
        free(parent);
        return 0;
    }
    cur = goal_idx;
    for (int i = length - 1; i >= 0; i--)
    {
        steps[i] = cur;
        cur = parent[cur];
    }
    out->steps = steps;
    out->length = length;
    free(queue);
    free(visited);
    free(parent);
    return 1;
}
