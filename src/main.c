#include <stdio.h>
#include "maze.h"
#include "ui.h"
int main(void)
{
    Maze m;
    if(maze_init(&m,10,10)!=0)
    {
        return 1;
    }//骨架：生成迷宫（当前为占位，返回0）

    maze_generate(&m,0u);
    //骨架主循环：ui_read_move 当前占位返回1（请求退出），循环立即结束
    //阶段二才真正读取按键，这里先证明“能调用，能链接”
    int dr=0,dc=0;
    do
    {
        ui_clear();
        ui_draw(&m);
    }while(ui_read_move(&dr,&dc)==0);
    maze_free(&m);
    //成功标志：看到这一行，说明空格工程整条链路打通
    printf("SKELETON OK\n")；
    return 0；
}