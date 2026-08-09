
#ifndef MMC_MINE_MODEL_H
#define MMC_MINE_MODEL_H

#include "BLKC_Common.h"
#include "APIC_MineModel.h"
#include "LIBC_List.h"
#include "MMC_BestTimesStorage.h"
#include "MMC_MineBoard.h"
#include "MMC_BattleRaceBot.h"
#include <thread>

class MMC_MineSetting;

class MMC_MineModel : public APIC_MineModel
{
    public:
        static MMC_MineModel* newInstance();
        
        void startGame(int row, int col);

        virtual void setup(int rows, int cols, int mineCount);
        virtual void req_openCell(int row, int col, void (*ans_cellOpened)(std::vector<PointCellOpened>, bool));
        virtual void attachObserver(APIC_MineModelObserver* observer);
        virtual void detachObserver(APIC_MineModelObserver* observer);
        virtual void obs_gameStateChanged(GameState state);
        virtual void req_toggleFlag(int row, int col, void (*ans_flagChanged)(int, int, bool, int, int, bool));
        virtual GameState getState() const;
        virtual void setState(GameState state);

        virtual void obs_minesRevealed(int rowMineTriggered, int colMineTriggered, std::vector<std::pair<int,int>> mines);
        virtual void obs_gameOver(bool win);

        virtual void obs_battleRaceActionReceived(APIE_ActionTarget target, int rows, int cols, int mines, APIE_RoomAction action);
        virtual void obs_battleCellsOpened(std::vector<PointCellOpened> cells, bool isEnemy); 
    
        virtual std::vector<BestTimeEntry> getEntries() const;
        virtual int getCurrentSizeField() const;
        virtual int getCurrentMinesField() const;
        void setBestTime(BestTimeEntry);
        virtual std::vector<std::pair<int,int>> getAllMines() const;

        virtual void sendBattleRaceAction(int32_t fromUserId, int32_t toUserId, APIE_GameMode mode, int rows, int cols, int mines, APIE_RoomAction action) override;
        virtual void createBotRoom(int32_t userId, APIE_GameMode mode, int rows, int cols, int mines, APIE_BotDifficulty difficulty) override;
        void battleRaceOpenCell(int32_t userId, int row, int col);
        void battleRaceToggleFlag(int32_t userId, int row, int col);
        virtual void userGiveUp(int32_t humanUserId);

    private:
        MMC_MineModel();
        ~MMC_MineModel();

    private:
        void startBotLoop(int32_t humanUserId);
        void stopBotLoop(int32_t humanUserId);
        void runBotLoop(int32_t humanUserId);

        int m_rows      = 0;
        int m_cols      = 0;
        int m_mineCount = 0;

        MMC_MineSetting* m_mineSetting;
        GameState m_state;
        static LIBC_List<APIC_MineModelObserver>  	m_pc_MineModelList;
        MMC_BestTimesStorage* m_bestTimesStorage;
        bool m_bestTimesLoaded = false;

        struct RoomReadyState {
            int32_t userA = 0, userB = 0;
            bool readyA = false, readyB = false;
            int boardRows = 0, boardCols = 0, boardMines = 0;
            int startRow = 0, startCol = 0;
            std::shared_ptr<MMC_MineBoard> boardA;
            std::shared_ptr<MMC_MineBoard> boardB;
            bool isBotRoom = false;
            APIE_BotDifficulty botDifficulty = BOT_MEDIUM;
            std::shared_ptr<MMC_BattleRaceBot> bot;
            std::thread* botThread = nullptr;
            bool botRunning = false;
        };
        std::map<int32_t, RoomReadyState> m_roomStates;
        std::mutex m_roomMutex;
};

#endif // MMC_MINE_MODEL_H