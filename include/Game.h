#ifndef MINESWEEPER_GAME_H
#define MINESWEEPER_GAME_H

#include "Board.h"
#include "Input.h"
#include "Renderer.h"
#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#include <Windows.h>
#include <tuple>  // 包含 std::tuple 头文件

// 游戏难度
enum class Difficulty {
    EASY,   // 9x9 10雷
    MEDIUM, // 16x16 40雷
    HARD    // 30x16 99雷
};

// 游戏类（控制游戏生命周期）
class Game {
public:
    // 构造函数：必须用初始化列表初始化成员
    Game(HWND hwnd, Difficulty diff = Difficulty::EASY);

    // 游戏主循环（处理输入、更新状态、渲染）
    void run();

private:
    // 成员声明顺序：必须和初始化列表顺序一致（重要！）
    HWND hwnd_;               // 窗口句柄
    int cell_size_;           // 格子大小（像素）
    Board board_;             // 棋盘（先初始化，因为 Renderer 依赖它）
    InputHandler input_;      // 输入处理（依赖 hwnd_ 和 cell_size_）
    Renderer renderer_;       // 渲染器（依赖 hwnd_、cell_size_、board_）
    bool is_game_over_;       // 游戏是否结束
    bool is_win_;             // 是否胜利

    // 根据难度初始化棋盘参数（静态成员函数，不依赖实例）
    static std::tuple<int, int, int> getDifficultyParams(Difficulty diff);
};

#endif //MINESWEEPER_GAME_H