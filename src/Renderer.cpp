#include "Renderer.h"
#include "Board.h"
#include <string>
#include <sstream>

Renderer::Renderer(HWND hwnd, int cell_size, const Board& board)
        : hwnd_(hwnd), cell_size_(cell_size), board_(board) {
    initResources();
}

Renderer::~Renderer() {
    releaseResources();
}

void Renderer::initResources() {
    // 原有资源初始化不变
    bg_brush_ = CreateSolidBrush(RGB(200, 200, 200));

    COLORREF colors[] = {
        RGB(255,255,255), RGB(0,0,255), RGB(0,128,0), RGB(255,0,0),
        RGB(0,0,128), RGB(128,0,0), RGB(0,128,128), RGB(0,0,0),
        RGB(128,128,128), RGB(0,0,0)
    };
    for (int i = 0; i < 10; ++i) {
        cell_brushes_[i] = CreateSolidBrush(colors[i]);
    }

    grid_pen_ = CreatePen(PS_SOLID, 1, RGB(0,0,0));

    // 原有字体（用于格子文字）
    font_ = CreateFontW(
        16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_MODERN, L"黑体"
    );

    // 新增：小字体（用于游戏说明，12号）
    small_font_ = CreateFontW(
        12, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, DEFAULT_PITCH | FF_MODERN, L"宋体"
    );
}

void Renderer::releaseResources() {
    if (bg_brush_) DeleteObject(bg_brush_);
    for (auto& brush : cell_brushes_) {
        if (brush) DeleteObject(brush);
    }
    if (grid_pen_) DeleteObject(grid_pen_);
    if (font_) DeleteObject(font_);
    if (small_font_) DeleteObject(small_font_); // 释放小字体
}

// 核心修改：添加双缓冲绘图
// 修改 draw 函数，添加游戏信息绘制
void Renderer::draw() const {
    HDC hdc = GetDC(hwnd_);
    if (!hdc) return;

    RECT client_rect;
    GetClientRect(hwnd_, &client_rect);
    int width = client_rect.right - client_rect.left;
    int height = client_rect.bottom - client_rect.top;

    // 双缓冲初始化（原有逻辑不变）
    HDC mem_hdc = CreateCompatibleDC(hdc);
    HBITMAP mem_bmp = CreateCompatibleBitmap(hdc, width, height);
    HBITMAP old_bmp = (HBITMAP)SelectObject(mem_hdc, mem_bmp);

    // 填充背景
    FillRect(mem_hdc, &client_rect, bg_brush_);

    // 绘制游戏信息（新增：分数、说明、颜色提示）
    drawGameInfo(mem_hdc, client_rect);

    // 绘制棋盘（原有逻辑不变）
    int info_height = 60; // 游戏信息区域高度（下方留 60 像素放说明）
    RECT board_rect = {0, info_height, width, height};
    SetViewportOrgEx(mem_hdc, 0, info_height, NULL); // 棋盘绘制起点下移

    for (int i = 0; i < board_.getRows(); ++i) {
        for (int j = 0; j < board_.getCols(); ++j) {
            drawCell(mem_hdc, i, j);
        }
    }
    SetViewportOrgEx(mem_hdc, 0, 0, NULL); // 恢复视图原点

    // 复制到屏幕（原有逻辑不变）
    BitBlt(hdc, 0, 0, width, height, mem_hdc, 0, 0, SRCCOPY);

    // 释放资源
    SelectObject(mem_hdc, old_bmp);
    DeleteObject(mem_bmp);
    DeleteDC(mem_hdc);
    ReleaseDC(hwnd_, hdc);
}



// 新增：绘制游戏信息（顶部区域）
// 新增：绘制游戏信息（顶部区域）
void Renderer::drawGameInfo(HDC hdc, const RECT& client_rect) const {
    SelectObject(hdc, small_font_);
    SetBkMode(hdc, TRANSPARENT);

    // 1. 计算分数（已翻开格子数 * 10 - 标记错误旗帜数 * 5）
    int revealed_count = 0;
    int flag_count = 0;
    int mine_count = 0;
    for (int i = 0; i < board_.getRows(); ++i) {
        for (int j = 0; j < board_.getCols(); ++j) {
            if (board_.getCellState(i, j) == CellState::REVEALED) {
                revealed_count++;
            }
            if (board_.getCellState(i, j) == CellState::FLAGGED) {
                flag_count++;
            }
            if (board_.getAdjacentMines(i, j) == -1) {
                mine_count++;
            }
        }
    }
    int wrong_flags = std::max(0, flag_count - mine_count);
    int score = revealed_count * 10 - wrong_flags * 5;
    score = std::max(0, score); // 分数不低于 0

    // 绘制分数
    std::wstringstream score_str;
    score_str << L"分数：" << score << L" | 已翻开：" << revealed_count << L" 格 | 地雷总数：" << mine_count;
    RECT score_rect = {10, 5, client_rect.right - 10, 25};
    SetTextColor(hdc, RGB(0, 0, 128));
    DrawTextW(hdc, score_str.str().c_str(), -1, &score_rect, DT_LEFT | DT_VCENTER);

    // 2. 游戏操作说明
    std::wstring help_str = L"操作：左键翻开格子 | 右键标记旗帜 | 窗口可放大缩小";
    RECT help_rect = {10, 25, client_rect.right - 10, 45};
    SetTextColor(hdc, RGB(128, 0, 0));
    DrawTextW(hdc, help_str.c_str(), -1, &help_rect, DT_LEFT | DT_VCENTER);

    // 3. 颜色提示（告诉用户不同颜色代表什么）
    std::wstring color_str = L"颜色说明：深灰=未翻开 | 浅红=标记旗帜 | 白色=无雷 | 彩色数字=周围地雷数 | 黑色=地雷";
    RECT color_rect = {10, 45, client_rect.right - 10, 60};
    SetTextColor(hdc, RGB(0, 128, 0));
    DrawTextW(hdc, color_str.c_str(), -1, &color_rect, DT_LEFT | DT_VCENTER);

    // 绘制分隔线（区分信息区和棋盘区）—— 修复 LineToEx 为 LineTo
    HPEN line_pen = CreatePen(PS_SOLID, 2, RGB(0,0,0));
    SelectObject(hdc, line_pen);
    MoveToEx(hdc, 0, 60, NULL); // MoveToEx 正确（设置起点）
    LineTo(hdc, client_rect.right, 60); // 修复：LineToEx → LineTo，去掉多余 NULL
    DeleteObject(line_pen);
}


// 绘制单个格子：参数 hdc 现在是内存DC，逻辑不变
void Renderer::drawCell(HDC hdc, int row, int col) const {
    int x = col * cell_size_;
    int y = row * cell_size_;
    RECT cell_rect = {x, y, x + cell_size_, y + cell_size_};

    SelectObject(hdc, grid_pen_);

    CellState state = board_.getCellState(row, col);
    int adjacent = board_.getAdjacentMines(row, col);

    switch (state) {
        case CellState::HIDDEN: {
            HBRUSH hidden_brush = CreateSolidBrush(RGB(160, 160, 160));
            SelectObject(hdc, hidden_brush);
            Rectangle(hdc, x, y, x + cell_size_, y + cell_size_);
            DeleteObject(hidden_brush);
            break;
        }

        case CellState::FLAGGED: {
            HBRUSH flag_brush = CreateSolidBrush(RGB(255, 180, 180));
            SelectObject(hdc, flag_brush);
            Rectangle(hdc, x, y, x + cell_size_, y + cell_size_);
            DeleteObject(flag_brush);

            SetTextColor(hdc, RGB(255, 0, 0));
            SetBkMode(hdc, TRANSPARENT);
            SelectObject(hdc, font_);
            DrawTextW(hdc, L"F", -1, &cell_rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            break;
        }

        case CellState::REVEALED: {
            if (adjacent == -1) {
                SelectObject(hdc, cell_brushes_[9]);
                SetTextColor(hdc, RGB(255, 255, 0));
            } else {
                SelectObject(hdc, cell_brushes_[adjacent]);
                SetTextColor(hdc, adjacent == 0 ? RGB(0,0,0) : GetTextColor(adjacent));
            }

            Rectangle(hdc, x, y, x + cell_size_, y + cell_size_);
            SetBkMode(hdc, TRANSPARENT);
            SelectObject(hdc, font_);

            if (adjacent == -1) {
                DrawTextW(hdc, L"★", -1, &cell_rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            } else if (adjacent > 0) {
                std::wstring num_str = std::to_wstring(adjacent);
                DrawTextW(hdc, num_str.c_str(), -1, &cell_rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
            break;
        }
    }
}

COLORREF Renderer::GetTextColor(int count) const {
    COLORREF colors[] = {
        RGB(0,0,0), RGB(0,0,255), RGB(0,128,0), RGB(255,0,0),
        RGB(0,0,128), RGB(128,0,0), RGB(0,128,128), RGB(0,0,0),
        RGB(128,128,128)
    };
    return (count >= 1 && count <= 8) ? colors[count] : RGB(0,0,0);
}

// 游戏结束提示也添加双缓冲（避免闪烁）
void Renderer::drawGameOver(bool is_win) const {
    HDC hdc = GetDC(hwnd_);
    if (!hdc) return;

    RECT client_rect;
    GetClientRect(hwnd_, &client_rect);
    int width = client_rect.right;
    int height = client_rect.bottom;

    // 双缓冲：先在内存中绘制遮罩和文字
    HDC mem_hdc = CreateCompatibleDC(hdc);
    HBITMAP mem_bmp = CreateCompatibleBitmap(hdc, width, height);
    HBITMAP old_bmp = (HBITMAP)SelectObject(mem_hdc, mem_bmp);

    // 1. 先绘制原界面（避免遮罩覆盖后丢失背景）
    FillRect(mem_hdc, &client_rect, bg_brush_);
    for (int i = 0; i < board_.getRows(); ++i) {
        for (int j = 0; j < board_.getCols(); ++j) {
            drawCell(mem_hdc, i, j);
        }
    }

    // 2. 绘制半透明遮罩
    HBRUSH mask_brush = CreateSolidBrush(RGB(0,0,0));
    FillRect(mem_hdc, &client_rect, mask_brush);
    DeleteObject(mask_brush);

    BLENDFUNCTION blend = {AC_SRC_OVER, 0, 200, AC_SRC_ALPHA};
    AlphaBlend(mem_hdc, 0, 0, width, height,
               mem_hdc, 0, 0, width, height, blend);

    // 3. 绘制文字
    SetTextColor(mem_hdc, RGB(255,255,255));
    SetBkMode(mem_hdc, TRANSPARENT);
    SelectObject(mem_hdc, font_);

    const wchar_t* text = is_win ? L"游戏胜利！" : L"踩雷了！游戏结束";
    DrawTextW(mem_hdc, text, -1, &client_rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    // 4. 一次性复制到屏幕
    BitBlt(hdc, 0, 0, width, height, mem_hdc, 0, 0, SRCCOPY);

    // 释放资源
    SelectObject(mem_hdc, old_bmp);
    DeleteObject(mem_bmp);
    DeleteDC(mem_hdc);
    ReleaseDC(hwnd_, hdc);
}