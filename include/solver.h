#ifndef SOLVER_H
#define SOLVER_H

#include "maze.h"

typedef struct
{
    int *steps;
    int length;
}Path;


int solver_bfs(const Maze *m, Path *out);

void path_free(Path *p);

#endif