#include <Windows.h>
#include "Game.h"

// 窗口过程函数（添加禁止背景擦除，优化放大时闪烁）
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        case WM_ERASEBKGND:
            return 1; // 禁止系统擦除背景，避免闪烁
        case WM_SIZE:
            // 窗口大小改变时，重新绘制（不强制擦除背景）
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        default:
            return DefWindowProcW(hwnd, uMsg, wParam, lParam); // 改为宽字符版本 DefWindowProcW
    }
}

// 注册窗口类（使用宽字符）
bool registerWindowClass(HINSTANCE hInstance) {
    WNDCLASSW wc = {}; // 改为 WNDCLASSW（宽字符）
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"MinesweeperWindow"; // 宽字符 L 前缀
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); // 背景色（避免闪烁）
    return RegisterClassW(&wc) != 0; // 改为 RegisterClassW
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 注册窗口类
    if (!registerWindowClass(hInstance)) {
        MessageBoxW(NULL, L"窗口注册失败！", L"错误", MB_ICONERROR); // 改为 MessageBoxW
        return 1;
    }

    // 创建窗口（使用宽字符版本 CreateWindowExW）
    HWND hwnd = CreateWindowExW(
        0,
        L"MinesweeperWindow", // 类名（宽字符）
        L"扫雷游戏",          // 窗口标题（宽字符，解决乱码）
        WS_OVERLAPPEDWINDOW,  // 恢复最大化和调整大小功能（去掉 & ~WS_MAXIMIZEBOX & ~WS_SIZEBOX）
        CW_USEDEFAULT, CW_USEDEFAULT, 300, 300,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) {
        MessageBoxW(NULL, L"窗口创建失败！", L"错误", MB_ICONERROR);
        return 1;
    }

    // 显示窗口
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // 启动游戏（默认简单难度）
    Game game(hwnd, Difficulty::EASY);
    game.run();

    return 0;
}