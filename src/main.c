#include <stdio.h>

#include <stdlib.h>
#include <time.h>
#include "maze.h"
#include "solver.h"
#include "ui.h"

int main(void)
{
    int rows = 15, cols = 21;
    unsigned seed = (unsigned)time(NULL);
    Maze m;
    Path hint = {NULL, 0};
    if (maze_init(&m, rows, cols) == 0 || maze_generate(&m, seed) == 0)
    {
        maze_free(&m);
        printf("Wrong\n");
        return 1;
    }
    int player_r = m.start_r, player_c = m.start_c;
    int steps_taken = 0;
    int show_hint = 0;
    int won = 0;
    const char *status_msg = "...";
    ui_init();
    int running = 1;
    while (running)
    {
        ui_render(&m, player_r, player_c, show_hint ? &hint : NULL, steps_taken, status_msg);
        UiKey key = ui_read_key();
        int dr = 0, dc = 0, moving = 0;
        switch (key){
            case UI_KEY_UP:
                dr = -1;
                moving = 1;
                break;
            case UI_KEY_DOWN:
                dr =  1;
                moving = 1;
                break;
            case UI_KEY_LEFT:
                dc = -1;
                moving = 1;
                break;
            case UI_KEY_RIGHT:
                dc =  1;
                moving = 1;
                break;
            case UI_KEY_HINT:
                if (show_hint == 1)
                {
                    show_hint = 0;
                    path_free(&hint);
                    status_msg = "已隐藏路径提示。";
                } 
                else if (show_hint == 0)
                {
                    path_free(&hint);
                    Maze cur = m;
                    cur.start_r = player_r;
                    cur.start_c = player_c;
                    if (solver_bfs(&cur, &hint) == 1)
                    {
                        show_hint = 1;
                        status_msg = "已显示当前位置到终点的最短路！";
                    }
                    else
                    {
                        show_hint = 0;
                        status_msg = "当前无解！";
                    }
                }  
                break;
            case UI_KEY_RESET:
                seed++;
                maze_generate(&m, seed);
                path_free(&hint);
                show_hint = 0;
                player_r = m.start_r;
                player_c = m.start_c;
                steps_taken = 0;
                won = 0;
                status_msg = "已生成新迷宫！";
                break;
            case UI_KEY_SAVE:
                if (maze_save(&m, "build/save.map"))
                    status_msg = "已存档到 build/save.map";
                else
                    status_msg = "存档失败！";
                break;
            case UI_KEY_LOAD:
                {
                    Maze loaded;
                    int ok = maze_load(&loaded, "build/save.map");
                    if (!ok)
                        ok = maze_load(&loaded, "assets/levels/level1.map");
                    if (ok == 1)
                        {
                            maze_free(&m);
                            m = loaded;
                            path_free(&hint);
                            show_hint = 0;
                            won = 0;
                            player_r = m.start_r;
                            player_c = m.start_c;
                            steps_taken = 0;
                            printf("\033[2J");
                            status_msg = "关卡加载成功！";
                        }
                    if (ok == 0)
                    {
                        status_msg = "加载失败！";
                    }
                    break;
                }
            case UI_KEY_QUIT:
                    running = 0;
                    break;
                default:
                    break;

        }
        if (moving)
            {
                if (won == 1)
                status_msg = "已通关！按 R 开新局，按 Q 退出。"; 
                else
                {
                    int nr = player_r + dr;
                    int nc = player_c + dc;
                    char cell = maze_cell(&m, nr, nc);
                    if (cell == '#' || cell == '\0')
                        status_msg = "撞墙了！";
                    else
                    {
                        player_r = nr;
                        player_c = nc;
                        steps_taken++;
                        if (player_r == m.goal_r && player_c == m.goal_c)
                        {
                            won = 1;
                            status_msg = "恭喜通关！按 R 开新局，按 Q 退出。";
                        }
                    }
                }
            }
    }
    ui_shutdown();
    path_free(&hint);
    maze_free(&m);
    return 0;
}


