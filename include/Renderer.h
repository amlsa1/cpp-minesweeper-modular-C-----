#ifndef MINESWEEPER_RENDERER_H
#define MINESWEEPER_RENDERER_H

#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#include <Windows.h>

class Board;
enum class CellState;

class Renderer {
public:
    Renderer(HWND hwnd, int cell_size, const Board& board);
    ~Renderer();

    void draw() const;
    void drawGameOver(bool is_win) const;

private:
    HWND hwnd_;
    int cell_size_;
    const Board& board_;
    HBRUSH bg_brush_;
    HBRUSH cell_brushes_[10];
    HPEN grid_pen_;
    HFONT font_;
    HFONT small_font_; // 小字体（用于说明文字）

    void initResources();
    void releaseResources();
    void drawCell(HDC hdc, int row, int col) const;
    COLORREF GetTextColor(int count) const;

    // 新增：绘制游戏信息（分数、说明、颜色提示）
    void drawGameInfo(HDC hdc, const RECT& client_rect) const;
};

#endif //MINESWEEPER_RENDERER_H