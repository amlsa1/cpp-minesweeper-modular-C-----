#include "Board.h"
#include <stdexcept>

// 构造函数初始化
Board::Board(int rows, int cols, int mine_count)
        : rows_(rows), cols_(cols), mine_count_(mine_count) {
    // 合法性检查
    if (rows <= 0 || cols <= 0 || mine_count < 0 || mine_count >= rows * cols) {
        throw std::invalid_argument("Invalid board parameters");
    }

    // 初始化二维向量
    has_mine_.resize(rows, std::vector<bool>(cols, false));
    adjacent_mines_.resize(rows, std::vector<int>(cols, 0));
    cell_states_.resize(rows, std::vector<CellState>(cols, CellState::HIDDEN));
}

// 翻开格子
bool Board::revealCell(int row, int col) {
    if (!isValid(row, col) || cell_states_[row][col] != CellState::HIDDEN) {
        return false; // 非法操作或已处理过的格子
    }

    // 第一次点击时布置地雷（避免开局踩雷）
    static bool mines_placed = false;
    if (!mines_placed) {
        placeMines(row, col);
        calculateAdjacentMines();
        mines_placed = true;
    }

    // 踩雷返回true（游戏结束）
    if (has_mine_[row][col]) {
        cell_states_[row][col] = CellState::REVEALED;
        return true;
    }

    // 翻开空白格子（递归展开）
    revealEmptyCells(row, col);
    return false;
}

// 标记旗帜
void Board::toggleFlag(int row, int col) {
    if (!isValid(row, col) || cell_states_[row][col] == CellState::REVEALED) {
        return; // 已翻开的格子不能标记
    }

    cell_states_[row][col] = (cell_states_[row][col] == CellState::FLAGGED)
                             ? CellState::HIDDEN
                             : CellState::FLAGGED;
}

// 检查胜利条件：所有非地雷格子都已翻开
bool Board::checkWin() const {
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            if (!has_mine_[i][j] && cell_states_[i][j] != CellState::REVEALED) {
                return false;
            }
        }
    }
    return true;
}

// 获取格子状态
CellState Board::getCellState(int row, int col) const {
    return isValid(row, col) ? cell_states_[row][col] : CellState::HIDDEN;
}

// 获取周围地雷数
int Board::getAdjacentMines(int row, int col) const {
    return isValid(row, col) ? adjacent_mines_[row][col] : 0;
}

// 布置地雷（避开第一次点击的格子及其周围）
void Board::placeMines(int start_row, int start_col) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> row_dist(0, rows_ - 1);
    std::uniform_int_distribution<> col_dist(0, cols_ - 1);

    int placed = 0;
    while (placed < mine_count_) {
        int r = row_dist(gen);
        int c = col_dist(gen);

        // 避开开局格子和其8个邻居
        bool is_near_start = (abs(r - start_row) <= 1) && (abs(c - start_col) <= 1);
        if (!has_mine_[r][c] && !is_near_start) {
            has_mine_[r][c] = true;
            placed++;
        }
    }
}

// 计算周围地雷数
void Board::calculateAdjacentMines() {
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            if (has_mine_[i][j]) {
                adjacent_mines_[i][j] = -1; // 地雷格子标记为-1
                continue;
            }

            int count = 0;
            // 检查8个邻居
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) continue;
                    if (isValid(i + dr, j + dc) && has_mine_[i + dr][j + dc]) {
                        count++;
                    }
                }
            }
            adjacent_mines_[i][j] = count;
        }
    }
}

// 递归翻开空白格子
void Board::revealEmptyCells(int row, int col) {
    if (!isValid(row, col) || cell_states_[row][col] != CellState::HIDDEN) {
        return;
    }

    cell_states_[row][col] = CellState::REVEALED;

    // 如果是空白格子（周围0个地雷），递归翻开邻居
    if (adjacent_mines_[row][col] == 0) {
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                revealEmptyCells(row + dr, col + dc);
            }
        }
    }
}

// 检查坐标合法性
bool Board::isValid(int row, int col) const {
    return row >= 0 && row < rows_ && col >= 0 && col < cols_;
}