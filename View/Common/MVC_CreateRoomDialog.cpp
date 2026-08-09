#include "MVC_CreateRoomDialog.h"
#include "MVC_CustomSizeDialog.h"
#include "MVC_ConfirmDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QPainter>
#include <QPaintEvent>

// --- Mode Definitions ---
#define MODE_RACE        "Race"
#define MODE_TURN_BASED  "Turn-based"
#define MODE_TERRITORY   "Territory"
#define MODE_VERSUS      "Versus"
#define MODE_DEFAULT     MODE_RACE

// --- Size Definitions ---
#define SIZE_SMALL_ROWS   8
#define SIZE_SMALL_COLS   8
#define SIZE_SMALL_MINES  10
#define SIZE_SMALL_LABEL  "8x8"
#define SIZE_SMALL_DESC   "10 mines"

#define SIZE_MEDIUM_ROWS   16
#define SIZE_MEDIUM_COLS   16
#define SIZE_MEDIUM_MINES  40
#define SIZE_MEDIUM_LABEL  "16x16"
#define SIZE_MEDIUM_DESC   "40 mines"

#define SIZE_LARGE_ROWS   32
#define SIZE_LARGE_COLS   32
#define SIZE_LARGE_MINES  199
#define SIZE_LARGE_LABEL  "32x32"
#define SIZE_LARGE_DESC   "199 mines"

#define SIZE_CUSTOM_ROWS   0
#define SIZE_CUSTOM_COLS   0
#define SIZE_CUSTOM_MINES  0
#define SIZE_CUSTOM_LABEL  "?"
#define SIZE_CUSTOM_DESC   "Custom"

// --- UI Strings ---
#define STR_TITLE_PREFIX   "Create Room vs "
#define STR_MODE_LABEL     "Select Mode"
#define STR_SIZE_LABEL     "Size & Mines"
#define STR_BTN_CANCEL     "Cancel"
#define STR_BTN_CREATE     "Create Room"

MVC_CreateRoomDialog::MVC_CreateRoomDialog(const QString &opponentName, bool isOnline, QWidget *parent)
    : QDialog(parent)
    , m_opponentName(opponentName)
    , m_isOnline(isOnline)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    setFixedSize(480, m_isOnline ? (m_opponentName == "Bot" ? 450 : 340) : 260);

    // Size options: rows x cols, mines
    m_sizeOptions = {
        {SIZE_SMALL_ROWS,  SIZE_SMALL_COLS,  SIZE_SMALL_MINES},
        {SIZE_MEDIUM_ROWS, SIZE_MEDIUM_COLS, SIZE_MEDIUM_MINES},
        {SIZE_LARGE_ROWS,  SIZE_LARGE_COLS,  SIZE_LARGE_MINES}
    };

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 4, 8, 28);
    mainLayout->setSpacing(0);

    // Close button at top-right
    QHBoxLayout *topLayout = new QHBoxLayout();
    topLayout->setContentsMargins(0, 0, 0, 0);
    topLayout->addStretch();
    QPushButton *closeBtn = new QPushButton();
    m_closeBtn = closeBtn;
    closeBtn->setIcon(QIcon(":/icons/cancel.png"));
    closeBtn->setIconSize(QSize(16, 16));
    closeBtn->setFixedSize(28, 28);
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setStyleSheet(
        "QPushButton { background: transparent; border: none; }"
        "QPushButton:hover { background-color: #dddddd; border-radius: 14px; }"
    );
    topLayout->addWidget(closeBtn);
    mainLayout->addLayout(topLayout);

    connect(closeBtn, &QPushButton::clicked, this, [this]() {
        if (!m_isOnline) {
            hide();
            emit dialogClosed();
            return;
        }
        QString msg = m_readOnly
            ? "Are you sure you want to leave the room?"
            : "Are you sure you want to cancel room creation?";
        auto *confirm = new MVC_ConfirmDialog(msg,
            "This action cannot be undone.", this);
        connect(confirm, &MVC_ConfirmDialog::confirmed, this, [this]() {
            hide();
            if (m_readOnly)
                emit leaveRoomRequested();
            else
                emit dialogClosed();
        });
        confirm->show();
    });

    // Content
    QVBoxLayout *contentLayout = new QVBoxLayout();
    contentLayout->setContentsMargins(24, 0, 24, 0);
    contentLayout->setSpacing(0);

    // Title
    QString title = m_isOnline
        ? QString(STR_TITLE_PREFIX "%1").arg(opponentName)
        : QString("Select Mode & Mines");
    QLabel *titleLabel = new QLabel(title);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "color: #333333; font-size: 18px; font-weight: bold; background: transparent;"
    );
    contentLayout->addWidget(titleLabel);
    contentLayout->addSpacing(20);

    // --- Mode selection ---
    m_modeContainer = new QWidget();
    QVBoxLayout *modeContainerLayout = new QVBoxLayout(m_modeContainer);
    modeContainerLayout->setContentsMargins(0, 0, 0, 0);
    modeContainerLayout->setSpacing(0);

    QLabel *modeLabel = new QLabel(STR_MODE_LABEL);
    modeLabel->setStyleSheet("color: #333333; font-size: 13px; font-weight: bold; background: transparent;");
    modeContainerLayout->addWidget(modeLabel);
    modeContainerLayout->addSpacing(8);

    QHBoxLayout *modeLayout = new QHBoxLayout();
    modeLayout->setSpacing(8);
    m_modeGroup = new QButtonGroup(this);
    m_modeGroup->setExclusive(true);

    QStringList modes = {"Race", "Turn-based", "Territory", "Versus"};
    for (int i = 0; i < modes.size(); ++i) {
        QPushButton *btn = createOptionButton(modes[i]);
        modeLayout->addWidget(btn);
        m_modeGroup->addButton(btn, i);
    }
    // Default select first
    m_modeGroup->button(0)->setChecked(true);

    // Emit selectionChanged when mode changes
    connect(m_modeGroup, QOverload<int>::of(&QButtonGroup::buttonClicked), this, [this](int) {
        if (!m_readOnly)
            emit selectionChanged(selectedMode(), selectedRows(), selectedCols(), selectedMines());
    });

    modeContainerLayout->addLayout(modeLayout);
    modeContainerLayout->addSpacing(16);
    contentLayout->addWidget(m_modeContainer);
    if (!m_isOnline)
        m_modeContainer->hide();

    // --- Size & Mines selection ---
    QLabel *sizeLabel = new QLabel(STR_SIZE_LABEL);
    sizeLabel->setStyleSheet("color: #333333; font-size: 13px; font-weight: bold; background: transparent;");
    contentLayout->addWidget(sizeLabel);
    contentLayout->addSpacing(8);

    QHBoxLayout *sizeLayout = new QHBoxLayout();
    sizeLayout->setSpacing(8);
    m_sizeGroup = new QButtonGroup(this);
    m_sizeGroup->setExclusive(true);

    QStringList sizeLabels = {SIZE_SMALL_LABEL, SIZE_MEDIUM_LABEL, SIZE_LARGE_LABEL};
    QStringList mineLabels = {SIZE_SMALL_DESC, SIZE_MEDIUM_DESC, SIZE_LARGE_DESC};
    for (int i = 0; i < sizeLabels.size(); ++i) {
        QPushButton *btn = createOptionButton(sizeLabels[i], mineLabels[i]);
        sizeLayout->addWidget(btn);
        m_sizeGroup->addButton(btn, i);
    }

    // Custom button (checkable, but clicking opens dialog)
    m_customBtn = createOptionButton(SIZE_CUSTOM_LABEL, SIZE_CUSTOM_DESC);
    m_customBtn->setCheckable(true);
    sizeLayout->addWidget(m_customBtn);
    m_sizeGroup->addButton(m_customBtn, 3);
    connect(m_customBtn, &QPushButton::clicked, this, &MVC_CreateRoomDialog::onCustomButtonClicked);

    // Reset custom button text when a preset is selected
    connect(m_sizeGroup, QOverload<int>::of(&QButtonGroup::buttonClicked), this, [this](int id) {
        if (id != 3) {
            m_customBtn->setText(QString("%1\n%2").arg(SIZE_CUSTOM_LABEL, SIZE_CUSTOM_DESC));
            m_customRows = 0;
            m_customCols = 0;
            m_customMines = 0;
            if (!m_readOnly)
                emit selectionChanged(selectedMode(), selectedRows(), selectedCols(), selectedMines());
        }
    });

    // Default select first
    m_sizeGroup->button(0)->setChecked(true);

    contentLayout->addLayout(sizeLayout);

    // --- Difficulty selection (bot only) ---
    m_difficultyContainer = new QWidget();
    QVBoxLayout *diffContainerLayout = new QVBoxLayout(m_difficultyContainer);
    diffContainerLayout->setContentsMargins(0, 16, 0, 0);
    diffContainerLayout->setSpacing(0);

    QLabel *diffLabel = new QLabel("Difficulty");
    diffLabel->setStyleSheet("color: #333333; font-size: 13px; font-weight: bold; background: transparent;");
    diffContainerLayout->addWidget(diffLabel);
    diffContainerLayout->addSpacing(8);

    QHBoxLayout *diffLayout = new QHBoxLayout();
    diffLayout->setSpacing(8);
    m_difficultyGroup = new QButtonGroup(this);
    m_difficultyGroup->setExclusive(true);

    QStringList difficulties = {"Easy", "Medium", "Hard", ""};
    for (int i = 0; i < difficulties.size(); ++i) {
        QPushButton *btn = createOptionButton(difficulties[i]);
        if (i < 3) {
            m_difficultyGroup->addButton(btn, i);
        } else {
            btn->setEnabled(false);
            btn->setCheckable(false);
            btn->setStyleSheet("background: transparent; border: none;");
        }
        diffLayout->addWidget(btn);
    }
    m_difficultyGroup->button(0)->setChecked(true);

    diffContainerLayout->addLayout(diffLayout);
    contentLayout->addWidget(m_difficultyContainer);
    if (m_opponentName != "Bot")
        m_difficultyContainer->hide();

    contentLayout->addSpacing(24);

    // --- Buttons ---
    m_btnContainer = new QWidget();
    QHBoxLayout *btnLayout = new QHBoxLayout(m_btnContainer);
    btnLayout->setContentsMargins(0, 0, 0, 0);
    btnLayout->setSpacing(12);

    QPushButton *cancelBtn = new QPushButton(STR_BTN_CANCEL);
    m_cancelBtn = cancelBtn;
    cancelBtn->setFixedHeight(40);
    cancelBtn->setCursor(Qt::PointingHandCursor);
    cancelBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #ffffff;"
        "  color: #333333;"
        "  border: 1.5px solid #999999;"
        "  border-radius: 8px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  padding: 0 24px;"
        "}"
        "QPushButton:hover { background-color: #f0f0f0; }"
        "QPushButton:pressed { background-color: #e0e0e0; }"
    );
    btnLayout->addWidget(cancelBtn);

    QPushButton *createBtn = new QPushButton(m_isOnline ? STR_BTN_CREATE : "Play Game");
    m_createBtn = createBtn;
    createBtn->setFixedHeight(40);
    createBtn->setCursor(Qt::PointingHandCursor);
    createBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #333333;"
        "  color: #ffffff;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "  padding: 0 24px;"
        "}"
        "QPushButton:hover { background-color: #444444; }"
        "QPushButton:pressed { background-color: #222222; }"
    );
    btnLayout->addWidget(createBtn);

    contentLayout->addWidget(m_btnContainer);

    // Read-only info label (hidden by default)
    m_readOnlyLabel = new QLabel();
    m_readOnlyLabel->setAlignment(Qt::AlignCenter);
    m_readOnlyLabel->setWordWrap(true);
    m_readOnlyLabel->setFixedHeight(40);
    m_readOnlyLabel->setStyleSheet(
        "color: #777777; font-size: 13px; font-style: italic; background: transparent;"
    );
    m_readOnlyLabel->hide();
    contentLayout->addWidget(m_readOnlyLabel);

    mainLayout->addLayout(contentLayout);

    // Connections
    connect(cancelBtn, &QPushButton::clicked, this, [this]() {
        if (!m_isOnline) {
            hide();
            emit dialogClosed();
            return;
        }
        auto *confirm = new MVC_ConfirmDialog(
            "Are you sure you want to cancel room creation?",
            "This action cannot be undone.", this);
        connect(confirm, &MVC_ConfirmDialog::confirmed, this, [this]() {
            hide();
            emit dialogClosed();
        });
        confirm->show();
    });
    connect(createBtn, &QPushButton::clicked, this, [this]() {
        if (m_isOnline)
            emit createRoomConfirmed(selectedMode(), selectedRows(), selectedCols(), selectedMines());
        else
            emit playGameConfirmed(selectedRows(), selectedCols(), selectedMines());
        hide();
    });
}

QPushButton* MVC_CreateRoomDialog::createOptionButton(const QString &text, const QString &subText)
{
    QString label = subText.isEmpty() ? text : QString("%1\n%2").arg(text, subText);
    QPushButton *btn = new QPushButton(label);
    btn->setCheckable(true);
    btn->setFixedSize(96, 56);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(
        "QPushButton {"
        "  background-color: #ffffff;"
        "  color: #333333;"
        "  border: 1.5px solid #999999;"
        "  border-radius: 6px;"
        "  font-size: 12px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #f0f0f0; border-color: #666666; }"
        "QPushButton:checked { background-color: #333333; color: #ffffff; border-color: #333333; }"
    );
    return btn;
}

APIE_GameMode MVC_CreateRoomDialog::selectedMode() const
{
    int id = m_modeGroup->checkedId();
    if (id >= 0 && id < 4)
        return static_cast<APIE_GameMode>(id + 1);
    return GAME_MODE_RACE;
}

APIE_BotDifficulty MVC_CreateRoomDialog::selectedDifficulty() const
{
    int id = m_difficultyGroup->checkedId();
    if (id >= 0 && id < 3)
        return static_cast<APIE_BotDifficulty>(id);
    return BOT_MEDIUM;
}

int MVC_CreateRoomDialog::selectedRows() const
{
    int id = m_sizeGroup->checkedId();
    if (id == 3)  // Custom
        return (m_customRows > 0) ? m_customRows : SIZE_SMALL_ROWS;
    if (id >= 0 && id < m_sizeOptions.size())
        return m_sizeOptions[id].rows;
    return SIZE_SMALL_ROWS;
}

int MVC_CreateRoomDialog::selectedCols() const
{
    int id = m_sizeGroup->checkedId();
    if (id == 3)
        return (m_customCols > 0) ? m_customCols : SIZE_SMALL_COLS;
    if (id >= 0 && id < m_sizeOptions.size())
        return m_sizeOptions[id].cols;
    return SIZE_SMALL_COLS;
}

int MVC_CreateRoomDialog::selectedMines() const
{
    int id = m_sizeGroup->checkedId();
    if (id == 3)
        return (m_customMines > 0) ? m_customMines : SIZE_SMALL_MINES;
    if (id >= 0 && id < m_sizeOptions.size())
        return m_sizeOptions[id].mines;
    return SIZE_SMALL_MINES;
}

void MVC_CreateRoomDialog::onCustomButtonClicked()
{
    MVC_CustomSizeDialog *dialog = new MVC_CustomSizeDialog(this);

    // Pre-fill with existing custom values if any
    if (m_customRows > 0) {
        dialog->setSizeValue(m_customRows);
        dialog->setMineValue(m_customMines);
    }

    connect(dialog, &MVC_CustomSizeDialog::customSizeConfirmed, this, [this](int size, int mines) {
        m_customRows = size;
        m_customCols = size;
        m_customMines = mines;
        m_customBtn->setText(QString("%1x%1\n%2 mines").arg(size).arg(mines));
        m_customBtn->setChecked(true);
        if (!m_readOnly)
            emit selectionChanged(selectedMode(), size, size, mines);
    });

    connect(dialog, &QDialog::rejected, this, [this]() {
        // If no custom values set yet, uncheck and revert to first preset
        if (m_customRows <= 0) {
            m_sizeGroup->button(0)->setChecked(true);
        }
    });

    dialog->show();
}

void MVC_CreateRoomDialog::setReadOnly(bool readOnly)
{
    m_readOnly = readOnly;
    for (auto *btn : m_modeGroup->buttons())
        btn->setEnabled(!readOnly);
    for (auto *btn : m_sizeGroup->buttons())
        btn->setEnabled(!readOnly);
    m_customBtn->setEnabled(!readOnly);
    m_btnContainer->setVisible(!readOnly);

    if (readOnly) {
        m_readOnlyLabel->setText(
            QString("Player %1 is configuring game mode.\nYou can only view!!!").arg(m_opponentName));
        m_readOnlyLabel->show();
    } else {
        m_readOnlyLabel->hide();
    }
}

// Update UI for other player's selection (used in read-only mode)
void MVC_CreateRoomDialog::updateSelection(APIE_GameMode mode, int rows, int cols, int mines)
{
    // Update mode selection
    int modeIdx = static_cast<int>(mode) - 1;
    if (modeIdx >= 0 && m_modeGroup->button(modeIdx))
        m_modeGroup->button(modeIdx)->setChecked(true);

    // Check if it matches a preset
    for (int i = 0; i < m_sizeOptions.size(); ++i) {
        if (m_sizeOptions[i].rows == rows && m_sizeOptions[i].cols == cols && m_sizeOptions[i].mines == mines) {
            m_sizeGroup->button(i)->setChecked(true);
            // Reset custom button text
            m_customBtn->setText(QString("%1\n%2").arg(SIZE_CUSTOM_LABEL, SIZE_CUSTOM_DESC));
            m_customBtn->setChecked(false);
            m_customRows = 0;
            m_customCols = 0;
            m_customMines = 0;
            return;
        }
    }
    // Custom size
    m_customRows = rows;
    m_customCols = cols;
    m_customMines = mines;
    if (m_sizeGroup->checkedButton())
        m_sizeGroup->checkedButton()->setChecked(false);
    m_customBtn->setText(QString("%1x%2\n%3 mines").arg(rows).arg(cols).arg(mines));
    m_customBtn->setChecked(true);
}

void MVC_CreateRoomDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Shadow
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0, 0, 0, 30));
    painter.drawRoundedRect(rect().adjusted(4, 4, 0, 0), 12, 12);

    // Background
    painter.setBrush(QColor("#ffffff"));
    painter.setPen(QPen(QColor("#cccccc"), 1));
    painter.drawRoundedRect(rect().adjusted(0, 0, -4, -4), 12, 12);
}
