#include "ui.h"

void ui_clear(void) {
    /* 骨架：阶段二实现跨平台清屏 */
}

void ui_draw(const Maze *m) {
    (void)m;    /* 骨架：阶段二实现绘制 */
}

int ui_read_move(int *dr, int *dc) {
    (void)dr; (void)dc;
    return 1;   /* 骨架：直接返回"请求退出"，让程序能正常结束 */
}