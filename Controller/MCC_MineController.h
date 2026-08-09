#ifndef MCC_MINECONTROLLER_H
#define MCC_MINECONTROLLER_H

#include <QObject>
#include <QThread>
#include <QDebug>
#include <QMap>

#include "BLKC_Common.h"
#include "APIC_MineModel.h"
#include "BestTimeEntry.h"

class MVC_MineViewManager;
class MVC_CreateRoomDialog;

class MCC_MineController : public QObject
{
    Q_OBJECT
    public:
        static MCC_MineController* initInstance(MVC_MineViewManager* view = nullptr, QObject* parent = nullptr);
        static MCC_MineController* getInstance();
        static void deleteInstance();
        void setOldInfo(int size, int mines);

        // ========================== OFFLINE MODE ==========================
        static void ans_cellOpened(std::vector<PointCellOpened> openedCells, bool stateGameOver);
        static void ans_flagChanged(int row, int col, bool flagged, int flagUsed, int totalMines, bool b_result);

    public:
        class MCC_MineControllerObserver : public APIC_MineModelObserver
        {
            public:
                // ========================== ONLINE MODE ==========================
                
                // virtual void obs_dataUserOnlineChanged(std::vector<std::string> nicknames) override;
                // virtual void obs_chatMessageReceived(std::string sender, int64_t timestamp, std::string message) override;
                // virtual void obs_privateMessageReceived(std::string sender, int64_t timestamp, std::string message) override;
                // virtual void obs_roomInviteReceived(std::string fromNickname) override;
                

                // ========================== OFFLINE MODE ==========================
                virtual void initClass();
                virtual void obs_gameStateChanged(GameState state);
                virtual void obs_minesRevealed(int rowMineTriggered, int colMineTriggered, std::vector<std::pair<int,int>> mines);
                virtual void obs_gameOver(bool win);

                virtual void obs_battleRaceActionReceived(APIE_ActionTarget target, int rows, int cols, int mines, APIE_RoomAction action) override;
                virtual void obs_battleCellsOpened(std::vector<PointCellOpened> cells, bool isEnemy) override;
                // virtual void obs_battleDebugMines(std::vector<PointCellOpened> mines) override;
                // virtual void obs_selectionChanged(APIE_GameMode mode, int rows, int cols, int mines) override;
        };

    signals:
        // ========================== ONLINE MODE ==========================
        // void connectFinished(bool success);
        // void onlineUsersChanged(std::vector<std::string> nicknames);
        // void chatMessageReceived(QString sender, qint64 timestamp, QString message);
        // void privateMessageReceived(QString sender, qint64 timestamp, QString message);
        // void roomInviteReceived(QString fromNickname);
        // void roomInviteResponseReceived(QString fromNickname, bool accepted);
        void battleRaceActionReceived(APIE_ActionTarget target, int rows, int cols, int mines, APIE_RoomAction action);
        void battleCellsOpened(std::vector<PointCellOpened> cells, bool isEnemy);
        void battleDebugMinesReceived(std::vector<PointCellOpened> mines);
        void selectionChangeReceived(APIE_GameMode mode, int rows, int cols, int mines);

    private:
        explicit MCC_MineController(MVC_MineViewManager* view, QObject* parent = nullptr);
        ~MCC_MineController() override;

        Q_DISABLE_COPY(MCC_MineController)

    private slots:
        // ========================== ONLINE MODE ==========================
        
        // void onConnectResult(bool success);
        // void onLoginRequested(const QString &username, const QString &password);
        // void onRegisterRequested(const QString &nickname, const QString &username, const QString &password);
        // void onRegisterClicked();
        // void onRegisterBackClicked();
        // void onOnlineUsersChanged(std::vector<std::string> nicknames);
        // void onSendChatMessage(const QString &message);
        // void onChatMessageReceived(QString sender, qint64 timestamp, QString message);
        // void onPrivateMessageReceived(QString sender, qint64 timestamp, QString message);
        // void onRequestOlderMessages(qint64 beforeTimestamp);
        // void onLogoutRequested();
        // void onPrivateChatRequested(const QString &playerNickname);
        // void onBackToGlobalChat();
        // void onCreateRoomRequested(const QString &playerName);
        
        // void onCreateRoomConfirmed(APIE_GameMode mode, int rows, int cols, int mines);
        void onPlayGameConfirmed(int rows, int cols, int mines);
        // void onRoomInviteReceived(QString fromNickname);
        // void onRoomInviteResponse(QString fromNickname, bool accepted);
        void onBattleRaceActionReceived(APIE_ActionTarget target, int rows, int cols, int mines, APIE_RoomAction action);
        // void onSelectionChanged(APIE_GameMode mode, int rows, int cols, int mines);
        void onSelectionChangeReceived(APIE_GameMode mode, int rows, int cols, int mines);
        void onReadyRequested();
        void onBattleRaceGameStarted();
        void onBattleRaceCellClicked(int row, int col);
        void onBattleRaceCellRightClicked(int row, int col);
        void onBattleRaceCellsReceived(std::vector<PointCellOpened> cells, bool isEnemy);
        void onBattleRaceDebugMinesReceived(std::vector<PointCellOpened> mines);
        void onDebugMineRequested();

        // ========================== OFFLINE MODE ==========================
        void onOnlineModeSelected();
        void onOfflineModeSelected();
        void onBackToSelectMode();
        void onCellClicked(int row, int col);
        void onCellRightClicked(int row, int col);
        void onStartOverRequested();
        void onChangeDifficultyRequested();
        void onPauseRequested();
        void onBestTimeConfirmed(const BestTimeEntry entry);

        void onCreateBotRoomRequested();

    private:
        void handlePlayerReadyChanged(bool ready);
        void handleGameStart(int startRow, int startCol);
        void handleProgressUpdate(int myProgress, int enemyProgress);
        void handleFlagToggled(APIE_ActionTarget target, int rows, int cols, int mines);
        void handleMineHit(APIE_ActionTarget target, int row, int col);
        void handleGameResult(APIE_ActionTarget target, int myProgress, int enemyProgress, int correctFlags);
        void handlePeerLeft();
        void handleRoomCreated();
        // void handleConfigUpdate(APIE_GameMode mode, int rows, int cols, int mines);

    private:
        MVC_MineViewManager*  m_view;                       ///< Main window reference
        MCC_MineControllerObserver m_observer;              ///< Receives server push events on background thread
        static MCC_MineController* s_instance;              ///< Singleton instance
        QString m_currentUsername;                          ///< Login username
        QString m_currentNickname;                          ///< Display name resolved from server
        int32_t m_currentUserId = 0;                        ///< Logged-in user's ID
        int32_t m_privateChatPeerUserId = 0;                ///< Active DM peer's userId
        QMap<QString, int32_t> m_nicknameToUserId;          ///< Online users lookup: nickname ¨ userId
        QThread *m_connectThread = nullptr;                 ///< Background thread for server connection
        MVC_CreateRoomDialog *m_createRoomDialog = nullptr; ///< Current room config dialog (user1 or user2)
        QString m_pendingInviteTarget;                      ///< Nickname of invited user (cleared after response)
        int32_t m_pendingInviteTargetUserId = 0;            ///< Peer's userId in current room session
        bool m_isOnlineMode = false;                        ///< Current game mode: online or offline
        bool m_isReady = false;                             ///< Local player ready state in battle room
        bool m_isBattlePlaying = false;                     ///< Whether battle race game is in progress
        int m_startRow = 0;                                 ///< Start cell row for battle race
        int m_startCol = 0;                                 ///< Start cell col for battle race
        int m_penaltyRow = 0;                               ///< Last mine hit row (for penalty animation)
        int m_penaltyCol = 0;                               ///< Last mine hit col (for penalty animation)
        int m_mineHitCount = 0;                             ///< Number of mines hit during battle race
        int m_sizeOld;                                      ///< Size current mode
        int m_minesOld;                                     ///< Mines current mode
};

#endif