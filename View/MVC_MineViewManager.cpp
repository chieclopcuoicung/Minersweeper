#include "MVC_MineViewManager.h"
#include "MVC_TitleBar.h"
#include "MVC_SelectModePanel.h"
#include "MVC_BoardGameContainer.h"
#include "MVC_OfflineSelectPanel.h"
#include "MVC_BattleRaceRoomPanel.h"
#include "MVC_MineBoardGame.h"
#include "MVC_SidePanel.h"
#include "MVC_BestTimesDialog.h"
#include "BestTimeEntry.h"
#include <QVBoxLayout>
#include <QStackedWidget>
#include <QMouseEvent>
#include <QApplication>
#include <QDesktopWidget>

MVC_MineViewManager::MVC_MineViewManager(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowFlags(Qt::FramelessWindowHint);
    resize(384, 236);
    setMinimumSize(0, 0);

    // Center on screen
    QDesktopWidget *desktop = QApplication::desktop();
    QRect screenGeometry = desktop->availableGeometry(this);
    move((screenGeometry.width() - width()) / 2,
         (screenGeometry.height() - height()) / 2);

    QWidget *centralWidget = new QWidget(this);
    centralWidget->setStyleSheet("background-color: #f5f5f5;");
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // Title bar
    m_titleBar = new MVC_TitleBar(this);
    mainLayout->addWidget(m_titleBar);

    // Stacked widget for panels
    m_stackedWidget         = new QStackedWidget(this);

    m_selectModePanel       = new MVC_SelectModePanel(this);
    m_offlineSelectPanel    = new MVC_OfflineSelectPanel(this);
    m_boardScreen           = new MVC_BoardGameContainer(this);
    m_battleRaceRoom        = new MVC_BattleRaceRoomPanel(this);

    m_stackedWidget->addWidget(m_selectModePanel);    // index 0
    m_stackedWidget->addWidget(m_offlineSelectPanel); // index 1
    m_stackedWidget->addWidget(m_boardScreen);        // index 2
    m_stackedWidget->addWidget(m_battleRaceRoom);     // index 3

    m_stackedWidget->setCurrentIndex(0);
    mainLayout->addWidget(m_stackedWidget, 1);
    setFixedSize(384, 236);

    // Connect title bar signals
    connect(m_titleBar, &MVC_TitleBar::minimizeClicked, this, &MVC_MineViewManager::onMinimize);
    connect(m_titleBar, &MVC_TitleBar::maximizeClicked, this, &MVC_MineViewManager::onMaximize);
    connect(m_titleBar, &MVC_TitleBar::closeClicked, this, &MVC_MineViewManager::onClose);

    // Forward panel signals
    connect(m_selectModePanel, &MVC_SelectModePanel::onlineModeSelected,
            this, &MVC_MineViewManager::onlineModeSelected);
    connect(m_selectModePanel, &MVC_SelectModePanel::offlineModeSelected,
            this, &MVC_MineViewManager::offlineModeSelected);
}

MVC_MineViewManager* MVC_MineViewManager::self()
{
    return this;
}

void MVC_MineViewManager::showSelectMode()
{
    m_stackedWidget->setCurrentWidget(m_selectModePanel);
    setMinimumSize(0, 0);
    resize(384, 236);
    setFixedSize(384, 236);
}

void MVC_MineViewManager::showOfflineSelect()
{
    m_stackedWidget->setCurrentWidget(m_offlineSelectPanel);
    setMinimumSize(0, 0);
    resize(480, 220);
    setFixedSize(480, 220);
}

void MVC_MineViewManager::showBoardScreen()
{
    setMinimumSize(0, 0);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    m_stackedWidget->setCurrentWidget(m_boardScreen);
    m_boardScreen->adjustSize();
    QSize pageSize = m_boardScreen->sizeHint();
    QSize winSize(pageSize.width(), pageSize.height() + m_titleBar->height());
    setFixedSize(winSize);
}

void MVC_MineViewManager::showBattleRaceRoom()
{
    setMinimumSize(0, 0);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    m_stackedWidget->setCurrentWidget(m_battleRaceRoom);
    m_battleRaceRoom->adjustSize();
    QSize pageSize = m_battleRaceRoom->sizeHint();
    QSize winSize(pageSize.width(), pageSize.height() + m_titleBar->height());
    setFixedSize(winSize);
}

void MVC_MineViewManager::setBoardSize(int size)
{
    m_boardScreen->setBoardSize(size);
}

void MVC_MineViewManager::clearFixedSize()
{
    setMinimumSize(0, 0);
    setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
}

MVC_MineBoardGame* MVC_MineViewManager::mineBoard() const
{
    return m_boardScreen->mineBoard();
}

MVC_SidePanel* MVC_MineViewManager::sidePanel() const
{
    return m_boardScreen->sidePanel();
}

MVC_BestTimesDialog* MVC_MineViewManager::bestTimesDialog() const
{
    return m_boardScreen->bestTimesDialog();
}

void MVC_MineViewManager::showBestTimesRequested(std::vector<BestTimeEntry> entries)
{
    m_boardScreen->showBestTimesRequested(entries);
}

void MVC_MineViewManager::showWinMode(const BestTimeEntry entry)
{
    m_boardScreen->showWinMode(entry);
}


void MVC_MineViewManager::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && event->y() <= 40) {
        dragging = true;
        dragPosition = event->globalPos() - frameGeometry().topLeft();
        event->accept();
    }
}

void MVC_MineViewManager::mouseMoveEvent(QMouseEvent *event)
{
    if (dragging && (event->buttons() & Qt::LeftButton)) {
        move(event->globalPos() - dragPosition);
        event->accept();
    }
}

void MVC_MineViewManager::mouseReleaseEvent(QMouseEvent *event)
{
    dragging = false;
    QMainWindow::mouseReleaseEvent(event);
}

void MVC_MineViewManager::onMinimize()
{
    showMinimized();
}

void MVC_MineViewManager::onMaximize()
{
    // if (isMaximized()) {
    //     showNormal();
    // } else {
    //     showMaximized();
    // }
}

void MVC_MineViewManager::onClose()
{
    close();
}
