#include "MVC_SidePanel.h"
#include <QVBoxLayout>
#include <QPixmap>

static const char *SIDE_BTN_STYLE = R"(
QPushButton {
    background-color: #ffffff;
    color: #333333;
    border: 1.5px solid #999999;
    border-radius: 4px;
    font-size: 13px;
    font-weight: bold;
}
QPushButton:hover { background-color: #f0f0f0; }
QPushButton:pressed { background-color: #e0e0e0; }
QPushButton:disabled { background-color: #f5f5f5; color: #cccccc; border-color: #cccccc; }
)";

MVC_SidePanel::MVC_SidePanel(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(5, 10, 5, 0);
    layout->setSpacing(5);

    // Flag block
    auto *flagBlock = new QVBoxLayout;
    flagBlock->setSpacing(0);

    m_flagLabel = new QLabel(this);
    m_flagLabel->setAlignment(Qt::AlignHCenter);
    m_flagLabel->setPixmap(
        QPixmap(":/icons/flag.png").scaled(26, 26, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    m_flagCountLabel = new QLabel("0 / 0", this);
    m_flagCountLabel->setAlignment(Qt::AlignHCenter);
    m_flagCountLabel->setStyleSheet("font-size: 15px; color: #333333;");

    flagBlock->addWidget(m_flagLabel);
    flagBlock->addWidget(m_flagCountLabel);

    // Timer block
    auto *timerBlock = new QVBoxLayout;
    timerBlock->setSpacing(0);

    m_clockIcon = new QLabel(this);
    m_clockIcon->setAlignment(Qt::AlignHCenter);
    m_clockIcon->setPixmap(
        QPixmap(":/icons/clock.png").scaled(26, 26, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    m_timeLabel = new QLabel("00:00", this);
    m_timeLabel->setAlignment(Qt::AlignHCenter);
    m_timeLabel->setStyleSheet("font-size: 15px; color: #333333;");

    timerBlock->addWidget(m_clockIcon);
    timerBlock->addWidget(m_timeLabel);

    auto *widgetContainer = new QWidget(this);
    auto *layoutContainer = new QVBoxLayout(widgetContainer);
    layoutContainer->setContentsMargins(0, 0, 0, 0);
    layoutContainer->setSpacing(10);
    layoutContainer->addLayout(flagBlock);
    layoutContainer->addLayout(timerBlock);

    layout->addWidget(widgetContainer);
    layout->addStretch();

    // Buttons
    const int btnWidth = 140;
    const int btnHeight = 65;

    m_btnStartOver = new QPushButton("Start Over", this);
    m_btnChangeDifficulty = new QPushButton("Change Difficulty", this);
    m_myStatusBtn = new QPushButton("Pause", this);

    for (auto *b : {m_btnStartOver, m_btnChangeDifficulty, m_myStatusBtn}) {
        b->setFixedSize(btnWidth, btnHeight);
        b->setCursor(Qt::PointingHandCursor);
        b->setStyleSheet(SIDE_BTN_STYLE);
    }

    auto *buttonsLayout = new QVBoxLayout;
    buttonsLayout->setContentsMargins(0, 0, 0, 0);
    buttonsLayout->setSpacing(10);
    buttonsLayout->addWidget(m_btnStartOver);
    buttonsLayout->addWidget(m_btnChangeDifficulty);
    buttonsLayout->addWidget(m_myStatusBtn);

    layout->addLayout(buttonsLayout);
    setFixedWidth(150);

    connect(m_btnStartOver, &QPushButton::clicked, this, &MVC_SidePanel::startOverRequested);
    connect(m_btnChangeDifficulty, &QPushButton::clicked, this, &MVC_SidePanel::changeDifficultyRequested);
    connect(m_myStatusBtn, &QPushButton::clicked, this, &MVC_SidePanel::pauseRequested);

    connect(&m_timer, &QTimer::timeout, this, [this]() {
        ++m_elapsedSec;
        int min = m_elapsedSec / 60;
        int sec = m_elapsedSec % 60;
        m_timeLabel->setText(QString("%1:%2")
            .arg(min, 2, 10, QChar('0'))
            .arg(sec, 2, 10, QChar('0')));
    });
}

void MVC_SidePanel::setPauseEnabled(bool enabled)
{
    m_myStatusBtn->setEnabled(enabled);
}

void MVC_SidePanel::setStartOverEnabled(bool enabled)
{
    m_btnStartOver->setEnabled(enabled);
}

void MVC_SidePanel::setPauseButtonText(const QString &text)
{
    m_myStatusBtn->setText(text);
}

void MVC_SidePanel::setStartOverButtonText(const QString& text)
{
    m_btnStartOver->setText(text);
}

void MVC_SidePanel::setChangeDifficultyButtonText(const QString& text)
{
    m_btnChangeDifficulty->setText(text);
}

int MVC_SidePanel::getFinalTime()
{
    return m_elapsedSec;
}

void MVC_SidePanel::startClock()
{
    m_elapsedSec = 0;
    m_timeLabel->setText("00:00");
    m_timer.start(1000);
}

void MVC_SidePanel::pauseClock()
{
    m_timer.stop();
}

void MVC_SidePanel::resumeClock()
{
    if (!m_timer.isActive())
        m_timer.start(1000);
}

void MVC_SidePanel::resetClock()
{
    m_timer.stop();
    m_elapsedSec = 0;
    m_timeLabel->setText("00:00");
}

void MVC_SidePanel::resetFlagCount(int mines)
{
    m_flagCountLabel->setText(QString("0 / %1").arg(mines));
}

void MVC_SidePanel::setFlagCount(int used, int total)
{
    m_flagCountLabel->setText(QString("%1 / %2").arg(used).arg(total));
}
