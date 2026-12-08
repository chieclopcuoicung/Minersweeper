#include "MMC_BattleRaceBot.h"
#include <algorithm>
#include <chrono>

MMC_BattleRaceBot::MMC_BattleRaceBot(int rows, int cols, APIE_BotDifficulty difficulty)
    : m_rows(rows)
    , m_cols(cols)
    , m_difficulty(difficulty)
    , m_board(rows, std::vector<int>(cols, CELL_UNKNOWN))
    , m_rng(std::chrono::steady_clock::now().time_since_epoch().count())
{
}

MMC_BattleRaceBot::~MMC_BattleRaceBot()
{
}

void MMC_BattleRaceBot::onCellOpened(const std::vector<PointCellOpened> &cells)
{
    for (const auto &cell : cells)
        if (isInBounds(cell.x, cell.y))
            m_board[cell.x][cell.y] = cell.adjacentValue;
}

void MMC_BattleRaceBot::onMinePenalty(const std::vector<std::pair<int,int>> &closedCells)
{
    for (const auto &p : closedCells)
        if (isInBounds(p.first, p.second))
            m_board[p.first][p.second] = CELL_UNKNOWN;
}

void MMC_BattleRaceBot::onFlagPlaced(int row, int col)
{
    if (isInBounds(row, col))
        m_board[row][col] = CELL_FLAGGED;
}

std::pair<int,int> MMC_BattleRaceBot::decideNextMove()
{
    // All difficulties try safe cells first
    auto safe = findSafeCell();
    if (safe.first != -1)
        return safe;

    switch (m_difficulty) {
    case BOT_HARD:
        {
            auto low = findLowestRiskCell();
            if (low.first != -1)
                return low;
        }
        break;
    case BOT_MEDIUM:
        {
            // 50% chance to use risk analysis, otherwise random
            if (m_rng() % 2 == 0) {
                auto low = findLowestRiskCell();
                if (low.first != -1)
                    return low;
            }
        }
        break;
    case BOT_EASY:
        break;
    }

    return findRandomCell();
}

int MMC_BattleRaceBot::getMoveDelayMs() const
{
    switch (m_difficulty) {
    case BOT_EASY:   return 2000 + (m_rng() % 2000); // 2000-4000ms
    case BOT_MEDIUM: return 1200 + (m_rng() % 800);  // 1200-2000ms
    case BOT_HARD:   return 500  + (m_rng() % 500);  // 500-1000ms
    }
    return 1000;
}

bool MMC_BattleRaceBot::isInBounds(int r, int c) const
{
    return r >= 0 && r < m_rows && c >= 0 && c < m_cols;
}

bool MMC_BattleRaceBot::isUnknown(int r, int c) const
{
    return isInBounds(r, c) && m_board[r][c] == CELL_UNKNOWN;
}

int MMC_BattleRaceBot::countUnknownNeighbors(int r, int c) const
{
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc)
            if ((dr || dc) && isUnknown(r + dr, c + dc))
                ++count;
    return count;
}

int MMC_BattleRaceBot::countFlaggedNeighbors(int r, int c) const
{
    int count = 0;
    for (int dr = -1; dr <= 1; ++dr)
        for (int dc = -1; dc <= 1; ++dc)
            if ((dr || dc) && isInBounds(r + dr, c + dc)
                && m_board[r + dr][c + dc] == CELL_FLAGGED)
                ++count;
    return count;
}

std::vector<std::pair<int,int>> MMC_BattleRaceBot::decideFlagMoves()
{
    if (m_difficulty == BOT_EASY)
        return {};

    return findCellsToFlag();
}

std::vector<std::pair<int,int>> MMC_BattleRaceBot::findCellsToFlag()
{
    std::vector<std::pair<int,int>> result;

    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            int num = m_board[r][c];
            if (num <= 0)
                continue;

            int flagged = countFlaggedNeighbors(r, c);
            int unknown = countUnknownNeighbors(r, c);

            // Remaining unknowns == remaining mines ¨ all unknowns are mines
            if (unknown > 0 && (num - flagged) == unknown) {
                for (int dr = -1; dr <= 1; ++dr)
                    for (int dc = -1; dc <= 1; ++dc)
                        if ((dr || dc) && isUnknown(r + dr, c + dc))
                            result.emplace_back(r + dr, c + dc);
            }
        }
    }

    return result;
}

std::pair<int,int> MMC_BattleRaceBot::findSafeCell()
{
    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            int num = m_board[r][c];
            if (num < 0)
                continue;

            int flagged = countFlaggedNeighbors(r, c);

            // All mines around this number are flagged ¨ unknown neighbors are safe
            if (num > 0 && flagged == num) {
                for (int dr = -1; dr <= 1; ++dr)
                    for (int dc = -1; dc <= 1; ++dc)
                        if ((dr || dc) && isUnknown(r + dr, c + dc))
                            return {r + dr, c + dc};
            }

            // Number is 0 ¨ all neighbors are safe (shouldn't have unknowns normally, but check)
            if (num == 0) {
                for (int dr = -1; dr <= 1; ++dr)
                    for (int dc = -1; dc <= 1; ++dc)
                        if ((dr || dc) && isUnknown(r + dr, c + dc))
                            return {r + dr, c + dc};
            }
        }
    }
    return {-1, -1};
}

std::pair<int,int> MMC_BattleRaceBot::findLowestRiskCell()
{
    // For each unknown cell, estimate mine probability based on adjacent numbers
    std::pair<int,int> best = {-1, -1};
    double lowestRisk = 1.0;

    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            if (!isUnknown(r, c))
                continue;

            double maxRisk = 0.0;
            bool hasNumberNeighbor = false;

            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (!(dr || dc))
                        continue;
                    int nr = r + dr, nc = c + dc;
                    if (!isInBounds(nr, nc) || m_board[nr][nc] < 0)
                        continue;

                    hasNumberNeighbor = true;
                    int num = m_board[nr][nc];
                    int flagged = countFlaggedNeighbors(nr, nc);
                    int unknown = countUnknownNeighbors(nr, nc);

                    if (unknown > 0) {
                        // Remaining mines / remaining unknown cells
                        double risk = static_cast<double>(num - flagged) / unknown;
                        maxRisk = std::max(maxRisk, risk);
                    }
                }
            }

            // Prefer cells with number neighbors (more info) over isolated unknowns
            if (hasNumberNeighbor && maxRisk < lowestRisk) {
                lowestRisk = maxRisk;
                best = {r, c};
            }
        }
    }

    return best;
}

std::pair<int,int> MMC_BattleRaceBot::findRandomCell()
{
    std::vector<std::pair<int,int>> unknowns;
    for (int r = 0; r < m_rows; ++r)
        for (int c = 0; c < m_cols; ++c)
            if (m_board[r][c] == CELL_UNKNOWN)
                unknowns.emplace_back(r, c);

    if (unknowns.empty())
        return {-1, -1};

    std::uniform_int_distribution<int> dist(0, unknowns.size() - 1);
    return unknowns[dist(m_rng)];
}
