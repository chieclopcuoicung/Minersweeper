#include "MVC_BattleRaceRoomPanel.h"
#include "MVC_MineBoardGame.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QPixmap>

static const char *HEADER_STYLE = R"(
    background-color: #ffffff;
    border: 1.5px solid #999999;
    border-radius: 6px;
)";

static const char *BOARD_PANEL_STYLE = R"(
    background-color: #ffffff;
    border: 1.5px solid #999999;
    border-radius: 6px;
)";

static const char *PAUSE_BTN_STYLE = R"(
QPushButton {
    background-color: #ffffff;
    color: #333333;
    border: 1.5px solid #999999;
    border-radius: 4px;
    font-size: 12px;
    font-weight: bold;
    padding: 2px 8px;
}
QPushButton:hover { background-color: #f0f0f0; }
QPushButton:pressed { background-color: #e0e0e0; }
QPushButton:disabled { background-color: #f5f5f5; color: #cccccc; border-color: #cccccc; }
)";

MVC_BattleRaceRoomPanel::MVC_BattleRaceRoomPanel(QWidget *parent)
    : QWidget(parent)
{
    setStyleSheet("background-color: #f5f5f5;");
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(8);

    // ==================== HEADER ====================
    auto *headerWidget = new QWidget(this);
    headerWidget->setObjectName("headerPanel");
    headerWidget->setStyleSheet("#headerPanel { background-color: #ffffff; border: 1.5px solid #999999; border-radius: 6px; }");
    auto *headerLayout = new QVBoxLayout(headerWidget);
    headerLayout->setContentsMargins(12, 8, 12, 8);
    headerLayout->setSpacing(4);

    // Row 1: My nickname | VS | Enemy nickname
    auto *nicknameRow = new QHBoxLayout;
    nicknameRow->setSpacing(0);

    m_myNicknameLabel = new QLabel("You", headerWidget);
    m_myNicknameLabel->setAlignment(Qt::AlignCenter);
    m_myNicknameLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #333333; border: none;");

    m_vsLabel = new QLabel("VS", headerWidget);
    m_vsLabel->setAlignment(Qt::AlignCenter);
    m_vsLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #333333; border: none;");
    m_vsLabel->setFixedWidth(80);

    m_enemyNicknameLabel = new QLabel("Player 2", headerWidget);
    m_enemyNicknameLabel->setAlignment(Qt::AlignCenter);
    m_enemyNicknameLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #333333; border: none;");

    nicknameRow->addWidget(m_myNicknameLabel, 1);
    nicknameRow->addWidget(m_vsLabel, 0);
    nicknameRow->addWidget(m_enemyNicknameLabel, 1);

    // Row 2: My progress | Score diff | Enemy progress
    auto *progressRow = new QHBoxLayout;
    progressRow->setSpacing(0);

    m_myProgressLabel = new QLabel("0%", headerWidget);
    m_myProgressLabel->setAlignment(Qt::AlignCenter);
    m_myProgressLabel->setStyleSheet("font-size: 14px; color: #333333; border: none;");

    m_scoreDiffLabel = new QLabel("0", headerWidget);
    m_scoreDiffLabel->setAlignment(Qt::AlignCenter);
    m_scoreDiffLabel->setStyleSheet("font-size: 12px; color: #999999; border: none;");
    m_scoreDiffLabel->setFixedWidth(80);

    m_enemyProgressLabel = new QLabel("0%", headerWidget);
    m_enemyProgressLabel->setAlignment(Qt::AlignCenter);
    m_enemyProgressLabel->setStyleSheet("font-size: 14px; color: #333333; border: none;");

    progressRow->addWidget(m_myProgressLabel, 1);
    progressRow->addWidget(m_scoreDiffLabel, 0);
    progressRow->addWidget(m_enemyProgressLabel, 1);

    headerLayout->addLayout(nicknameRow);
    headerLayout->addLayout(progressRow);

    // ==================== BOARDS AREA ====================
    auto *boardsLayout = new QHBoxLayout;
    boardsLayout->setSpacing(10);

    // --- My Board Panel ---
    m_myPanel = new QWidget(this);
    auto *myPanel = m_myPanel;
    myPanel->setObjectName("myBoardPanel");
    myPanel->setStyleSheet("#myBoardPanel { background-color: #ffffff; border: 1.5px solid #999999; border-radius: 6px; }");
    myPanel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    auto *myPanelLayout = new QVBoxLayout(myPanel);
    myPanelLayout->setContentsMargins(5, 10, 5, 5);
    myPanelLayout->setSpacing(5);

    // Top bar: Timer | Ready | Flag (3 equal sections, icon above text)
    auto *myTopBar = new QHBoxLayout;
    myTopBar->setSpacing(0);

    // Left section: Timer (icon above text, centered)
    auto *myTimerSection = new QVBoxLayout;
    myTimerSection->setSpacing(3);
    m_myClockIcon = new QLabel(myPanel);
    m_myClockIcon->setAlignment(Qt::AlignHCenter);
    m_myClockIcon->setPixmap(
        QPixmap(":/icons/clock.png").scaled(18, 18, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    m_myClockIcon->setStyleSheet("border: none;");
    m_myTimerLabel = new QLabel("00:00", myPanel);
    m_myTimerLabel->setAlignment(Qt::AlignHCenter);
    m_myTimerLabel->setStyleSheet("font-size: 13px; color: #333333; border: none;");
    myTimerSection->addWidget(m_myClockIcon);
    myTimerSection->addWidget(m_myTimerLabel);

    // Center section: Ready
    auto *myPauseSection = new QVBoxLayout;
    m_myStatusBtn = new QPushButton("Ready", myPanel);
    m_myStatusBtn->setMinimumHeight(26);
    m_myStatusBtn->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_myStatusBtn->setCursor(Qt::PointingHandCursor);
    m_myStatusBtn->setStyleSheet(PAUSE_BTN_STYLE);
    myPauseSection->addStretch();
    myPauseSection->addWidget(m_myStatusBtn, 0, Qt::AlignHCenter);
    myPauseSection->addStretch();

    // Right section: Flag (icon above text, centered)
    auto *myFlagSection = new QVBoxLayout;
    myFlagSection->setSpacing(3);
    m_myFlagIcon = new QLabel(myPanel);
    m_myFlagIcon->setAlignment(Qt::AlignHCenter);
    m_myFlagIcon->setPixmap(
        QPixmap(":/icons/flag.png").scaled(18, 18, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    m_myFlagIcon->setStyleSheet("border: none;");
    m_myFlagCountLabel = new QLabel("0 / 0", myPanel);
    m_myFlagCountLabel->setAlignment(Qt::AlignHCenter);
    m_myFlagCountLabel->setStyleSheet("font-size: 13px; color: #333333; border: none;");
    myFlagSection->addWidget(m_myFlagIcon);
    myFlagSection->addWidget(m_myFlagCountLabel);

    myTopBar->addLayout(myTimerSection, 1);
    myTopBar->addLayout(myPauseSection, 1);
    myTopBar->addLayout(myFlagSection, 1);

    // My mine board
    m_myBoard = new MVC_MineBoardGame(myPanel);

    myPanelLayout->addLayout(myTopBar);
    myPanelLayout->addWidget(m_myBoard, 0, Qt::AlignCenter);

    // --- Enemy Board Panel ---
    m_enemyPanel = new QWidget(this);
    auto *enemyPanel = m_enemyPanel;
    enemyPanel->setObjectName("enemyBoardPanel");
    enemyPanel->setStyleSheet("#enemyBoardPanel { background-color: #ffffff; border: 1.5px solid #999999; border-radius: 6px; }");
    enemyPanel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    auto *enemyPanelLayout = new QVBoxLayout(enemyPanel);
    enemyPanelLayout->setContentsMargins(5, 10, 5, 5);
    enemyPanelLayout->setSpacing(5);

    // Top bar: Timer | Flag (2 equal sections, icon above text)
    auto *enemyTopBar = new QHBoxLayout;
    enemyTopBar->setSpacing(0);

    // Left section: Timer (icon above text, centered)
    auto *enemyTimerSection = new QVBoxLayout;
    enemyTimerSection->setSpacing(3);
    m_enemyClockIcon = new QLabel(enemyPanel);
    m_enemyClockIcon->setAlignment(Qt::AlignHCenter);
    m_enemyClockIcon->setPixmap(
        QPixmap(":/icons/clock.png").scaled(18, 18, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    m_enemyClockIcon->setStyleSheet("border: none;");
    m_enemyTimerLabel = new QLabel("00:00", enemyPanel);
    m_enemyTimerLabel->setAlignment(Qt::AlignHCenter);
    m_enemyTimerLabel->setStyleSheet("font-size: 13px; color: #333333; border: none;");
    enemyTimerSection->addWidget(m_enemyClockIcon);
    enemyTimerSection->addWidget(m_enemyTimerLabel);

    // Right section: Flag (icon above text, centered)
    auto *enemyFlagSection = new QVBoxLayout;
    enemyFlagSection->setSpacing(3);
    m_enemyFlagIcon = new QLabel(enemyPanel);
    m_enemyFlagIcon->setAlignment(Qt::AlignHCenter);
    m_enemyFlagIcon->setPixmap(
        QPixmap(":/icons/flag.png").scaled(18, 18, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    m_enemyFlagIcon->setStyleSheet("border: none;");
    m_enemyFlagCountLabel = new QLabel("0 / 0", enemyPanel);
    m_enemyFlagCountLabel->setAlignment(Qt::AlignHCenter);
    m_enemyFlagCountLabel->setStyleSheet("font-size: 13px; color: #333333; border: none;");
    enemyFlagSection->addWidget(m_enemyFlagIcon);
    enemyFlagSection->addWidget(m_enemyFlagCountLabel);

    // Center section: Status (read-only)
    auto *enemyStatusSection = new QVBoxLayout;
    m_enemyStatusLabel = new QLabel("Player 2 not ready", enemyPanel);
    m_enemyStatusLabel->setMinimumHeight(26);
    m_enemyStatusLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_enemyStatusLabel->setAlignment(Qt::AlignCenter);
    m_enemyStatusLabel->setStyleSheet(
        "font-size: 12px; font-weight: bold; color: #333333;"
        "border: 1.5px solid #999999; border-radius: 4px;"
        "background-color: #ffffff;");
    enemyStatusSection->addStretch();
    enemyStatusSection->addWidget(m_enemyStatusLabel, 0, Qt::AlignHCenter);
    enemyStatusSection->addStretch();

    enemyTopBar->addLayout(enemyTimerSection, 1);
    enemyTopBar->addLayout(enemyStatusSection, 1);
    enemyTopBar->addLayout(enemyFlagSection, 1);

    // Enemy mine board (read-only, no click signals connected)
    m_enemyBoard = new MVC_MineBoardGame(enemyPanel);
    m_enemyBoard->setInteractive(false);

    enemyPanelLayout->addLayout(enemyTopBar);
    enemyPanelLayout->addWidget(m_enemyBoard, 0, Qt::AlignCenter);

    boardsLayout->addWidget(myPanel, 0);
    boardsLayout->addWidget(enemyPanel, 0);

    // Wrap header + boards in a tight container
    m_contentWidget = new QWidget(this);
    auto *contentWidget = m_contentWidget;
    contentWidget->setObjectName("battleContent");
    contentWidget->setStyleSheet("#battleContent QLabel { background: transparent; }");
    contentWidget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    auto *contentLayout = new QVBoxLayout(contentWidget);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(8);
    contentLayout->addWidget(headerWidget);
    contentLayout->addLayout(boardsLayout);

    mainLayout->addWidget(contentWidget, 0, Qt::AlignCenter);

    // ==================== CONNECTIONS ====================
    connect(m_myBoard, &MVC_MineBoardGame::cellClicked,
            this, &MVC_BattleRaceRoomPanel::cellClicked);
    connect(m_myBoard, &MVC_MineBoardGame::cellRightClicked,
            this, &MVC_BattleRaceRoomPanel::cellRightClicked);
    connect(m_myStatusBtn, &QPushButton::clicked,
            this, &MVC_BattleRaceRoomPanel::readyRequested);

    // My timer
    connect(&m_myTimer, &QTimer::timeout, this, [this]() {
        ++m_myElapsedSec;
        updateTimerLabel(m_myTimerLabel, m_myElapsedSec);
    });

    // Enemy timer
    connect(&m_enemyTimer, &QTimer::timeout, this, [this]() {
        ++m_enemyElapsedSec;
        updateTimerLabel(m_enemyTimerLabel, m_enemyElapsedSec);
    });
}

void MVC_BattleRaceRoomPanel::setNicknames(const QString &myNickname, const QString &enemyNickname)
{
    Q_UNUSED(myNickname)
    m_myNicknameLabel->setText("You");
    m_enemyNicknameLabel->setText(enemyNickname);
    m_enemyStatusLabel->setText("Player " + enemyNickname + " not ready");
}

void MVC_BattleRaceRoomPanel::setBoardSize(int size)
{
    m_myBoard->setBoardSize(size);
    m_enemyBoard->setBoardSize(size);
    m_myPanel->adjustSize();
    m_enemyPanel->adjustSize();
    m_contentWidget->adjustSize();
    adjustSize();
    updateGeometry();
}

void MVC_BattleRaceRoomPanel::resetGame(int totalMines)
{
    m_myBoard->resetBoard();
    m_enemyBoard->resetBoard();
    resetMyClock();
    resetEnemyClock();
    setMyProgress(0);
    setEnemyProgress(0);
    setScoreDifference(0);
    setMyFlagCount(0, totalMines);
    setEnemyFlagCount(0, totalMines);
}

void MVC_BattleRaceRoomPanel::setMyProgress(int percent)
{
    m_myProgressLabel->setText(QString("%1%").arg(percent));
}

void MVC_BattleRaceRoomPanel::setMyFlagCount(int used, int total)
{
    m_myFlagCountLabel->setText(QString("%1 / %2").arg(used).arg(total));
}

void MVC_BattleRaceRoomPanel::startMyClock()
{
    m_myElapsedSec = 0;
    m_myTimerLabel->setText("00:00");
    m_myTimer.start(1000);
}

void MVC_BattleRaceRoomPanel::pauseMyClock()
{
    m_myTimer.stop();
}

void MVC_BattleRaceRoomPanel::resetMyClock()
{
    m_myTimer.stop();
    m_myElapsedSec = 0;
    m_myTimerLabel->setText("00:00");
}

int MVC_BattleRaceRoomPanel::getMyFinalTime() const
{
    return m_myElapsedSec;
}

void MVC_BattleRaceRoomPanel::setEnemyProgress(int percent)
{
    m_enemyProgressLabel->setText(QString("%1%").arg(percent));
}

void MVC_BattleRaceRoomPanel::setEnemyFlagCount(int used, int total)
{
    m_enemyFlagCountLabel->setText(QString("%1 / %2").arg(used).arg(total));
}

void MVC_BattleRaceRoomPanel::startEnemyClock()
{
    m_enemyElapsedSec = 0;
    m_enemyTimerLabel->setText("00:00");
    m_enemyTimer.start(1000);
}

void MVC_BattleRaceRoomPanel::pauseEnemyClock()
{
    m_enemyTimer.stop();
}

void MVC_BattleRaceRoomPanel::resetEnemyClock()
{
    m_enemyTimer.stop();
    m_enemyElapsedSec = 0;
    m_enemyTimerLabel->setText("00:00");
}

void MVC_BattleRaceRoomPanel::setScoreDifference(int diff)
{
    QString text;
    if (diff > 0)
        text = QString("+%1").arg(diff);
    else if (diff < 0)
        text = QString("%1").arg(diff);
    else
        text = "0";

    m_scoreDiffLabel->setText(text);

    if (diff > 0)
        m_scoreDiffLabel->setStyleSheet("font-size: 12px; color: #2e7d32; font-weight: bold; border: none;");
    else if (diff < 0)
        m_scoreDiffLabel->setStyleSheet("font-size: 12px; color: #c62828; font-weight: bold; border: none;");
    else
        m_scoreDiffLabel->setStyleSheet("font-size: 12px; color: #999999; border: none;");
}

void MVC_BattleRaceRoomPanel::setMyStatus(const QString &status)
{
    m_myStatusBtn->setText(status);
}

void MVC_BattleRaceRoomPanel::setMyStatusEnabled(bool enabled)
{
    m_myStatusBtn->setEnabled(enabled);
}

void MVC_BattleRaceRoomPanel::setEnemyStatus(const QString &status)
{
    m_enemyStatusLabel->setText(status);
}

void MVC_BattleRaceRoomPanel::showCountdown()
{
    if (!m_countdownOverlay) {
        m_countdownOverlay = new QWidget(this);
        m_countdownOverlay->setStyleSheet("background-color: rgba(0, 0, 0, 150);");
        m_countdownLabel = new QLabel(m_countdownOverlay);
        m_countdownLabel->setAlignment(Qt::AlignCenter);
        m_countdownLabel->setStyleSheet("font-size: 64px; font-weight: bold; color: #ffffff; background: transparent;");

        connect(&m_countdownTimer, &QTimer::timeout, this, [this]() {
            --m_countdownSec;
            if (m_countdownSec > 0) {
                m_countdownLabel->setText(QString::number(m_countdownSec));
            } else {
                m_countdownTimer.stop();
                m_countdownOverlay->hide();
                emit countdownFinished();
            }
        });
    }

    m_countdownSec = 3;
    m_countdownLabel->setText(QString::number(m_countdownSec));
    m_countdownOverlay->setGeometry(rect());
    m_countdownLabel->setGeometry(m_countdownOverlay->rect());
    m_countdownOverlay->raise();
    m_countdownOverlay->show();
    m_countdownTimer.start(1000);
}

void MVC_BattleRaceRoomPanel::updateTimerLabel(QLabel *label, int elapsedSec)
{
    int min = elapsedSec / 60;
    int sec = elapsedSec % 60;
    label->setText(QString("%1:%2")
        .arg(min, 2, 10, QChar('0'))
        .arg(sec, 2, 10, QChar('0')));
}
