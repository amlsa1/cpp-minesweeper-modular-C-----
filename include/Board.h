/*
 负责棋盘的初始化、地雷布置、格子状态管理（核心数据层）：
 */

#ifndef MINESWEEPER_BOARD_H
#define MINESWEEPER_BOARD_H

#include <vector>
#include <random>

// 格子状态枚举
enum class CellState {
    HIDDEN,    // 隐藏
    REVEALED,  // 已翻开
    FLAGGED    // 已标记旗帜
};

// 棋盘类（纯数据+操作，不涉及界面）
class Board {
public:
    // 构造函数：初始化棋盘大小和地雷数
    Board(int rows, int cols, int mine_count);

    // 翻开格子（返回是否踩雷）
    bool revealCell(int row, int col);

    // 标记/取消标记旗帜
    void toggleFlag(int row, int col);

    // 检查是否游戏胜利
    bool checkWin() const;

    // 获取格子状态
    CellState getCellState(int row, int col) const;

    // 获取格子周围地雷数
    int getAdjacentMines(int row, int col) const;

    // 获取棋盘尺寸
    int getRows() const { return rows_; }
    int getCols() const { return cols_; }

private:
    int rows_;                // 行数
    int cols_;                // 列数
    int mine_count_;          // 总地雷数
    std::vector<std::vector<bool>> has_mine_;       // 记录是否是地雷
    std::vector<std::vector<int>> adjacent_mines_;  // 周围地雷数
    std::vector<std::vector<CellState>> cell_states_;// 格子状态

    // 初始化：布置地雷
    void placeMines(int start_row, int start_col);

    // 计算每个格子的周围地雷数
    void calculateAdjacentMines();

    // 递归翻开空白格子
    void revealEmptyCells(int row, int col);

    // 检查坐标是否合法
    bool isValid(int row, int col) const;
};

#endif //MINESWEEPER_BOARD_H