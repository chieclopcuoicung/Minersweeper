#include "pch.h"
#include "MCC_MineController.h"
#include "MVC_MineViewManager.h"
#include "MVC_ResultDialog.h"
#include "MVC_TitleBar.h"
#include "MVC_CreateRoomDialog.h"
#include "MVC_ConfirmDialog.h"
#include "MVC_MineBoardGame.h"
#include "MVC_SidePanel.h"
#include "MVC_BestTimesDialog.h"
#include "MVC_BoardGameContainer.h"
#include "MVC_OfflineSelectPanel.h"
#include "MVC_BattleRaceRoomPanel.h"
#include "MVC_BattleResultDialog.h"
#include "MVC_AboutDialog.h"
#include <QCryptographicHash>
#include <QMetaType>
#include <QDateTime>
#include <QTimer>

// Required to use std::vector<std::string> as a parameter in Qt::QueuedConnection signals.
// Without this, Qt cannot serialize this type across thread boundaries.
Q_DECLARE_METATYPE(std::vector<std::string>)
Q_DECLARE_METATYPE(APIE_RoomAction)
Q_DECLARE_METATYPE(std::vector<PointCellOpened>)
Q_DECLARE_METATYPE(APIE_GameMode)
Q_DECLARE_METATYPE(APIE_ActionTarget)

MCC_MineController* MCC_MineController::s_instance = nullptr;

MCC_MineController* MCC_MineController::initInstance(MVC_MineViewManager* view, QObject* parent)
{
    if (s_instance == nullptr) {
        s_instance = new MCC_MineController(view, parent);
    }
    return s_instance;
}

MCC_MineController* MCC_MineController::getInstance()
{
    return s_instance;
}

void MCC_MineController::deleteInstance()
{
    delete s_instance;
    s_instance = nullptr;
}

MCC_MineController::~MCC_MineController()
{
}

MCC_MineController::MCC_MineController(MVC_MineViewManager* view, QObject* parent)
    : QObject(parent)
    , m_view(view)
{
    // Register std::vector<std::string> with Qt's meta-type system at runtime.
    // This is needed because observer callbacks arrive on a background thread (ProxyAsyncRcvTh),
    // and Qt::QueuedConnection requires the argument type to be registered to queue it
    // safely to the main (GUI) thread via the event loop.
    qRegisterMetaType<std::vector<std::string>>("std::vector<std::string>");
    qRegisterMetaType<APIE_RoomAction>("APIE_RoomAction");
    qRegisterMetaType<std::vector<PointCellOpened>>("std::vector<PointCellOpened>");
    qRegisterMetaType<APIE_GameMode>("APIE_GameMode");
    qRegisterMetaType<APIE_ActionTarget>("APIE_ActionTarget");

    connect(m_view, &MVC_MineViewManager::onlineModeSelected,
            this,   &MCC_MineController::onOnlineModeSelected);

    connect(m_view, &MVC_MineViewManager::offlineModeSelected,
            this,   &MCC_MineController::onOfflineModeSelected);

    connect(m_view->titleBar(), &MVC_TitleBar::debugMineClicked,
            this,   &MCC_MineController::onDebugMineRequested);

    connect(m_view->titleBar(), &MVC_TitleBar::aboutClicked,
            this,   &MCC_MineController::onAboutClicked);

    connect(this, &MCC_MineController::battleRaceActionReceived,
            this,   &MCC_MineController::onBattleRaceActionReceived, Qt::QueuedConnection);

    connect(this, &MCC_MineController::selectionChangeReceived,
            this,   &MCC_MineController::onSelectionChangeReceived, Qt::QueuedConnection);

    connect(this, &MCC_MineController::battleCellsOpened,
            this,   &MCC_MineController::onBattleRaceCellsReceived, Qt::QueuedConnection);

    connect(this, &MCC_MineController::battleDebugMinesReceived,
            this,   &MCC_MineController::onBattleRaceDebugMinesReceived, Qt::QueuedConnection);
    
    // ========================== OFFLINE MODE ==========================
    m_observer.initClass();

    connect(m_view->offlineSelectPanel(), &MVC_OfflineSelectPanel::playGameConfirmed,
            this, &MCC_MineController::onPlayGameConfirmed);

    connect(m_view->offlineSelectPanel(), &MVC_OfflineSelectPanel::backRequested,
            this, &MCC_MineController::onBackToSelectMode);

    connect(m_view->mineBoard(), &MVC_MineBoardGame::cellClicked,
            this, &MCC_MineController::onCellClicked);

    connect(m_view->mineBoard(), &MVC_MineBoardGame::cellRightClicked,
            this, &MCC_MineController::onCellRightClicked);

    connect(m_view->sidePanel(), &MVC_SidePanel::startOverRequested,
            this, &MCC_MineController::onStartOverRequested);

    connect(m_view->sidePanel(), &MVC_SidePanel::changeDifficultyRequested,
            this,   &MCC_MineController::onChangeDifficultyRequested);

    connect(m_view->sidePanel(), &MVC_SidePanel::pauseRequested,
            this, &MCC_MineController::onPauseRequested);

    connect(m_view->boardScreen(), &MVC_BoardGameContainer::bestTimeEntryConfirmed,
            this, &MCC_MineController::onBestTimeConfirmed);
}

void MCC_MineController::MCC_MineControllerObserver::initClass()
{
    APIC_MineModel::newInstance()->attachObserver(this);
}

void MCC_MineController::onOnlineModeSelected()
{
    onCreateBotRoomRequested();
}

void MCC_MineController::onBackToSelectMode()
{
    m_view->showSelectMode();
}

void MCC_MineController::onOfflineModeSelected()
{
    m_isOnlineMode = false;
    m_view->showOfflineSelect();
}

void MCC_MineController::MCC_MineControllerObserver::obs_battleRaceActionReceived(APIE_ActionTarget target, int rows, int cols, int mines, APIE_RoomAction action)
{
    LOG_DEBUG("MCC_MineControllerObserver: obs_battleRaceActionReceived target=%d %dx%d mines=%d action=%d", target, rows, cols, mines, action);
    emit MCC_MineController::getInstance()->battleRaceActionReceived(target, rows, cols, mines, action);
}

void MCC_MineController::MCC_MineControllerObserver::obs_battleCellsOpened(std::vector<PointCellOpened> cells, bool isEnemy)
{
    LOG_DEBUG("MCC_MineControllerObserver: obs_battleCellsOpened cells=%zu isEnemy=%d", cells.size(), isEnemy);
    emit MCC_MineController::getInstance()->battleCellsOpened(cells, isEnemy);
}

void MCC_MineController::onCreateBotRoomRequested()
{
    m_pendingInviteTarget = "Bot";
    m_pendingInviteTargetUserId = 0;

    if (m_createRoomDialog)
        delete m_createRoomDialog;

    m_createRoomDialog = new MVC_CreateRoomDialog("Bot", true, m_view);
    connect(m_createRoomDialog, &MVC_CreateRoomDialog::createRoomConfirmed,
            this, [this](APIE_GameMode mode, int rows, int cols, int mines) {
        APIE_BotDifficulty difficulty = m_createRoomDialog->selectedDifficulty();
        LOG_INFO("Create bot room: mode=%d, size=%dx%d, mines=%d, difficulty=%d", mode, rows, cols, mines, difficulty);

        APIC_MineModel::newInstance()->createBotRoom(m_currentUserId, mode, rows, cols, mines, difficulty);

        if (m_createRoomDialog) {
            m_createRoomDialog->deleteLater();
            m_createRoomDialog = nullptr;
        }

        if (mode == GAME_MODE_RACE) {
            m_isReady = false;
            m_isBattlePlaying = false;
            m_mineHitCount = 0;
            auto *panel = m_view->battleRaceRoomPanel();
            panel->setBoardSize(rows);
            panel->setNicknames(m_currentNickname, "Bot");
            panel->resetGame(mines);
            panel->setMyStatus("Ready");
            panel->setEnemyStatus("Bot ready");
            connect(panel, &MVC_BattleRaceRoomPanel::readyRequested,
                    this, &MCC_MineController::onReadyRequested, Qt::UniqueConnection);
            connect(panel, &MVC_BattleRaceRoomPanel::cellClicked,
                    this, &MCC_MineController::onBattleRaceCellClicked, Qt::UniqueConnection);
            connect(panel, &MVC_BattleRaceRoomPanel::cellRightClicked,
                    this, &MCC_MineController::onBattleRaceCellRightClicked, Qt::UniqueConnection);
            m_view->showBattleRaceRoom();
        } else if (mode == GAME_MODE_TURN_BASED || mode == GAME_MODE_TERRITORY || mode == GAME_MODE_VERSUS) {
            auto *dialog = new MVC_ResultDialog(
            MVC_ResultDialog::Sad, QString("This mode is coming soon!\nPlease try Race mode."), m_view);
            dialog->show();
            return;
        }
    });
    connect(m_createRoomDialog, &MVC_CreateRoomDialog::dialogClosed, this, [this]() {
        if (m_createRoomDialog) {
            m_createRoomDialog->deleteLater();
            m_createRoomDialog = nullptr;
        }
    });
    m_createRoomDialog->show();
}

void MCC_MineController::onSelectionChangeReceived(APIE_GameMode mode, int rows, int cols, int mines)
{
    if (m_createRoomDialog) {
        m_createRoomDialog->updateSelection(mode, rows, cols, mines);
    }
}

void MCC_MineController::onBattleRaceActionReceived(APIE_ActionTarget target, int rows, int cols, int mines, APIE_RoomAction action)
{
    switch (action) {
    case ROOM_PLAYER_READY:    handlePlayerReadyChanged(true);                     break;
    case ROOM_PLAYER_UNREADY:  handlePlayerReadyChanged(false);                    break;
    case ROOM_GAME_START:      handleGameStart(rows, cols);                        break;
    case ROOM_PROGRESS_UPDATE: handleProgressUpdate(rows, cols);                   break;
    case ROOM_TOGGLE_FLAG:     handleFlagToggled(target, rows, cols, mines);       break;
    case ROOM_HIT_MINE:        handleMineHit(target, rows, cols);                  break;
    case ROOM_WIN:             handleGameResult(target, rows, cols, mines);        break;
    case ROOM_PEER_LEFT:       handlePeerLeft();                                   break;
    case ROOM_CREATED:         handleRoomCreated();                                break;
    default: break;
    }
}

void MCC_MineController::handlePlayerReadyChanged(bool ready)
{
    auto *panel = m_view->battleRaceRoomPanel();
    if (ready)
        panel->setEnemyStatus("Player " + m_pendingInviteTarget + " ready");
    else
        panel->setEnemyStatus("Player " + m_pendingInviteTarget + " not ready");
}

void MCC_MineController::handleGameStart(int startRow, int startCol)
{
    m_startRow = startRow;
    m_startCol = startCol;
    auto *panel = m_view->battleRaceRoomPanel();
    panel->setEnemyStatus("Playing");
    connect(panel, &MVC_BattleRaceRoomPanel::countdownFinished,
            this, &MCC_MineController::onBattleRaceGameStarted, Qt::UniqueConnection);
    panel->setMyStatusEnabled(false);
    panel->showCountdown();
}

void MCC_MineController::handleProgressUpdate(int myProgress, int enemyProgress)
{
    auto *panel = m_view->battleRaceRoomPanel();
    panel->setMyProgress(myProgress);
    panel->setEnemyProgress(enemyProgress);
    panel->setScoreDifference(myProgress - enemyProgress);
}

void MCC_MineController::handleFlagToggled(APIE_ActionTarget target, int rows, int cols, int mines)
{
    auto *panel = m_view->battleRaceRoomPanel();
    if (rows == -1) {
        if (target == TARGET_SELF)
            panel->setMyFlagCount(cols, mines);
        else
            panel->setEnemyFlagCount(cols, mines);
        return;
    }
    int r = rows / 1000;
    int c = rows % 1000;
    bool flagged = (cols == 1);
    int used = mines / 1000;
    int total = mines % 1000;
    if (target == TARGET_SELF) {
        panel->myBoard()->setFlag(r, c, flagged);
        panel->setMyFlagCount(used, total);
    } else {
        panel->enemyBoard()->setFlag(r, c, flagged);
        panel->setEnemyFlagCount(used, total);
    }
}

void MCC_MineController::handleMineHit(APIE_ActionTarget target, int row, int col)
{
    auto *panel = m_view->battleRaceRoomPanel();
    m_penaltyRow = row;
    m_penaltyCol = col;
    if (target == TARGET_SELF) {
        ++m_mineHitCount;
        panel->myBoard()->lockBoard();
        panel->myBoard()->revealMine(row, col, true);
    } else {
        panel->enemyBoard()->revealMine(row, col, true);
    }
}

void MCC_MineController::handleGameResult(APIE_ActionTarget target, int myProgress, int enemyProgress, int correctFlags)
{
    auto *panel = m_view->battleRaceRoomPanel();
    panel->pauseMyClock();
    panel->pauseEnemyClock();

    MVC_BattleResultDialog::Stats stats;
    stats.isWin = (target == TARGET_ENEMY);
    stats.time = QString("%1:%2")
        .arg(panel->getMyFinalTime() / 60, 2, 10, QChar('0'))
        .arg(panel->getMyFinalTime() % 60, 2, 10, QChar('0'));
    stats.mineHits = m_mineHitCount;
    stats.correctFlags = correctFlags;
    stats.myProgress = myProgress;
    stats.enemyProgress = enemyProgress;
    stats.enemyName = m_pendingInviteTarget;

    auto *dialog = new MVC_BattleResultDialog(stats, m_view);
    connect(dialog, &MVC_BattleResultDialog::okClicked, this, [this]() {
        m_isBattlePlaying = false;
        m_view->showSelectMode();
    });
    dialog->show();
}

void MCC_MineController::handlePeerLeft()
{
    if (!m_createRoomDialog)
        return;

    m_createRoomDialog->hide();
    QString peerName = m_createRoomDialog->opponentName();
    delete m_createRoomDialog;
    m_createRoomDialog = nullptr;

    auto *dialog = new MVC_ResultDialog(
        MVC_ResultDialog::Sad,
        QString("Player %1 has left the room").arg(peerName),
        m_view);
    dialog->show();
}

void MCC_MineController::handleRoomCreated()
{
    if (!m_createRoomDialog)
        return;

    APIE_GameMode lastMode = m_createRoomDialog->selectedMode();
    int lastRows = m_createRoomDialog->selectedRows();
    int lastMines = m_createRoomDialog->selectedMines();
    QString peerName = m_createRoomDialog->opponentName();
    m_createRoomDialog->hide();
    delete m_createRoomDialog;
    m_createRoomDialog = nullptr;

    if (lastMode == GAME_MODE_RACE) {
        m_isReady = false;
        m_isBattlePlaying = false;
        m_mineHitCount = 0;
        auto *panel = m_view->battleRaceRoomPanel();
        panel->setBoardSize(lastRows);
        panel->setNicknames(m_currentNickname, peerName);
        panel->resetGame(lastMines);
        panel->setMyStatus("Ready");
        panel->setEnemyStatus("Player " + peerName + " not ready");
        connect(panel, &MVC_BattleRaceRoomPanel::readyRequested,
                this, &MCC_MineController::onReadyRequested, Qt::UniqueConnection);
        connect(panel, &MVC_BattleRaceRoomPanel::cellClicked,
                this, &MCC_MineController::onBattleRaceCellClicked, Qt::UniqueConnection);
        connect(panel, &MVC_BattleRaceRoomPanel::cellRightClicked,
                this, &MCC_MineController::onBattleRaceCellRightClicked, Qt::UniqueConnection);
        m_view->showBattleRaceRoom();
    }
}

void MCC_MineController::onReadyRequested()
{
    if (m_isBattlePlaying) {
        auto *confirm = new MVC_ConfirmDialog(
            "Do you want to give up?",
            "If you give up, your current progress will be lost.",
            m_view, "Keep Current Game", "Give Up");
        connect(confirm, &MVC_ConfirmDialog::confirmed, this, [this]() {
            APIC_MineModel::newInstance()->userGiveUp(m_currentUserId);
            m_isBattlePlaying = false;
            m_view->showSelectMode();
        });
        confirm->show();
        return;
    }

    m_isReady = !m_isReady;
    auto *panel = m_view->battleRaceRoomPanel();

    if (m_isReady) {
        panel->setMyStatus("Waiting player " + m_pendingInviteTarget + " ready");
        APIC_MineModel::newInstance()->sendBattleRaceAction(
            m_currentUserId, m_pendingInviteTargetUserId, GAME_MODE_NONE, 0, 0, 0, ROOM_PLAYER_READY);
    } else {
        panel->setMyStatus("Ready");
        APIC_MineModel::newInstance()->sendBattleRaceAction(
            m_currentUserId, m_pendingInviteTargetUserId, GAME_MODE_NONE, 0, 0, 0, ROOM_PLAYER_UNREADY);
    }
}

void MCC_MineController::onDebugMineRequested()
{
    if (m_isOnlineMode) {
        // if (!m_isBattlePlaying)
        //     return;

        // auto *board = m_view->battleRaceRoomPanel()->myBoard();
        // if (board->isDebugMineVisible()) {
        //     board->clearMineHints();
        // } else {
        //     Proxy_APIC_MineModel::newInstance()->sendBattleRaceAction(
        //         m_currentUserId, m_pendingInviteTargetUserId, GAME_MODE_NONE, 0, 0, 0, ROOM_DEBUG_MINES);
        // }
    } else {
        auto *board = m_view->mineBoard();
        if (board->isDebugMineVisible()) {
            board->clearMineHints();
        } else {
            board->setDebugMineVisible(true);
            auto mines = APIC_MineModel::newInstance()->getAllMines();
            for (const auto &p : mines)
                board->showMineHint(p.first, p.second);
        }
    }
}

void MCC_MineController::onBattleRaceDebugMinesReceived(std::vector<PointCellOpened> mines)
{
    auto *board = m_view->battleRaceRoomPanel()->myBoard();
    board->setDebugMineVisible(true);
    for (const auto &mine : mines)
        board->showMineHint(mine.x, mine.y);
}

void MCC_MineController::onBattleRaceGameStarted()
{
    m_isBattlePlaying = true;
    auto *panel = m_view->battleRaceRoomPanel();
    panel->setMyStatus("Give Up");
    panel->setMyStatusEnabled(true);

    // Lock board and highlight the start cell
    panel->myBoard()->lockBoard();
    panel->myBoard()->highlightStartCell(m_startRow, m_startCol);
    panel->enemyBoard()->lockBoard();
    panel->enemyBoard()->highlightStartCell(m_startRow, m_startCol);
    panel->startMyClock();
    panel->startEnemyClock();
}

void MCC_MineController::onBattleRaceCellClicked(int row, int col)
{
    if (!m_isBattlePlaying)
        return;

    auto *panel = m_view->battleRaceRoomPanel();

    // First click: unlock board after clicking the start cell
    if (!panel->myBoard()->isFirstClickDone()) {
        if (row != m_startRow || col != m_startCol)
            return;
        panel->myBoard()->setFirstClickDone(true);
        panel->myBoard()->unlockBoard();
    }

    // Send open cell request to server (rows=row, cols=col)
    APIC_MineModel::newInstance()->sendBattleRaceAction(
        m_currentUserId, m_pendingInviteTargetUserId, GAME_MODE_NONE, row, col, 0, ROOM_OPEN_CELL);
}

void MCC_MineController::onBattleRaceCellRightClicked(int row, int col)
{
    if (!m_isBattlePlaying)
        return;

    APIC_MineModel::newInstance()->sendBattleRaceAction(
        m_currentUserId, m_pendingInviteTargetUserId, GAME_MODE_NONE, row, col, 0, ROOM_TOGGLE_FLAG);
}

void MCC_MineController::onBattleRaceCellsReceived(std::vector<PointCellOpened> cells, bool isEnemy)
{
    auto *panel = m_view->battleRaceRoomPanel();
    auto *board = isEnemy ? panel->enemyBoard() : panel->myBoard();

    bool isPenalty = !cells.empty() && cells[0].adjacentValue == -1;

    if (isPenalty) {
        std::vector<std::pair<int,int>> cellsToClose;
        for (const auto &cell : cells)
            cellsToClose.emplace_back(cell.x, cell.y);

        // Delay 500ms for bomb display, then play wave animation
        QTimer::singleShot(500, this, [board, cellsToClose, this]() {
            board->playMinePenaltyAnimation(m_penaltyRow, m_penaltyCol, cellsToClose);
        });
    } else {
        for (const auto &cell : cells)
            board->openCell(cell.x, cell.y, cell.adjacentValue);
    }
}

void MCC_MineController::onAboutClicked()
{
    MVC_AboutDialog dialog(m_view);
    dialog.exec();
}

// ========================== OFFLINE MODE ==========================

void MCC_MineController::onPlayGameConfirmed(int rows, int cols, int mines)
{
    LOG_INFO("Play offline: size=%dx%d, mines=%d", rows, cols, mines);

    this->setOldInfo(rows, mines);
    APIC_MineModel::newInstance()->setup(rows, cols, mines);

    m_view->clearFixedSize();
    m_view->setBoardSize(rows);
    m_view->mineBoard()->resetBoard();
    m_view->sidePanel()->resetClock();
    m_view->sidePanel()->setPauseButtonText("Pause");
    m_view->sidePanel()->setPauseEnabled(false);
    m_view->sidePanel()->setStartOverButtonText("Start Over");
    m_view->sidePanel()->setStartOverEnabled(false);
    m_view->sidePanel()->setChangeDifficultyButtonText("Change Difficulty");
    m_view->sidePanel()->resetFlagCount(mines);

    m_view->showBoardScreen();

    if (m_createRoomDialog) {
        m_createRoomDialog->deleteLater();
        m_createRoomDialog = nullptr;
    }
}

void MCC_MineController::onStartOverRequested()
{
    GameState state = APIC_MineModel::newInstance()->getState();

    if (state == GameState::Running || state == GameState::Paused)
    {
        auto *confirm = new MVC_ConfirmDialog(
            "Do you want to start a new game?",
            "If you start a new game, your current progress will be lost.",
            m_view, "Keep Current Game", "Start New Game");
        connect(confirm, &MVC_ConfirmDialog::confirmed, this, [this, state]() {
            onPlayGameConfirmed(m_sizeOld, m_sizeOld, m_minesOld);
            if (state == GameState::Paused)
                m_view->mineBoard()->showPausedOverlay(false);
        });
        confirm->show();
    }
    else if (state == GameState::Win || state == GameState::Lose)
    {
        onPlayGameConfirmed(m_sizeOld, m_sizeOld, m_minesOld);
    }
}

void MCC_MineController::onChangeDifficultyRequested()
{
    GameState state = APIC_MineModel::newInstance()->getState();

    if (state == GameState::Running || state == GameState::Paused)
    {
        auto *confirm = new MVC_ConfirmDialog(
            "Do you want to start a new game?",
            "If you change difficulty, your current progress will be lost.",
            m_view, "Keep Current Game", "Start New Game");
        connect(confirm, &MVC_ConfirmDialog::confirmed, this, [this, state]() {
            if (state == GameState::Paused)
                m_view->mineBoard()->showPausedOverlay(false);
            onOfflineModeSelected();
        });
        confirm->show();
    }
    else if (state == GameState::NotStarted)
    {
        onOfflineModeSelected();
    }
    else
    {
        m_view->showBestTimesRequested(APIC_MineModel::newInstance()->getEntries());
    }
}

void MCC_MineController::onPauseRequested()
{
    switch (APIC_MineModel::newInstance()->getState()) {

    case GameState::Running:
        APIC_MineModel::newInstance()->setState(GameState::Paused);
        m_view->sidePanel()->pauseClock();
        m_view->mineBoard()->showPausedOverlay(true);
        break;

    case GameState::Paused:
        APIC_MineModel::newInstance()->setState(GameState::Running);
        m_view->sidePanel()->resumeClock();
        m_view->mineBoard()->showPausedOverlay(false);
        break;

    case GameState::Lose:
        onOfflineModeSelected();
        m_view->mineBoard()->showPausedOverlay(false);
        break;

    case GameState::Win:
        onOfflineModeSelected();
        m_view->mineBoard()->showPausedOverlay(false);
        break;

    default:
        break;
    }
}

void MCC_MineController::onCellClicked(int row, int col)
{
    if (APIC_MineModel::newInstance()->getState() == GameState::NotStarted) {
        m_view->sidePanel()->startClock();
        m_view->sidePanel()->setPauseEnabled(true);
        m_view->sidePanel()->setStartOverEnabled(true);
    }

    if (APIC_MineModel::newInstance()->getState() == GameState::Paused)
        return;

    APIC_MineModel::newInstance()->req_openCell(row, col, ans_cellOpened);
}

void MCC_MineController::ans_cellOpened(std::vector<PointCellOpened> openedCells, bool stateGameOver)
{
    if(stateGameOver)
    {
        for (const auto& cell : openedCells) {
            MCC_MineController::getInstance()->m_view->mineBoard()->openCell(cell.x, cell.y, cell.adjacentValue);
        }
    }
    else
    {
        // Do nothing
    }
    
}

void MCC_MineController::MCC_MineControllerObserver::obs_gameStateChanged(GameState state)
{
    switch (state) {
    case GameState::Running:
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseButtonText("Pause");
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseEnabled(true);
        break;

    case GameState::Paused:
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseButtonText("Resume");
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseEnabled(true);
        break;

    case GameState::Lose:
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseButtonText("Change Difficulty");
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseEnabled(true);
        MCC_MineController::getInstance()->m_view->sidePanel()->setStartOverButtonText("Play Again");
        MCC_MineController::getInstance()->m_view->sidePanel()->setStartOverEnabled(true);
        MCC_MineController::getInstance()->m_view->sidePanel()->setChangeDifficultyButtonText("Best Times");
        break;

    case GameState::Win:
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseButtonText("Change Difficulty");
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseEnabled(true);
        MCC_MineController::getInstance()->m_view->sidePanel()->setStartOverButtonText("Play Again");
        MCC_MineController::getInstance()->m_view->sidePanel()->setStartOverEnabled(true);
        MCC_MineController::getInstance()->m_view->sidePanel()->setChangeDifficultyButtonText("Best Times");
        break;

    case GameState::NotStarted:
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseButtonText("Pause");
        MCC_MineController::getInstance()->m_view->sidePanel()->setPauseEnabled(false);
        break;
    }
}

void MCC_MineController::onCellRightClicked(int row, int col)
{
    APIC_MineModel::newInstance()->req_toggleFlag(row, col, ans_flagChanged);
}

void MCC_MineController::ans_flagChanged(int row, int col, bool flagged, int flagUsed, int totalMines, bool b_result)
{
    if(b_result)
    {
        MCC_MineController::getInstance()->m_view->mineBoard()->setFlag(row, col, flagged);
        MCC_MineController::getInstance()->m_view->sidePanel()->setFlagCount(flagUsed, totalMines);
    }else
    {
        LOG_ERROR("Failed to toggle flag at (%d, %d)", row, col);
    }
}

void MCC_MineController::setOldInfo(int size, int mines)
{
    m_sizeOld = size;
    m_minesOld = mines;
}

void MCC_MineController::MCC_MineControllerObserver::obs_minesRevealed(int rowMineTriggered, int colMineTriggered, std::vector<std::pair<int,int>> mines)
{
    auto* board = MCC_MineController::getInstance()->m_view->mineBoard();

    for (const std::pair<int,int>& p : mines)
    {
        if(rowMineTriggered == p.first && colMineTriggered == p.second)
        {
            board->revealMine(p.first, p.second, true);
        }
        else
        {
            board->revealMine(p.first, p.second, false);
        }
    }
}

void MCC_MineController::MCC_MineControllerObserver::obs_gameOver(bool win)
{
    MCC_MineController::getInstance()->m_view->sidePanel()->pauseClock();

    if(win)
    {
        int finalTime = MCC_MineController::getInstance()->m_view->sidePanel()->getFinalTime();

        BestTimeEntry entry;
        entry.seconds    = finalTime;
        entry.size       = APIC_MineModel::newInstance()->getCurrentSizeField();
        entry.mines      = APIC_MineModel::newInstance()->getCurrentMinesField();

        MCC_MineController::getInstance()->m_view->showWinMode(entry);
    }
}

void MCC_MineController::onBestTimeConfirmed(const BestTimeEntry entry)
{
    APIC_MineModel::newInstance()->setBestTime(entry);
}

// ========================== END OFFLINE MODE ==========================