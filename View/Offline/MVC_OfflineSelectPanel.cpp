#include "MVC_OfflineSelectPanel.h"
#include "MVC_CustomSizeDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>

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

#define SIZE_CUSTOM_LABEL  "?"
#define SIZE_CUSTOM_DESC   "Custom"

static QPushButton* createOptionButton(const QString &text, const QString &subText = "")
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

MVC_OfflineSelectPanel::MVC_OfflineSelectPanel(QWidget *parent)
    : QWidget(parent)
{
    m_sizeOptions = {
        {SIZE_SMALL_ROWS, SIZE_SMALL_COLS, SIZE_SMALL_MINES},
        {SIZE_MEDIUM_ROWS, SIZE_MEDIUM_COLS, SIZE_MEDIUM_MINES},
        {SIZE_LARGE_ROWS, SIZE_LARGE_COLS, SIZE_LARGE_MINES}
    };

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(40, 12, 40, 12);
    mainLayout->setSpacing(0);

    mainLayout->addStretch();

    // Title
    auto *titleLabel = new QLabel("Select Size & Mines");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "color: #333333; font-size: 18px; font-weight: bold; background: transparent;");
    mainLayout->addWidget(titleLabel);
    mainLayout->addSpacing(16);

    // Size buttons
    auto *sizeLayout = new QHBoxLayout();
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

    m_customBtn = createOptionButton(SIZE_CUSTOM_LABEL, SIZE_CUSTOM_DESC);
    m_customBtn->setCheckable(true);
    sizeLayout->addWidget(m_customBtn);
    m_sizeGroup->addButton(m_customBtn, 3);
    connect(m_customBtn, &QPushButton::clicked, this, &MVC_OfflineSelectPanel::onCustomButtonClicked);

    connect(m_sizeGroup, QOverload<int>::of(&QButtonGroup::buttonClicked), this, [this](int id) {
        if (id != 3) {
            m_customBtn->setText(QString("%1\n%2").arg(SIZE_CUSTOM_LABEL, SIZE_CUSTOM_DESC));
            m_customRows = 0;
            m_customCols = 0;
            m_customMines = 0;
        }
    });

    m_sizeGroup->button(0)->setChecked(true);
    mainLayout->addLayout(sizeLayout);
    mainLayout->addSpacing(20);

    // Buttons
    auto *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(12);

    auto *backBtn = new QPushButton("Back");
    backBtn->setFixedHeight(40);
    backBtn->setCursor(Qt::PointingHandCursor);
    backBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #ffffff; color: #333333;"
        "  border: 1.5px solid #999999; border-radius: 8px;"
        "  font-size: 14px; font-weight: bold; padding: 0 24px;"
        "}"
        "QPushButton:hover { background-color: #f0f0f0; }"
        "QPushButton:pressed { background-color: #e0e0e0; }");
    btnLayout->addWidget(backBtn);

    auto *playBtn = new QPushButton("Play Game");
    playBtn->setFixedHeight(40);
    playBtn->setCursor(Qt::PointingHandCursor);
    playBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #333333; color: #ffffff;"
        "  border: none; border-radius: 8px;"
        "  font-size: 14px; font-weight: bold; padding: 0 24px;"
        "}"
        "QPushButton:hover { background-color: #444444; }"
        "QPushButton:pressed { background-color: #222222; }");
    btnLayout->addWidget(playBtn);

    mainLayout->addLayout(btnLayout);
    mainLayout->addStretch();

    connect(backBtn, &QPushButton::clicked, this, &MVC_OfflineSelectPanel::backRequested);
    connect(playBtn, &QPushButton::clicked, this, [this]() {
        emit playGameConfirmed(selectedRows(), selectedCols(), selectedMines());
    });
}

int MVC_OfflineSelectPanel::selectedRows() const
{
    int id = m_sizeGroup->checkedId();
    if (id == 3)
        return (m_customRows > 0) ? m_customRows : SIZE_SMALL_ROWS;
    if (id >= 0 && id < m_sizeOptions.size())
        return m_sizeOptions[id].rows;
    return SIZE_SMALL_ROWS;
}

int MVC_OfflineSelectPanel::selectedCols() const
{
    int id = m_sizeGroup->checkedId();
    if (id == 3)
        return (m_customCols > 0) ? m_customCols : SIZE_SMALL_COLS;
    if (id >= 0 && id < m_sizeOptions.size())
        return m_sizeOptions[id].cols;
    return SIZE_SMALL_COLS;
}

int MVC_OfflineSelectPanel::selectedMines() const
{
    int id = m_sizeGroup->checkedId();
    if (id == 3)
        return (m_customMines > 0) ? m_customMines : SIZE_SMALL_MINES;
    if (id >= 0 && id < m_sizeOptions.size())
        return m_sizeOptions[id].mines;
    return SIZE_SMALL_MINES;
}

void MVC_OfflineSelectPanel::onCustomButtonClicked()
{
    auto *dialog = new MVC_CustomSizeDialog(this);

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
    });

    connect(dialog, &QDialog::rejected, this, [this]() {
        if (m_customRows <= 0)
            m_sizeGroup->button(0)->setChecked(true);
    });

    dialog->show();
}
