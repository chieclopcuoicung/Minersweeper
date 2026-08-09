#include "pch.h"
#include "MMC_MineModel.h"
#include "MMC_MineSetting.h"
#include <chrono>

LIBC_List<APIC_MineModelObserver>   MMC_MineModel::m_pc_MineModelList;

APIC_MineModel* APIC_MineModel::newInstance()
{
    return MMC_MineModel::newInstance();
}

MMC_MineModel::MMC_MineModel()
{
    m_mineSetting = new MMC_MineSetting();
    m_bestTimesStorage= new MMC_BestTimesStorage();
}

MMC_MineModel::~MMC_MineModel()
{
    delete m_mineSetting;
    delete m_bestTimesStorage;
}

MMC_MineModel* MMC_MineModel::newInstance()
{
    static MMC_MineModel c_Model;
    return &c_Model;
}

void MMC_MineModel::setup(int rows, int cols, int mineCount)
{
    m_rows      = rows;
    m_cols      = cols;
    m_mineCount = mineCount;

    m_mineSetting->init(rows, cols);

    if (!m_bestTimesLoaded)
    {
        m_bestTimesStorage->load();
        m_bestTimesLoaded = true;
    }

    m_state = GameState::NotStarted;
}

void MMC_MineModel::startGame(int row, int col)
{
    m_mineSetting->calculateSafeZone(row, col, m_mineCount);
    m_mineSetting->placeMines(m_mineCount);
    m_mineSetting->calculateNumbers();

    setState(GameState::Running);
}

void MMC_MineModel::setState(GameState state)
{
    if (m_state == state)
        return;

    m_state = state;
    APIC_MineModel::newInstance()->obs_gameStateChanged(m_state);
}

void MMC_MineModel::req_openCell(int row, int col, void (*ans_cellOpened)(std::vector<PointCellOpened>, bool))
{
    if( ans_cellOpened != NULL )
    {
        void(*p)(std::vector<PointCellOpened>, bool) = reinterpret_cast< void(*)( std::vector<PointCellOpened>, bool ) >(ans_cellOpened);
        std::vector<PointCellOpened> openedCells;
        openedCells.clear();
        if (m_state == GameState::Lose || m_state == GameState::Win){
            (*p)(openedCells, false);
            return;
        }

        if (m_state == GameState::NotStarted) {
            startGame(row, col);
        }

        bool hitMine = m_mineSetting->openCell(row, col, openedCells);

        if (hitMine) {
            APIC_MineModel::newInstance()->obs_minesRevealed(row, col, m_mineSetting->allMines());
            setState(GameState::Lose);
            APIC_MineModel::newInstance()->obs_gameOver(false);
            (*p)(openedCells, false);
            return;
        }

        if (m_mineSetting->checkWin()) {
            setState(GameState::Win);
            APIC_MineModel::newInstance()->obs_gameOver(true);
            (*p)(openedCells, false);
            return;
        }

        (*p)(openedCells, true);
    }
    else
    {
        LOG_ERROR("ans_cellOpened is NULL");
    }
    
}

void MMC_MineModel::attachObserver(APIC_MineModelObserver* pc_obs)
{
    if(NULL == pc_obs){
		LOG_ERROR("Assert Failed!");
	}

    m_pc_MineModelList.Lock();
	m_pc_MineModelList.add( pc_obs );
	m_pc_MineModelList.UnLock();
}

void MMC_MineModel::detachObserver(APIC_MineModelObserver* pc_obs)
{
    if(NULL == pc_obs){
		LOG_ERROR("Assert Failed!");
	}

    m_pc_MineModelList.Lock();
	m_pc_MineModelList.del( pc_obs );
	m_pc_MineModelList.UnLock();
}

void MMC_MineModel::obs_gameStateChanged(GameState state)
{
    m_pc_MineModelList.Lock();
	APIC_MineModelObserver* pc_MineModelObserver = m_pc_MineModelList.findFirst();
	while(NULL != pc_MineModelObserver){
		pc_MineModelObserver->obs_gameStateChanged(state);
		pc_MineModelObserver = m_pc_MineModelList.findNext();
	}
	m_pc_MineModelList.UnLock();
}

void MMC_MineModel::req_toggleFlag(int row, int col, void (*ans_flagChanged)(int, int, bool, int, int, bool))
{
    if( ans_flagChanged != NULL )
    {
        void(*p)(int, int, bool, int, int, bool) = reinterpret_cast< void(*)(int, int, bool, int, int, bool) >(ans_flagChanged);
    
        if ((m_state == GameState::Lose || m_state == GameState::Win || m_state == GameState::Paused) ||
            (m_mineSetting->flagCount() + 1 > m_mineCount && !m_mineSetting->isFlagged(row, col)))
            {
                (*p)(row, col, false, m_mineSetting->flagCount(), m_mineCount, false);
                return;
            }

        bool flagged = m_mineSetting->toggleFlag(row, col);

        (*p)(row, col, flagged, m_mineSetting->flagCount(), m_mineCount, true);

    }
    else
    {
        LOG_ERROR("ans_flagChanged is NULL");
    }
}

GameState MMC_MineModel::getState() const
{
    return m_state;
}

void MMC_MineModel::obs_minesRevealed(int rowMineTriggered, int colMineTriggered, std::vector<std::pair<int,int>> mines)
{
    m_pc_MineModelList.Lock();
    APIC_MineModelObserver* pc_MineModelObserver = m_pc_MineModelList.findFirst();
    while(NULL != pc_MineModelObserver){
        pc_MineModelObserver->obs_minesRevealed(rowMineTriggered, colMineTriggered, mines);
        pc_MineModelObserver = m_pc_MineModelList.findNext();
    }
    m_pc_MineModelList.UnLock();
}

void MMC_MineModel::obs_gameOver(bool win)
{
    m_pc_MineModelList.Lock();
    APIC_MineModelObserver* pc_MineModelObserver = m_pc_MineModelList.findFirst();
    while(NULL != pc_MineModelObserver){
        pc_MineModelObserver->obs_gameOver(win);
        pc_MineModelObserver = m_pc_MineModelList.findNext();
    }
    m_pc_MineModelList.UnLock();
}

std::vector<BestTimeEntry> MMC_MineModel::getEntries() const
{
    return m_bestTimesStorage->entries();
}

void MMC_MineModel::setBestTime(BestTimeEntry entry)
{
    m_bestTimesStorage->addEntry(entry);
    m_bestTimesStorage->sortEntries();
    m_bestTimesStorage->save();
}

int MMC_MineModel::getCurrentSizeField() const
{
    return m_rows;
}

int MMC_MineModel::getCurrentMinesField() const
{
    return m_mineCount;
}

std::vector<std::pair<int,int>> MMC_MineModel::getAllMines() const
{
    return m_mineSetting->allMines();
}

// bot

void MMC_MineModel::createBotRoom(int32_t userId, APIE_GameMode mode, int rows, int cols, int mines, APIE_BotDifficulty difficulty)
{
    // LOG_INFO("Create bot room: userId=%d, mode=%d, size=%dx%d, mines=%d, difficulty=%d", userId, mode, rows, cols, mines, difficulty);

    std::lock_guard<std::mutex> lock(m_roomMutex);
    RoomReadyState state;
    state.userA = userId;
    state.userB = 0;
    state.readyA = false;
    state.readyB = true;
    state.boardRows = rows;
    state.boardCols = cols;
    state.boardMines = mines;
    state.isBotRoom = true;
    state.botDifficulty = difficulty;
    m_roomStates[userId] = std::move(state);
}

void MMC_MineModel::sendBattleRaceAction(int32_t fromUserId, int32_t toUserId, APIE_GameMode mode, int rows, int cols, int mines, APIE_RoomAction action)
{
    // LOG_INFO("Room config change: userId=%d -> userId=%d, mode=%d, size=%dx%d, mines=%d, action=%d", fromUserId, toUserId, static_cast<int>(mode), rows, cols, mines, action);

    if (action == ROOM_CREATED) {
        std::lock_guard<std::mutex> lock(m_roomMutex);
        RoomReadyState state;
        state.userA = fromUserId;
        state.userB = toUserId;
        state.readyA = false;
        state.boardRows = rows;
        state.boardCols = cols;
        state.boardMines = mines;
        state.isBotRoom = (toUserId == 0);
        state.readyB = state.isBotRoom;
        m_roomStates[fromUserId] = std::move(state);
    }

    if (action == ROOM_PLAYER_READY || action == ROOM_PLAYER_UNREADY) {
        std::lock_guard<std::mutex> lock(m_roomMutex);
        auto it = m_roomStates.find(fromUserId);
        if (it != m_roomStates.end()) {
            RoomReadyState &rs = it->second;
            bool ready = (action == ROOM_PLAYER_READY);
            if (fromUserId == rs.userA) rs.readyA = ready;
            else rs.readyB = ready;

            if (!rs.isBotRoom) {
                m_roomStates[rs.userA] = rs;
                m_roomStates[rs.userB] = rs;
            }

            if (rs.readyA && rs.readyB) {
                static std::random_device rd;
                static std::mt19937 gen(rd());
                std::uniform_int_distribution<int> distRow(0, rs.boardRows - 1);
                std::uniform_int_distribution<int> distCol(0, rs.boardCols - 1);
                int startRow = distRow(gen);
                int startCol = distCol(gen);

                // Generate identical boards for each player
                auto boardA = std::make_shared<MMC_MineBoard>();
                boardA->init(rs.boardRows, rs.boardCols);
                boardA->calculateSafeZone(startRow, startCol, rs.boardMines);
                boardA->placeMines(rs.boardMines);
                boardA->calculateNumbers();

                // Copy mine layout to second board
                auto boardB = std::make_shared<MMC_MineBoard>(*boardA);

                rs.startRow = startRow;
                rs.startCol = startCol;
                rs.boardA = boardA;
                rs.boardB = boardB;
                m_roomStates[rs.userA] = rs;
                if (!rs.isBotRoom)
                    m_roomStates[rs.userB] = rs;

                APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_SELF, startRow, startCol, 0, ROOM_GAME_START);

                rs.bot = std::make_shared<MMC_BattleRaceBot>(rs.boardRows, rs.boardCols, rs.botDifficulty);
                m_roomStates[rs.userA] = rs;
                startBotLoop(rs.userA);

                return;
            }
        }
    }

    if (action == ROOM_OPEN_CELL) {
        battleRaceOpenCell(fromUserId, rows, cols);
        return;
    }

    if (action == ROOM_TOGGLE_FLAG) {
        battleRaceToggleFlag(fromUserId, rows, cols);
        return;
    }

    if (action == ROOM_DEBUG_MINES) {
        // battleRaceDebugMines(fromUserId);
        return;
    }

    APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_SELF, rows, cols, mines, action);
}

void MMC_MineModel::obs_battleRaceActionReceived(APIE_ActionTarget target, int rows, int cols, int mines, APIE_RoomAction action)
{
    m_pc_MineModelList.Lock();
    APIC_MineModelObserver* pc_MineModelObserver = m_pc_MineModelList.findFirst();
    while(NULL != pc_MineModelObserver){
        pc_MineModelObserver->obs_battleRaceActionReceived(target, rows, cols, mines, action);
        pc_MineModelObserver = m_pc_MineModelList.findNext();
    }
    m_pc_MineModelList.UnLock();
}

void MMC_MineModel::obs_battleCellsOpened(std::vector<PointCellOpened> cells, bool isEnemy)
{
    m_pc_MineModelList.Lock();
    APIC_MineModelObserver* pc_MineModelObserver = m_pc_MineModelList.findFirst();
    while(NULL != pc_MineModelObserver){
        pc_MineModelObserver->obs_battleCellsOpened(cells, isEnemy);
        pc_MineModelObserver = m_pc_MineModelList.findNext();
    }
    m_pc_MineModelList.UnLock();
}

void MMC_MineModel::startBotLoop(int32_t humanUserId)
{
    auto it = m_roomStates.find(humanUserId);
    if (it == m_roomStates.end() || !it->second.isBotRoom)
        return;

    RoomReadyState &rs = it->second;
    rs.botRunning = true;

    rs.botThread = new std::thread([this, humanUserId]() {
        runBotLoop(humanUserId);
    });
}

void MMC_MineModel::stopBotLoop(int32_t humanUserId)
{
    auto it = m_roomStates.find(humanUserId);
    if (it != m_roomStates.end())
        it->second.botRunning = false;
}

void MMC_MineModel::userGiveUp(int32_t humanUserId)
{
    stopBotLoop(humanUserId);
}

void MMC_MineModel::runBotLoop(int32_t humanUserId)
{
    // Wait for client countdown (3s) + buffer
    std::this_thread::sleep_for(std::chrono::seconds(4));

    // Bot's first move: open the start cell (same rule as human player)
    {
        std::lock_guard<std::mutex> lock(m_roomMutex);
        auto it = m_roomStates.find(humanUserId);
        if (it == m_roomStates.end() || !it->second.botRunning || !it->second.bot)
            return;

        RoomReadyState &rs = it->second;
        std::vector<PointCellOpened> openedCells;
        rs.boardB->openCell(rs.startRow, rs.startCol, openedCells);
        rs.bot->onCellOpened(openedCells);

        int totalSafe = rs.boardB->totalSafeCells();
        int pctA = (rs.boardA && totalSafe > 0) ? (rs.boardA->openedCount() * 100 / totalSafe) : 0;
        int pctB = (rs.boardB && totalSafe > 0) ? (rs.boardB->openedCount() * 100 / totalSafe) : 0;

        APIC_MineModel::newInstance()->obs_battleCellsOpened(openedCells, true);
        APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_SELF, pctA, pctB, 0, ROOM_PROGRESS_UPDATE);
    }

    std::vector<PointCellOpened> penaltyCells;

    while (true) {
        int delayMs;
        {
            std::lock_guard<std::mutex> lock(m_roomMutex);
            auto it = m_roomStates.find(humanUserId);
            if (it == m_roomStates.end() || !it->second.botRunning || !it->second.bot)
                break;
            delayMs = it->second.bot->getMoveDelayMs();
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));

        std::lock_guard<std::mutex> lock(m_roomMutex);
        auto it = m_roomStates.find(humanUserId);
        if (it == m_roomStates.end() || !it->second.botRunning || !it->second.bot)
            break;

        RoomReadyState &rs = it->second;

        // Bot places at most 1 flag per tick
        auto flagMoves = rs.bot->decideFlagMoves();
        if (!flagMoves.empty()) {
            auto [fr, fc] = flagMoves[0];
            if (rs.boardB->flagCount() < rs.boardB->mineCount() && !rs.boardB->isFlagged(fr, fc)) {
                rs.boardB->toggleFlag(fr, fc);
                rs.bot->onFlagPlaced(fr, fc);

                int used = rs.boardB->flagCount();
                int total = rs.boardB->mineCount();
                APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_ENEMY, fr * 1000 + fc, 1, used * 1000 + total, ROOM_TOGGLE_FLAG);
  
            }
        }

        auto [row, col] = rs.bot->decideNextMove();
        if (row == -1)
            break;

        std::vector<PointCellOpened> openedCells;
        bool hitMine = rs.boardB->openCell(row, col, openedCells);

        rs.bot->onCellOpened(openedCells);

        if (hitMine) {
            std::vector<std::pair<int,int>> closedCells;
            int flagsRemoved = 0;
            rs.boardB->handleMinePenalty(row, col, closedCells, flagsRemoved);
            rs.bot->onMinePenalty(closedCells);

            penaltyCells.clear();
            for (const auto &p : closedCells)
                penaltyCells.push_back({p.first, p.second, -1});
        }

        int totalSafe = rs.boardB->totalSafeCells();
        int pctA = (rs.boardA && totalSafe > 0) ? (rs.boardA->openedCount() * 100 / totalSafe) : 0;
        int pctB = (rs.boardB && totalSafe > 0) ? (rs.boardB->openedCount() * 100 / totalSafe) : 0;


        APIC_MineModel::newInstance()->obs_battleCellsOpened(openedCells, true);
        APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_SELF, pctA, pctB, 0, ROOM_PROGRESS_UPDATE);
        if (hitMine) {
            APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_ENEMY, row, col, 0, ROOM_HIT_MINE);
            APIC_MineModel::newInstance()->obs_battleCellsOpened(penaltyCells, true);
        }


        if (rs.boardB->checkWin()) {
            int loserCorrectFlags = rs.boardA ? rs.boardA->correctFlagCount() : 0;

            APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_SELF, pctA, pctB, loserCorrectFlags, ROOM_WIN);

            rs.botRunning = false;
            break;
        }
    }
}

void MMC_MineModel::battleRaceOpenCell(int32_t userId, int row, int col)
{
    std::lock_guard<std::mutex> lock(m_roomMutex);
    auto it = m_roomStates.find(userId);
    if (it == m_roomStates.end())
        return;

    RoomReadyState &rs = it->second;
    auto &board = (userId == rs.userA) ? rs.boardA : rs.boardB;
    if (!board)
        return;

    std::vector<PointCellOpened> openedCells;
    bool hitMine = board->openCell(row, col, openedCells);

    int32_t otherUserId = (userId == rs.userA) ? rs.userB : rs.userA;
    int totalSafe = board->totalSafeCells();
    auto &boardA = rs.boardA;
    auto &boardB = rs.boardB;
    int pctA = (boardA && totalSafe > 0) ? (boardA->openedCount() * 100 / totalSafe) : 0;
    int pctB = (boardB && totalSafe > 0) ? (boardB->openedCount() * 100 / totalSafe) : 0;

    // Compute mine penalty data if needed
    std::vector<PointCellOpened> penaltyCells;
    int pctAfterA = pctA, pctAfterB = pctB;
    int flagsRemoved = 0;
    int flagUsed = 0, flagTotal = 0;

    if (hitMine) {
        std::vector<std::pair<int,int>> closedCells;
        board->handleMinePenalty(row, col, closedCells, flagsRemoved);

        for (const auto &p : closedCells)
            penaltyCells.push_back({p.first, p.second, -1});

        pctAfterA = (boardA && totalSafe > 0) ? (boardA->openedCount() * 100 / totalSafe) : 0;
        pctAfterB = (boardB && totalSafe > 0) ? (boardB->openedCount() * 100 / totalSafe) : 0;

        if (flagsRemoved > 0) {
            flagUsed = board->flagCount();
            flagTotal = board->mineCount();
        }
    }

    // Compute win data if needed
    bool won = !hitMine && board->checkWin();
    int winnerPct = 0, loserPct = 0, winnerFlags = 0, loserFlags = 0;
    if (won) {
        winnerPct = (userId == rs.userA) ? pctA : pctB;
        loserPct = (userId == rs.userA) ? pctB : pctA;
        auto &otherBoard = (userId == rs.userA) ? rs.boardB : rs.boardA;
        winnerFlags = board->correctFlagCount();
        loserFlags = otherBoard ? otherBoard->correctFlagCount() : 0;
    }

    m_roomStates[rs.userA] = rs;
    if (!rs.isBotRoom)
        m_roomStates[rs.userB] = rs;

    // Perspective: acting player sees (myPct, enemyPct), other sees (theirPct, actorPct)
    int actorPct = (userId == rs.userA) ? pctA : pctB;
    int otherPct = (userId == rs.userA) ? pctB : pctA;
    int actorPctAfter = (userId == rs.userA) ? pctAfterA : pctAfterB;
    int otherPctAfter = (userId == rs.userA) ? pctAfterB : pctAfterA;

    if (won && rs.isBotRoom)
        stopBotLoop(rs.userA);

    // Single-pass notification (skip bot userId=0)
    int sessionUid = 0;
    m_pc_MineModelList.Lock();
    APIC_MineModelObserver* pc_obs = m_pc_MineModelList.findFirst();
    while (pc_obs) {
        
        if (sessionUid == userId) {
            pc_obs->obs_battleCellsOpened(openedCells, false);
            pc_obs->obs_battleRaceActionReceived(TARGET_SELF, actorPct, otherPct, 0, ROOM_PROGRESS_UPDATE);
            if (hitMine) {
                pc_obs->obs_battleRaceActionReceived(TARGET_SELF, row, col, 0, ROOM_HIT_MINE);
                pc_obs->obs_battleCellsOpened(penaltyCells, false);
                pc_obs->obs_battleRaceActionReceived(TARGET_SELF, actorPctAfter, otherPctAfter, 0, ROOM_PROGRESS_UPDATE);
                if (flagsRemoved > 0)
                    pc_obs->obs_battleRaceActionReceived(TARGET_SELF, -1, flagUsed, flagTotal, ROOM_TOGGLE_FLAG);
            }
            if (won)
                pc_obs->obs_battleRaceActionReceived(TARGET_ENEMY, winnerPct, loserPct, winnerFlags, ROOM_WIN);
        } else if (otherUserId != 0 && sessionUid == otherUserId) {
            pc_obs->obs_battleCellsOpened(openedCells, true);
            pc_obs->obs_battleRaceActionReceived(TARGET_SELF, otherPct, actorPct, 0, ROOM_PROGRESS_UPDATE);
            if (hitMine) {
                pc_obs->obs_battleRaceActionReceived(TARGET_ENEMY, row, col, 0, ROOM_HIT_MINE);
                pc_obs->obs_battleCellsOpened(penaltyCells, true);
                pc_obs->obs_battleRaceActionReceived(TARGET_SELF, otherPctAfter, actorPctAfter, 0, ROOM_PROGRESS_UPDATE);
                if (flagsRemoved > 0)
                    pc_obs->obs_battleRaceActionReceived(TARGET_ENEMY, -1, flagUsed, flagTotal, ROOM_TOGGLE_FLAG);
            }
            if (won)
                pc_obs->obs_battleRaceActionReceived(TARGET_SELF, loserPct, winnerPct, loserFlags, ROOM_WIN);
        }

        pc_obs = m_pc_MineModelList.findNext();
    }
    m_pc_MineModelList.UnLock();
}

void MMC_MineModel::battleRaceToggleFlag(int32_t userId, int row, int col)
{
    std::lock_guard<std::mutex> lock(m_roomMutex);
    auto it = m_roomStates.find(userId);
    if (it == m_roomStates.end())
        return;

    RoomReadyState &rs = it->second;
    auto &board = (userId == rs.userA) ? rs.boardA : rs.boardB;
    LOG_INFO("User %d toggles flag at (%d, %d)", userId, row, col);
    if (!board)
        return;

    if (board->flagCount() >= board->mineCount() && !board->isFlagged(row, col))
        return;

    bool flagged = board->toggleFlag(row, col);
    int used = board->flagCount();
    int total = board->mineCount();

    m_roomStates[rs.userA] = rs;
    m_roomStates[rs.userB] = rs;

    int32_t otherUserId = (userId == rs.userA) ? rs.userB : rs.userA;

    // rows=row*1000+col, cols=flagged, mines=used*1000+total
    if(userId == 0)
        APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_SELF, row * 1000 + col, flagged ? 1 : 0, used * 1000 + total, ROOM_TOGGLE_FLAG);
    else
        APIC_MineModel::newInstance()->obs_battleRaceActionReceived(TARGET_ENEMY, row * 1000 + col, flagged ? 1 : 0, used * 1000 + total, ROOM_TOGGLE_FLAG);

}