#include "Game.h"

// 根据难度获取棋盘参数（行、列、地雷数）
std::tuple<int, int, int> Game::getDifficultyParams(Difficulty diff) {
    switch (diff) {
        case Difficulty::EASY: return {9, 9, 10};
        case Difficulty::MEDIUM: return {16, 16, 40};
        case Difficulty::HARD: return {16, 30, 99};
        default: return {9, 9, 10};
    }
}

// 关键修复：用初始化列表初始化所有成员（而非赋值）
Game::Game(HWND hwnd, Difficulty diff)
        : hwnd_(hwnd),
          cell_size_(30),  // 每个格子30像素
          // 先获取难度参数，初始化 Board
          board_(std::get<0>(getDifficultyParams(diff)),  // 行数
                 std::get<1>(getDifficultyParams(diff)),  // 列数
                 std::get<2>(getDifficultyParams(diff))), // 地雷数
          input_(hwnd, cell_size_),  // 初始化输入处理
          renderer_(hwnd, cell_size_, board_),  // 初始化渲染器（依赖 board_）
          is_game_over_(false),
          is_win_(false) {
    // 调整窗口大小以适应棋盘（构造函数体中只做赋值/逻辑操作，不做成员初始化）
    int cols = std::get<1>(getDifficultyParams(diff));
    int rows = std::get<0>(getDifficultyParams(diff));
    int width = cols * cell_size_;
    int height = rows * cell_size_;
    SetWindowPos(hwnd_, NULL, 100, 100, width, height, SWP_NOZORDER);
}

// 游戏主循环（无修改，直接保留）
void Game::run() {
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);

        // 处理输入事件
        InputEvent event = input_.processMessage(msg);
        if (!is_game_over_ && event.action != MouseAction::NONE) {
            switch (event.action) {
                case MouseAction::LEFT_CLICK:
                    // 左键翻开，返回是否踩雷
                    if (board_.revealCell(event.row, event.col)) {
                        is_game_over_ = true;
                        is_win_ = false;
                    } else if (board_.checkWin()) {
                        is_game_over_ = true;
                        is_win_ = true;
                    }
                    break;
                case MouseAction::RIGHT_CLICK:
                    // 右键标记旗帜
                    board_.toggleFlag(event.row, event.col);
                    break;
                default: break;
            }
        }

        // 渲染界面
        renderer_.draw();
        if (is_game_over_) {
            renderer_.drawGameOver(is_win_);
        }
    }
}