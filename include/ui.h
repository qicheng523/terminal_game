#ifndef UI_H
#define UI_H

#include "maze.h"

/* 空壳接口：骨架阶段只声明，阶段二再实现渲染与按键 */
void ui_clear(void);
void ui_draw(const Maze *m);
int  ui_read_move(int *dr, int *dc);   /* 0 正常，1 请求退出 */

#endif /* UI_H */