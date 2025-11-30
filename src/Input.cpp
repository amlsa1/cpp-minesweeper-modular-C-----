#include "Input.h"

InputHandler::InputHandler(HWND hwnd, int cell_size)
        : hwnd_(hwnd), cell_size_(cell_size) {}

// 处理Windows消息
InputEvent InputHandler::processMessage(MSG& msg) {
    InputEvent event{MouseAction::NONE, -1, -1};

    switch (msg.message) {
        case WM_LBUTTONDOWN: {
            // 左键点击：翻开格子
            int x = LOWORD(msg.lParam);
            int y = HIWORD(msg.lParam);
            screenToBoard(x, y, event.row, event.col);
            event.action = MouseAction::LEFT_CLICK;
            break;
        }
        case WM_RBUTTONDOWN: {
            // 右键点击：标记旗帜
            int x = LOWORD(msg.lParam);
            int y = HIWORD(msg.lParam);
            screenToBoard(x, y, event.row, event.col);
            event.action = MouseAction::RIGHT_CLICK;
            break;
        }
    }

    return event;
}

// 屏幕坐标转棋盘行列（窗口左上角为原点）
void InputHandler::screenToBoard(int x, int y, int& row, int& col) const {
    row = y / cell_size_;
    col = x / cell_size_;

    // 获取窗口客户区大小（确保行列不超出棋盘）
    RECT rect;
    GetClientRect(hwnd_, &rect);
    int max_rows = rect.bottom / cell_size_;
    int max_cols = rect.right / cell_size_;

    if (row >= max_rows) row = -1;
    if (col >= max_cols) col = -1;
}