#ifndef MVC_BATTLERACEROOMPANEL_H
#define MVC_BATTLERACEROOMPANEL_H

#include <QWidget>
#include <QLabel>
#include <QTimer>
#include <QPushButton>
#include <vector>

class MVC_MineBoardGame;

class MVC_BattleRaceRoomPanel : public QWidget
{
    Q_OBJECT
public:
    explicit MVC_BattleRaceRoomPanel(QWidget *parent = nullptr);

    void setNicknames(const QString &myNickname, const QString &enemyNickname);
    void setBoardSize(int size);
    void resetGame(int totalMines);

    // My board
    MVC_MineBoardGame *myBoard() const { return m_myBoard; }
    void setMyProgress(int percent);
    void setMyFlagCount(int used, int total);
    void startMyClock();
    void pauseMyClock();
    void resetMyClock();
    int getMyFinalTime() const;

    // Enemy board (read-only display)
    MVC_MineBoardGame *enemyBoard() const { return m_enemyBoard; }
    void setEnemyProgress(int percent);
    void setEnemyFlagCount(int used, int total);
    void startEnemyClock();
    void pauseEnemyClock();
    void resetEnemyClock();

    void setScoreDifference(int diff);
    void setMyStatus(const QString &status);
    void setMyStatusEnabled(bool enabled);
    void setEnemyStatus(const QString &status);
    void showCountdown();

signals:
    void cellClicked(int row, int col);
    void cellRightClicked(int row, int col);
    void pauseRequested();
    void readyRequested();
    void countdownFinished();

private:
    void updateTimerLabel(QLabel *label, int elapsedSec);

    // Header
    QLabel *m_myNicknameLabel;
    QLabel *m_vsLabel;
    QLabel *m_enemyNicknameLabel;
    QLabel *m_myProgressLabel;
    QLabel *m_scoreDiffLabel;
    QLabel *m_enemyProgressLabel;

    // My board panel
    MVC_MineBoardGame *m_myBoard;
    QLabel *m_myClockIcon;
    QLabel *m_myTimerLabel;
    QPushButton *m_myStatusBtn;
    QLabel *m_myFlagIcon;
    QLabel *m_myFlagCountLabel;
    QTimer m_myTimer;
    int m_myElapsedSec = 0;

    // Enemy board panel
    MVC_MineBoardGame *m_enemyBoard;
    QLabel *m_enemyClockIcon;
    QLabel *m_enemyTimerLabel;
    QLabel *m_enemyFlagIcon;
    QLabel *m_enemyFlagCountLabel;
    QLabel *m_enemyStatusLabel;
    QTimer m_enemyTimer;
    int m_enemyElapsedSec = 0;

    // Panels
    QWidget *m_myPanel;
    QWidget *m_enemyPanel;
    QWidget *m_contentWidget;

    // Countdown overlay
    QWidget *m_countdownOverlay = nullptr;
    QLabel *m_countdownLabel = nullptr;
    QTimer m_countdownTimer;
    int m_countdownSec = 0;
};

#endif // MVC_BATTLERACEROOMPANEL_H
