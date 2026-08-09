#include "MVC_MineBoardGame.h"
#include "MVC_CellButton.h"
#include <QIcon>
#include <QPixmap>
#include <QLabel>
#include <QVBoxLayout>
#include <QStyle>
#include <QTimer>
#include <cstdlib>

namespace {

QIcon makeColorPreservedIcon(const QString &resourcePath)
{
    QIcon icon;
    QPixmap pix(resourcePath);
    icon.addPixmap(pix, QIcon::Normal, QIcon::Off);
    icon.addPixmap(pix, QIcon::Disabled, QIcon::Off);
    return icon;
}

void applyDefaultCellVisual(QPushButton *btn, int buttonCellSize)
{
    btn->setStyleSheet("");
    QFont font = btn->font();
    font.setBold(true);
    font.setPixelSize(qMax(12, static_cast<int>(buttonCellSize * 0.60)));
    btn->setFont(font);
}

const char *BOARD_STYLE = R"(
QPushButton {
    background-color: #c0c0c0;
    border-top: 2px solid #ffffff;
    border-left: 2px solid #ffffff;
    border-bottom: 2px solid #808080;
    border-right: 2px solid #808080;
    font-weight: bold;
}
QPushButton:pressed {
    border-top: 2px solid #808080;
    border-left: 2px solid #808080;
    border-bottom: 2px solid #ffffff;
    border-right: 2px solid #ffffff;
}
QPushButton:disabled {
    border: 1px solid #a0a0a0;
}
QPushButton:disabled[cellValue="0"] { background-color: #F0F0F0; }
QPushButton:disabled[cellValue="1"] { background-color: #D7F7CB; }
QPushButton:disabled[cellValue="2"] { background-color: #F0F7CB; }
QPushButton:disabled[cellValue="3"] { background-color: #F7F0C3; }
QPushButton:disabled[cellValue="4"] { background-color: #F7E7B1; }
QPushButton:disabled[cellValue="5"] { background-color: #F7D89F; }
QPushButton:disabled[cellValue="6"] { background-color: #F7A87F; }
QPushButton:disabled[cellValue="7"] { background-color: #F77070; }
QPushButton:disabled[cellValue="8"] { background-color: #FF3B3B; }
QPushButton:disabled[cellValue="bomb"] { background-color: #787574; }
QPushButton:disabled[cellValue="trig"] { background-color: #ABABAB; }
)";

} // namespace

MVC_MineBoardGame::MVC_MineBoardGame(QWidget *parent)
    : QWidget(parent)
{
    setStyleSheet(BOARD_STYLE);

    m_grid = new QGridLayout(this);
    m_grid->setContentsMargins(0, 0, 0, 0);
    m_grid->setSpacing(1);

    setBoardSize(8);

    m_pauseOverlay = new QWidget(this);
    m_pauseOverlay->hide();
    m_pauseOverlay->setAttribute(Qt::WA_TransparentForMouseEvents, false);
    m_pauseOverlay->setStyleSheet("background-color: #7f7f7f;");

    auto *label = new QLabel("Paused", m_pauseOverlay);
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet(
        "color: white; font-size: 36px; font-weight: bold; letter-spacing: 4px;");

    auto *layout = new QVBoxLayout(m_pauseOverlay);
    layout->addStretch();
    layout->addWidget(label, 0, Qt::AlignCenter);
    layout->addStretch();
}

void MVC_MineBoardGame::setBoardSize(int size)
{
    if (size <= 0)
        return;

    int nextButtonCellSize = 25;
    if (size <= 8)
        nextButtonCellSize = 45;
    else if (size <= 16)
        nextButtonCellSize = 35;
    else
        nextButtonCellSize = 25;

    const bool boardChanged =
        (m_boardSize != size) ||
        (m_buttonCellSize != nextButtonCellSize) ||
        m_buttons.isEmpty();

    if (!boardChanged)
        return;

    m_boardSize = size;
    m_buttonCellSize = nextButtonCellSize;
    rebuildBoard();
}

void MVC_MineBoardGame::rebuildBoard()
{
    setUpdatesEnabled(false);

    while (QLayoutItem *item = m_grid->takeAt(0)) {
        delete item->widget();
        delete item;
    }

    m_buttons.resize(m_boardSize);

    for (int r = 0; r < m_boardSize; ++r) {
        m_buttons[r].resize(m_boardSize);

        for (int c = 0; c < m_boardSize; ++c) {
            auto *btn = new MVC_CellButton(this);
            btn->setFixedSize(m_buttonCellSize, m_buttonCellSize);
            applyDefaultCellVisual(btn, m_buttonCellSize);
            btn->setProperty("cellValue", QVariant());
            btn->setFlagged(false);

            connect(btn, &MVC_CellButton::leftClicked, this, [this, r, c]() {
                emit cellClicked(r, c);
            });
            connect(btn, &MVC_CellButton::rightClicked, this, [this, r, c]() {
                emit cellRightClicked(r, c);
            });

            m_grid->addWidget(btn, r, c);
            m_buttons[r][c] = btn;
        }
    }

    const int spacing = m_grid->spacing();
    const QMargins margins = m_grid->contentsMargins();
    const int boardPixel = (m_buttonCellSize * m_boardSize)
                         + (spacing * (m_boardSize - 1));

    setFixedSize(boardPixel + margins.left() + margins.right(),
                 boardPixel + margins.top() + margins.bottom());
    updateGeometry();
    setUpdatesEnabled(true);
}

void MVC_MineBoardGame::openCell(int row, int col, int value)
{
    if (row < 0 || row >= m_boardSize || col < 0 || col >= m_boardSize)
        return;

    QPushButton *btn = m_buttons[row][col];

    auto *cell = qobject_cast<MVC_CellButton*>(btn);
    if (cell && cell->isFlagged())
        return;

    btn->setEnabled(false);
    btn->setIcon(QIcon());
    btn->setStyleSheet("");
    btn->setProperty("cellValue", value);

    if (value > 0) {
        btn->setText(QString::number(value));
        QFont font = btn->font();
        font.setBold(true);
        font.setPixelSize(m_buttonCellSize * 0.60);
        btn->setFont(font);
        btn->setStyleSheet("QPushButton { color: #3f4141; }");
    } else {
        btn->setText("");
    }

    btn->style()->unpolish(btn);
    btn->style()->polish(btn);
}

void MVC_MineBoardGame::resetBoard()
{
    m_firstClickDone = false;
    setUpdatesEnabled(false);

    for (int r = 0; r < m_boardSize; ++r) {
        for (int c = 0; c < m_boardSize; ++c) {
            QPushButton *btn = m_buttons[r][c];
            if (!btn)
                continue;

            auto *cell = qobject_cast<MVC_CellButton*>(btn);
            if (cell)
                cell->setFlagged(false);

            btn->setEnabled(true);
            btn->setText("");
            btn->setIcon(QIcon());
            btn->setProperty("cellValue", QVariant());
            applyDefaultCellVisual(btn, m_buttonCellSize);
        }
    }

    setUpdatesEnabled(true);
}

void MVC_MineBoardGame::revealMine(int row, int col, bool flagMineTriggered)
{
    if (row < 0 || row >= m_boardSize || col < 0 || col >= m_boardSize)
        return;

    QPushButton *btn = m_buttons[row][col];
    if (!btn)
        return;

    btn->setEnabled(false);
    const int iconPx = qMax(14, static_cast<int>(m_buttonCellSize * 0.70));
    btn->setIconSize(QSize(iconPx, iconPx));

    if (flagMineTriggered) {
        btn->setIcon(makeColorPreservedIcon(":/icons/collision.png"));
        btn->setText("");
        btn->setProperty("cellValue", "trig");
    } else {
        auto *cell = qobject_cast<MVC_CellButton*>(btn);
        if (cell && cell->isFlagged()) {
            btn->setIcon(makeColorPreservedIcon(":/icons/flag_done.png"));
            btn->setText("");
            btn->setProperty("cellValue", "bomb");
        } else {
            btn->setIcon(makeColorPreservedIcon(":/icons/bomb.png"));
            btn->setText("");
            btn->setProperty("cellValue", "bomb");
        }
    }

    btn->style()->unpolish(btn);
    btn->style()->polish(btn);
}

void MVC_MineBoardGame::showPausedOverlay(bool show)
{
    if (!m_pauseOverlay)
        return;

    m_pauseOverlay->setGeometry(rect());
    m_pauseOverlay->setVisible(show);
    m_pauseOverlay->raise();
}

void MVC_MineBoardGame::setFlag(int row, int col, bool flagged)
{
    if (row < 0 || row >= m_boardSize || col < 0 || col >= m_boardSize)
        return;

    auto *btn = qobject_cast<MVC_CellButton*>(m_buttons[row][col]);
    if (!btn)
        return;

    btn->setFlagged(flagged);
    applyDefaultCellVisual(btn, m_buttonCellSize);

    if (flagged) {
        const int iconPx = qMax(14, static_cast<int>(m_buttonCellSize * 0.70));
        btn->setIcon(makeColorPreservedIcon(":/icons/flag.png"));
        btn->setIconSize(QSize(iconPx, iconPx));
        btn->setText("");
    } else {
        btn->setIcon(QIcon());
        btn->setText("");
    }

    btn->style()->unpolish(btn);
    btn->style()->polish(btn);
}

void MVC_MineBoardGame::setInteractive(bool interactive)
{
    setAttribute(Qt::WA_TransparentForMouseEvents, !interactive);
}

void MVC_MineBoardGame::highlightStartCell(int row, int col)
{
    if (row < 0 || row >= m_boardSize || col < 0 || col >= m_boardSize)
        return;

    QPushButton *btn = m_buttons[row][col];
    if (!btn)
        return;

    btn->setText("X");
    btn->setStyleSheet(
        "color: red; font-size: 18px; font-weight: bold;"
        "background-color: #c0c0c0;"
        "border-top: 2px solid #ffffff;"
        "border-left: 2px solid #ffffff;"
        "border-bottom: 2px solid #808080;"
        "border-right: 2px solid #808080;");
    btn->raise();
}

void MVC_MineBoardGame::lockBoard()
{
    if (!m_lockOverlay) {
        m_lockOverlay = new QWidget(this);
        m_lockOverlay->setStyleSheet("background: transparent;");
    }
    m_lockOverlay->setGeometry(rect());
    m_lockOverlay->raise();
    m_lockOverlay->show();
}

void MVC_MineBoardGame::unlockBoard()
{
    if (m_lockOverlay)
        m_lockOverlay->hide();
}

void MVC_MineBoardGame::closeCell(int row, int col)
{
    if (row < 0 || row >= m_boardSize || col < 0 || col >= m_boardSize)
        return;

    QPushButton *btn = m_buttons[row][col];
    if (!btn)
        return;

    auto *cell = qobject_cast<MVC_CellButton*>(btn);
    if (cell)
        cell->setFlagged(false);

    btn->setEnabled(true);
    btn->setText("");
    btn->setIcon(QIcon());
    btn->setStyleSheet("");
    btn->setProperty("cellValue", QVariant());
    applyDefaultCellVisual(btn, m_buttonCellSize);
}

void MVC_MineBoardGame::playMinePenaltyAnimation(int centerRow, int centerCol, const std::vector<std::pair<int,int>> &cellsToClose)
{
    static const char *RED_STYLE =
        "background-color: #ff4444;"
        "border-top: 2px solid #ff8888;"
        "border-left: 2px solid #ff8888;"
        "border-bottom: 2px solid #aa0000;"
        "border-right: 2px solid #aa0000;";

    // Categorize cells by distance from center
    std::vector<std::pair<int,int>> ring0; // center
    std::vector<std::pair<int,int>> ring1; // 3x3 border
    std::vector<std::pair<int,int>> ring2; // 5x5 border

    for (const auto &p : cellsToClose) {
        int dr = std::abs(p.first - centerRow);
        int dc = std::abs(p.second - centerCol);
        int dist = std::max(dr, dc);
        if (dist == 0)
            ring0.push_back(p);
        else if (dist == 1)
            ring1.push_back(p);
        else
            ring2.push_back(p);
    }

    auto highlightRing = [this](const std::vector<std::pair<int,int>> &ring, const char *style) {
        for (const auto &p : ring) {
            if (inBounds(p.first, p.second) && m_buttons[p.first][p.second]) {
                m_buttons[p.first][p.second]->setText("");
                m_buttons[p.first][p.second]->setIcon(QIcon());
                m_buttons[p.first][p.second]->setStyleSheet(style);
            }
        }
    };

    auto closeRing = [this](const std::vector<std::pair<int,int>> &ring) {
        for (const auto &p : ring)
            closeCell(p.first, p.second);
    };

    int delay = 100;

    // Board already locked from ROOM_HIT_MINE handler

    // Step 0: center already showing bomb (from revealMine), turn it red
    highlightRing(ring0, RED_STYLE);

    // Step 1: ring1 goes red, ring0 closes
    const char* redStyle = RED_STYLE;
    QTimer::singleShot(delay, this, [this, ring0, ring1, highlightRing, closeRing, redStyle]() {
        closeRing(ring0);
        highlightRing(ring1, redStyle);
    });

    // Step 2: ring2 goes red, ring1 closes
    QTimer::singleShot(delay * 2, this, [this, ring1, ring2, highlightRing, closeRing, redStyle]() {
        closeRing(ring1);
        highlightRing(ring2, redStyle);
    });

    // Step 3: ring2 closes, unlock board
    QTimer::singleShot(delay * 3, this, [this, ring2, closeRing]() {
        closeRing(ring2);
        unlockBoard();
    });
}

void MVC_MineBoardGame::showMineHint(int row, int col)
{
    if (!inBounds(row, col) || !m_buttons[row][col])
        return;

    QPushButton *btn = m_buttons[row][col];
    if (btn->isEnabled()) {
        btn->setStyleSheet(
            "background-color: rgba(255, 0, 0, 80);"
            "border-top: 2px solid #ffffff;"
            "border-left: 2px solid #ffffff;"
            "border-bottom: 2px solid #808080;"
            "border-right: 2px solid #808080;");
    }
}

void MVC_MineBoardGame::clearMineHints()
{
    m_debugMineVisible = false;
    for (int r = 0; r < m_boardSize; ++r) {
        for (int c = 0; c < m_boardSize; ++c) {
            QPushButton *btn = m_buttons[r][c];
            if (btn && btn->isEnabled())
                applyDefaultCellVisual(btn, m_buttonCellSize);
        }
    }
}

bool MVC_MineBoardGame::inBounds(int r, int c) const
{
    return r >= 0 && r < m_boardSize && c >= 0 && c < m_boardSize;
}
