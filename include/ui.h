#ifndef UI_H
#define UI_H

#include "maze.h"

#include "solver.h"

typedef enum{
    UI_KEY_NONE = 0,
    UI_KEY_UP,
    UI_KEY_DOWN,
    UI_KEY_LEFT,
    UI_KEY_RIGHT,
    UI_KEY_HINT,
    UI_KEY_RESET,
    UI_KEY_SAVE,
    UI_KEY_LOAD,
    UI_KEY_QUIT
} UiKey;

void ui_init(void);

void ui_shutdown(void);

void ui_render(const Maze *m, int player_r, int player_c, const Path *hint, int steps_taken, const char *status_msg);

UiKey ui_read_key(void);

#endif
