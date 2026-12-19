#ifndef MAZE_H
#define MAZE_H

typedef struct{
    int rows;
    int cols;
    char *grid;
    int start_r;
    int start_c;
    int goal_r;
    int goal_c;
} Maze;

int maze_init(Maze *m, int rows, int cols);
void maze_free(Maze *m);
int maze_generate(Maze *m, unsigned seed);
char maze_cell(const Maze *m, int r, int c);
int maze_set_cell(Maze *m, int r, int c, char ch);
int maze_save(const Maze *m, const char *path);
int maze_load(Maze *m, const char *path);

#endif