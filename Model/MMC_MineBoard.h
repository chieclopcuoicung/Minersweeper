#ifndef MMC_MINE_BOARD_H
#define MMC_MINE_BOARD_H

#include "BLKC_Common.h"
#include <vector>
#include <utility>
#include <random>

class MMC_MineBoard
{
public:
    MMC_MineBoard();

    void init(int rows, int cols);
    void calculateSafeZone(int firstRow, int firstCol, int size);
    void placeMines(int mineCount);
    void calculateNumbers();

    bool openCell(int row, int col, std::vector<PointCellOpened> &openedCells);
    void handleMinePenalty(int row, int col, std::vector<std::pair<int,int>> &closedCells, int &flagsRemoved);
    bool checkWin() const;
    bool isOpened(int row, int col) const;
    bool isFlagged(int row, int col) const;
    int  flagCount() const;
    int  correctFlagCount() const;
    bool toggleFlag(int row, int col);
    const std::vector<std::pair<int,int>> allMines() const;

    int rows() const { return m_rows; }
    int cols() const { return m_cols; }
    int mineCount() const { return m_mineCount; }
    int totalSafeCells() const { return m_rows * m_cols - m_mineCount; }
    int openedCount() const;

private:
    bool inBounds(int r, int c) const;
    bool isSafeCell(int row, int col);

    struct Cell {
        bool isMine   = false;
        bool opened   = false;
        bool flagged  = false;
        int  adjacent = 0;
    };

    int m_rows = 0;
    int m_cols = 0;
    int m_mineCount = 0;
    std::vector<std::vector<Cell>> m_cells;
    std::vector<std::pair<int,int>> m_safeZone;
};

#endif // MMC_MINE_BOARD_H
