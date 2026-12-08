#include "MMC_MineBoard.h"

static std::random_device rd;
static std::mt19937 gen(rd());

MMC_MineBoard::MMC_MineBoard()
{
}

void MMC_MineBoard::init(int rows, int cols)
{
    m_rows = rows;
    m_cols = cols;
    m_mineCount = 0;

    m_cells.resize(rows);
    for (auto &row : m_cells) {
        row.resize(cols);
        for (auto &cell : row)
            cell = Cell{};
    }
}

void MMC_MineBoard::calculateSafeZone(int firstRow, int firstCol, int size)
{
    m_safeZone.clear();

    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            int nr = firstRow + dr;
            int nc = firstCol + dc;

            if (size <= 8 && (dr != 0 && dc != 0))
                continue;

            m_safeZone.emplace_back(nr, nc);
        }
    }
}

bool MMC_MineBoard::isSafeCell(int row, int col)
{
    for (const auto &p : m_safeZone) {
        if (p.first == row && p.second == col)
            return true;
    }
    return false;
}

void MMC_MineBoard::placeMines(int mineCount)
{
    m_mineCount = mineCount;

    std::uniform_int_distribution<int> distRow(0, m_rows - 1);
    std::uniform_int_distribution<int> distCol(0, m_cols - 1);

    int placed = 0;
    while (placed < mineCount) {
        int r = distRow(gen);
        int c = distCol(gen);

        if (isSafeCell(r, c))
            continue;

        Cell &cell = m_cells[r][c];
        if (cell.isMine)
            continue;

        cell.isMine = true;
        ++placed;
    }
}

void MMC_MineBoard::calculateNumbers()
{
    static const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static const int dc[8] = {-1,  0,  1,-1, 1,-1, 0, 1};

    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            Cell &cell = m_cells[r][c];
            if (cell.isMine)
                continue;

            int count = 0;
            for (int i = 0; i < 8; ++i) {
                int nr = r + dr[i];
                int nc = c + dc[i];
                if (inBounds(nr, nc) && m_cells[nr][nc].isMine)
                    ++count;
            }
            cell.adjacent = count;
        }
    }
}

bool MMC_MineBoard::inBounds(int r, int c) const
{
    return r >= 0 && r < m_rows && c >= 0 && c < m_cols;
}

bool MMC_MineBoard::openCell(int row, int col, std::vector<PointCellOpened> &openedCells)
{
    if (!inBounds(row, col))
        return false;

    Cell &cell = m_cells[row][col];
    if (cell.opened || cell.flagged)
        return false;

    cell.opened = true;
    openedCells.push_back({row, col, cell.adjacent});

    if (cell.isMine)
        return true;

    if (cell.adjacent == 0) {
        static const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
        static const int dc[8] = {-1,  0,  1,-1, 1,-1, 0, 1};

        for (int i = 0; i < 8; ++i) {
            int nr = row + dr[i];
            int nc = col + dc[i];
            openCell(nr, nc, openedCells);
        }
    }

    return false;
}

bool MMC_MineBoard::checkWin() const
{
    int openedCount = 0;
    for (const auto &row : m_cells) {
        for (const auto &cell : row) {
            if (cell.opened)
                ++openedCount;
        }
    }
    return openedCount == (m_rows * m_cols - m_mineCount);
}

bool MMC_MineBoard::isOpened(int row, int col) const
{
    if (!inBounds(row, col))
        return false;
    return m_cells[row][col].opened;
}

bool MMC_MineBoard::isFlagged(int row, int col) const
{
    if (!inBounds(row, col))
        return false;
    return m_cells[row][col].flagged;
}

int MMC_MineBoard::flagCount() const
{
    int count = 0;
    for (const auto &row : m_cells) {
        for (const Cell &cell : row) {
            if (cell.flagged)
                ++count;
        }
    }
    return count;
}

int MMC_MineBoard::correctFlagCount() const
{
    int count = 0;
    for (const auto &row : m_cells)
        for (const Cell &cell : row)
            if (cell.flagged && cell.isMine)
                ++count;
    return count;
}

bool MMC_MineBoard::toggleFlag(int row, int col)
{
    if (!inBounds(row, col))
        return false;

    Cell &cell = m_cells[row][col];
    if (cell.opened)
        return cell.flagged;

    cell.flagged = !cell.flagged;
    return cell.flagged;
}

const std::vector<std::pair<int, int>> MMC_MineBoard::allMines() const
{
    std::vector<std::pair<int, int>> mines;
    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            if (m_cells[r][c].isMine)
                mines.emplace_back(r, c);
        }
    }
    return mines;
}

int MMC_MineBoard::openedCount() const
{
    int count = 0;
    for (const auto &row : m_cells)
        for (const auto &cell : row)
            if (cell.opened)
                ++count;
    return count;
}

void MMC_MineBoard::handleMinePenalty(int row, int col, std::vector<std::pair<int,int>> &closedCells, int &flagsRemoved)
{
    flagsRemoved = 0;

    // 1. Close all cells in 5x5 zone and collect ALL cells for animation
    for (int dr = -2; dr <= 2; dr++) {
        for (int dc = -2; dc <= 2; dc++) {
            int r = row + dr;
            int c = col + dc;
            if (!inBounds(r, c))
                continue;

            Cell &cell = m_cells[r][c];
            if (cell.flagged) {
                cell.flagged = false;
                ++flagsRemoved;
            }
            cell.opened = false;
            closedCells.emplace_back(r, c);
        }
    }

    // 2. Remove mine from triggered position
    m_cells[row][col].isMine = false;
    m_cells[row][col].opened = false;

    // 3. Relocate mine within 3x3 (excluding cells that already have mines)
    std::vector<std::pair<int,int>> candidates;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            int r = row + dr;
            int c = col + dc;
            if (inBounds(r, c) && !m_cells[r][c].isMine && !(r == row && c == col))
                candidates.emplace_back(r, c);
        }
    }

    if (!candidates.empty()) {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(candidates.size()) - 1);
        auto &pos = candidates[dist(gen)];
        m_cells[pos.first][pos.second].isMine = true;
    } else {
        // No available slot in 3x3, put mine back at original position
        m_cells[row][col].isMine = true;
    }

    // 4. Recalculate numbers in 5x5 zone
    static const int adjDr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static const int adjDc[8] = {-1,  0,  1,-1, 1,-1, 0, 1};

    for (int dr = -2; dr <= 2; dr++) {
        for (int dc = -2; dc <= 2; dc++) {
            int r = row + dr;
            int c = col + dc;
            if (!inBounds(r, c) || m_cells[r][c].isMine)
                continue;

            int count = 0;
            for (int i = 0; i < 8; ++i) {
                int nr = r + adjDr[i];
                int nc = c + adjDc[i];
                if (inBounds(nr, nc) && m_cells[nr][nc].isMine)
                    ++count;
            }
            m_cells[r][c].adjacent = count;
        }
    }
}
