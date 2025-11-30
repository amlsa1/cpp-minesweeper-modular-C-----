#ifndef MINESWEEPER_INPUT_H
#define MINESWEEPER_INPUT_H

// 关键：添加 Windows 头文件，屏蔽多余宏
#define WIN32_LEAN_AND_MEAN  // 减少头文件体积，避免冲突
#include <Windows.h>

// 鼠标操作类型
enum class MouseAction {
    NONE,       // 无操作
    LEFT_CLICK, // 左键点击（翻开）
    RIGHT_CLICK // 右键点击（标记）
};

// 输入事件结构体
struct InputEvent {
    MouseAction action;
    int row; // 点击的棋盘行
    int col; // 点击的棋盘列
};

// 输入处理类（封装Windows鼠标输入）
class InputHandler {
public:
    // 构造函数：传入窗口句柄和格子大小
    InputHandler(HWND hwnd, int cell_size);

    // 处理Windows消息，返回输入事件
    InputEvent processMessage(MSG& msg);

private:
    HWND hwnd_;       // 窗口句柄
    int cell_size_;   // 每个格子的像素大小
    POINT last_pos_;  // 鼠标最后位置

    // 将屏幕坐标转换为棋盘行列
    void screenToBoard(int x, int y, int& row, int& col) const;
};

#endif //MINESWEEPER_INPUT_H