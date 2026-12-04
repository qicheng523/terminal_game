#include <stdio.h>
#include <assert.h>
#include "../include/maze.h"

int main()
{
    printf("=== 开始自测: maze_init & maze_free ===\n");

    Maze m;

    // 【测试 1】正常初始化一个 5 行 6 列的迷宫
    int ok = maze_init(&m, 5, 6);
    assert(ok == 1);                // 必须成功返回 1
    assert(m.grid != NULL);         // 堆内存必须成功借到了
    assert(m.rows == 5);            // 行数正确
    assert(m.cols == 6);            // 列数正确
    assert(m.start_r == 1 && m.start_c == 1); // 起点正确
    assert(m.goal_r == 3 && m.goal_c == 4);   // 终点正确 (5-2=3, 6-2=4)
    printf("  [PASS] 正常初始化测试通过！\n");

    // 【测试 2】非法参数防守测试 (系统绝对不能崩溃)
    assert(maze_init(NULL, 5, 5) == 0);    // 传空指针必须安全拒绝
    assert(maze_init(&m, -1, 5) == 0);     // 传负数必须安全拒绝
    assert(maze_init(&m, 2, 2) == 0);      // 尺寸太小必须安全拒绝
    printf("  [PASS] 边界防御测试通过！\n");

    // 【测试 3】释放内存测试
    maze_free(&m);
    assert(m.grid == NULL);         // 指针必须被安全置成了 NULL
    printf("  [PASS] 内存释放测试通过！\n");

    // 【测试 4】二次释放 (Double Free) 防御测试
    // 再次调用 free，由于有 m.grid == NULL 保护，程序坚决不能崩溃！
    maze_free(&m);
    printf("  [PASS] 二次释放防守测试通过！\n");

    printf("\n🎉 恭喜！你的内存生命周期管理 100%% 完美通关！\n");
    return 0;
}