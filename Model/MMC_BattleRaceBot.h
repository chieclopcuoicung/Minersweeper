#ifndef MMC_BATTLE_RACE_BOT_H
#define MMC_BATTLE_RACE_BOT_H

#include "BLKC_Common.h"
#include <vector>
#include <utility>
#include <random>

class MMC_BattleRaceBot
{
public:
    MMC_BattleRaceBot(int rows, int cols, APIE_BotDifficulty difficulty = BOT_EASY);
    ~MMC_BattleRaceBot();

    void onCellOpened(const std::vector<PointCellOpened> &cells);
    void onMinePenalty(const std::vector<std::pair<int,int>> &closedCells);
    void onFlagPlaced(int row, int col);

    std::pair<int,int> decideNextMove();
    std::vector<std::pair<int,int>> decideFlagMoves();
    int getMoveDelayMs() const;

private:
    static constexpr int CELL_UNKNOWN = -1;
    static constexpr int CELL_FLAGGED = -2;

    int m_rows;
    int m_cols;
    APIE_BotDifficulty m_difficulty;
    std::vector<std::vector<int>> m_board;
    mutable std::mt19937 m_rng;

    bool isInBounds(int r, int c) const;
    bool isUnknown(int r, int c) const;
    int countUnknownNeighbors(int r, int c) const;
    int countFlaggedNeighbors(int r, int c) const;

    std::pair<int,int> findSafeCell();
    std::vector<std::pair<int,int>> findCellsToFlag();
    std::pair<int,int> findLowestRiskCell();
    std::pair<int,int> findRandomCell();
};

#endif // MMC_BATTLE_RACE_BOT_H
