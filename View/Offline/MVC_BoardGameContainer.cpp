#include "MVC_BoardGameContainer.h"
#include "MVC_MineBoardGame.h"
#include "MVC_SidePanel.h"
#include "MVC_BestTimesDialog.h"
#include "BestTimeEntry.h"
#include <QHBoxLayout>
#include <QMetaObject>
#include <QThread>

MVC_BoardGameContainer::MVC_BoardGameContainer(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(5, 5, 5, 5);
    mainLayout->setSpacing(5);

    m_board = new MVC_MineBoardGame(this);
    m_side = new MVC_SidePanel(this);
    m_bestTimesDialog = new MVC_BestTimesDialog(this);

    connect(m_side, &MVC_SidePanel::changeDifficultyRequested,
            this, &MVC_BoardGameContainer::changeDifficultyRequested);

    mainLayout->addWidget(m_board, 1);
    mainLayout->addWidget(m_side, 0);
}

void MVC_BoardGameContainer::setBoardSize(int size)
{
    m_board->setBoardSize(size);
}

MVC_MineBoardGame* MVC_BoardGameContainer::mineBoard() const
{
    return m_board;
}

MVC_SidePanel* MVC_BoardGameContainer::sidePanel() const
{
    return m_side;
}

MVC_BestTimesDialog* MVC_BoardGameContainer::bestTimesDialog() const
{
    return m_bestTimesDialog;
}

void MVC_BoardGameContainer::showBestTimesRequested(std::vector<BestTimeEntry> entries)
{
    if (QThread::currentThread() != thread()) {
        QMetaObject::invokeMethod(this,
            [this, entries]() { showBestTimesRequested(entries); },
            Qt::QueuedConnection);
        return;
    }

    if (!m_bestTimesDialog)
        return;

    delete m_bestTimesDialog;
    m_bestTimesDialog = new MVC_BestTimesDialog(this);
    connect(m_bestTimesDialog, &MVC_BestTimesDialog::entryConfirmed,
            this, &MVC_BoardGameContainer::bestTimeEntryConfirmed);
    m_bestTimesDialog->showBestTimes(entries);
    m_bestTimesDialog->exec();
}

void MVC_BoardGameContainer::showWinMode(const BestTimeEntry entry)
{
    if (QThread::currentThread() != thread()) {
        QMetaObject::invokeMethod(this,
            [this, entry]() { showWinMode(entry); },
            Qt::QueuedConnection);
        return;
    }

    if (!m_bestTimesDialog)
        return;

    delete m_bestTimesDialog;
    m_bestTimesDialog = new MVC_BestTimesDialog(this);
    connect(m_bestTimesDialog, &MVC_BestTimesDialog::entryConfirmed,
            this, &MVC_BoardGameContainer::bestTimeEntryConfirmed);
    m_bestTimesDialog->enterWinMode(entry);
    m_bestTimesDialog->exec();
}
