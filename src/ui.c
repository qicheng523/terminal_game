#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <termios.h>
#include "ui.h"

static struct termios g_orig_termios;
static int g_raw_enabled = 0;

void ui_init(void)
{
    if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &g_orig_termios) == 0)
    {
        struct termios raw = g_orig_termios;
        raw.c_lflag &= ~(tcflag_t)(ICANON | ECHO);
        raw.c_cc[VMIN] = 1;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
        g_raw_enabled = 1;
        printf("\033[2J\033[H\033[?25l");
    }
    fflush(stdout);
}

void ui_shutdown(void)
{
    if (g_raw_enabled == 1)
    {
        tcsetattr(STDIN_FILENO, TCSANOW, &g_orig_termios);
        g_raw_enabled = 0;
    }
    printf("\033[0m\033[?25h\n");
    fflush(stdout);
}

UiKey ui_read_key(void)
{
    unsigned char seq[2] = {0, 0};
    unsigned char ch = 0;
    ssize_t n = read(STDIN_FILENO, &ch, 1);
    if (n <= 0)
        return UI_KEY_QUIT;
    switch(ch){
        case 'w':
        case 'W':
            return UI_KEY_UP;
        case 's':
        case 'S':
            return UI_KEY_DOWN;
        case 'a':
        case 'A':
            return UI_KEY_LEFT;
        case 'd':
        case 'D':
            return UI_KEY_RIGHT;
        case 'h':
        case 'H':
            return UI_KEY_HINT;
        case 'r':
        case 'R':
            return UI_KEY_RESET;
        case 'q':
        case 'Q':
            return UI_KEY_QUIT;
        case 'l':
        case 'L':
            return UI_KEY_LOAD;
        case 'k':
        case 'K':
            return UI_KEY_SAVE;
        case '\033':{
            if (read(STDIN_FILENO, &seq[0], 1) == 1 && read(STDIN_FILENO, &seq[1], 1) == 1 && seq[0] == '[')
            {
                switch (seq[1]){
                    case 'A': return UI_KEY_UP;
                    case 'B': return UI_KEY_DOWN;
                    case 'C': return UI_KEY_RIGHT;
                    case 'D': return UI_KEY_LEFT;
                    default: break;
                }
            }
            return UI_KEY_NONE;
        }
            
        default:
            return UI_KEY_NONE;
    }
}

static int is_on_hint(const Path *hint, int idx)
    {
        if (hint != NULL && hint->steps != NULL)
        {
            for (int i = 0; i < hint->length; i++)
            {
                if (hint->steps[i] == idx)
                    return 1;
            }
        }
        return 0;
    }

void ui_render(const Maze *m, int player_r, int player_c, const Path *hint, int steps_taken, const char *status_msg)
{
    if (m == NULL || m->grid == NULL)
    {
        return;
    }
    printf("\033[H=== 终端迷宫探索游戏 ===\033[K\n");
    printf("┌");
    for (int c = 0; c < m->cols; c++)
        printf("──");
    printf("┐\n");
    for (int r = 0; r < m->rows; r++)
    {
        printf("│");
        for (int c = 0; c < m->cols; c++)
        {
            char ch = maze_cell(m, r, c);
            int idx = r * m->cols + c;
            if (r == player_r && c == player_c)
                printf("\033[1;33m@ \033[0m");
            else if (ch == 'E')
                printf("\033[1;32mE \033[0m");
            else if (is_on_hint(hint, idx))
                printf("\033[1;36m..\033[0m");
            else if (ch == '#')
                printf("\033[44m  \033[0m");
            else
                printf("  ");
        }
        printf("│\n");
    }
    printf("└");
    for (int c = 0; c < m->cols; c++)
        printf("──");
    printf("┘\n");
    printf("操作: [WASD/方向键] 移动  [H] 提示  [R] 重开  [K] 存档  [L] 读档  [Q] 退出\033[K\n");
    printf("步数: %-5d\033[K\n", steps_taken);
    printf("状态: %s\033[K\n", status_msg ? status_msg : "");
    fflush(stdout);
}