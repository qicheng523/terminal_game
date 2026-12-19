#include <stdio.h>
#include "maze.h"

/* Check whether a character is a valid maze cell symbol. */
static int is_valid_cell(int ch)
{
    return ch == '#' || ch == '.' || ch == 'S' || ch == 'E';
}

/* Reset all Maze fields to a safe empty state. */
static void reset_maze_fields(Maze *m)
{
    m->rows = 0;
    m->cols = 0;
    m->grid = NULL;
    m->start_r = 0;
    m->start_c = 0;
    m->goal_r = 0;
    m->goal_c = 0;
}

int maze_save(const Maze *m, const char *path)
{
    if (m == NULL || m->grid == NULL || path == NULL || path[0] == '\0' ||
        m->rows < 3 || m->cols < 3) {
        return 0;
    }

    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        return 0;
    }

    if (fprintf(fp, "%d %d\n%d %d %d %d\n",
                m->rows, m->cols,
                m->start_r, m->start_c,
                m->goal_r, m->goal_c) < 0) {
        fclose(fp);
        return 0;
    }

    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) {
            char ch = maze_cell(m, r, c);
            if (ch == '\0' || fputc((unsigned char)ch, fp) == EOF) {
                fclose(fp);
                return 0;
            }
        }
        if (fputc('\n', fp) == EOF) {
            fclose(fp);
            return 0;
        }
    }

    if (fclose(fp) != 0) {
        return 0;
    }
    return 1;
}

int maze_load(Maze *m, const char *path)
{
    if (m == NULL) {
        return 0;
    }
    reset_maze_fields(m);

    if (path == NULL || path[0] == '\0') {
        return 0;
    }

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return 0;
    }

    int rows = 0;
    int cols = 0;
    int sr = 0;
    int sc = 0;
    int gr = 0;
    int gc = 0;
    if (fscanf(fp, "%d %d %d %d %d %d", &rows, &cols, &sr, &sc, &gr, &gc) != 6) {
        fclose(fp);
        return 0;
    }

    /* Consume trailing horizontal whitespace / CR up to the newline ending the header. */
    int sep = fgetc(fp);
    while (sep == ' ' || sep == '\t' || sep == '\r') {
        sep = fgetc(fp);
    }
    if (sep != '\n') {
        fclose(fp);
        return 0;
    }

    if (rows < 3 || cols < 3 ||
        sr < 0 || sr >= rows || sc < 0 || sc >= cols ||
        gr < 0 || gr >= rows || gc < 0 || gc >= cols) {
        fclose(fp);
        return 0;
    }

    Maze tmp;
    if (!maze_init(&tmp, rows, cols)) {
        fclose(fp);
        return 0;
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int ch = fgetc(fp);
            if (ch == EOF || !is_valid_cell(ch) ||
                !maze_set_cell(&tmp, r, c, (char)ch)) {
                maze_free(&tmp);
                fclose(fp);
                return 0;
            }
        }

        int eol = fgetc(fp);
        if (eol == '\r') {
            eol = fgetc(fp);
        }
        if (r < rows - 1) {
            if (eol != '\n') {
                maze_free(&tmp);
                fclose(fp);
                return 0;
            }
        } else {
            if (eol != '\n' && eol != EOF) {
                maze_free(&tmp);
                fclose(fp);
                return 0;
            }
        }
    }

    tmp.start_r = sr;
    tmp.start_c = sc;
    tmp.goal_r = gr;
    tmp.goal_c = gc;
    *m = tmp;

    fclose(fp);
    return 1;
}
