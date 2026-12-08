#include "MVC_CustomSizeDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QPushButton>
#include <QPainter>
#include <QPaintEvent>

// --- Constraints ---
#define CUSTOM_SIZE_MIN   5
#define CUSTOM_SIZE_MAX   40
#define CUSTOM_SIZE_DEFAULT 8

// --- UI Strings ---
#define STR_CUSTOM_TITLE      "Custom Game"
#define STR_SIZE_LABEL        "Width && Height"
#define STR_MINES_LABEL       "Number of mines"
#define STR_BTN_APPLY         "Apply"
#define STR_BTN_CANCEL        "Cancel"

MVC_CustomSizeDialog::MVC_CustomSizeDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    setFixedSize(340, 395);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 4, 8, 28);
    mainLayout->setSpacing(0);

    // Close button at top-right
    QHBoxLayout *topLayout = new QHBoxLayout();
    topLayout->setContentsMargins(0, 0, 0, 0);
    topLayout->addStretch();
    QPushButton *closeBtn = new QPushButton();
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

    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);

    // Content
    QVBoxLayout *contentLayout = new QVBoxLayout();
    contentLayout->setContentsMargins(28, 0, 28, 0);
    contentLayout->setSpacing(0);

    // Title
    QLabel *titleLabel = new QLabel(STR_CUSTOM_TITLE);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "color: #333333; font-size: 18px; font-weight: bold; background: transparent;"
    );
    contentLayout->addWidget(titleLabel);
    contentLayout->addSpacing(24);

    // --- Form ---
    static const char *SPINBOX_STYLE =
        "QSpinBox {"
        "  background-color: #f5f5f5;"
        "  border: 1.5px solid #999999;"
        "  border-radius: 6px;"
        "  padding: 4px 8px;"
        "  font-size: 14px;"
        "  color: #333333;"
        "}"
        "QSpinBox:focus { border-color: #666666; }"
        "QSpinBox::up-button, QSpinBox::down-button {"
        "  width: 20px;"
        "  border: none;"
        "}";

    static const char *LABEL_STYLE = "color: #333333; font-size: 13px; font-weight: bold; background: transparent;";
    static const char *HINT_STYLE = "color: #999999; font-size: 11px; background: transparent; padding-left: 2px;";

    // --- Width & Height ---
    QLabel *sizeLabel = new QLabel(STR_SIZE_LABEL);
    sizeLabel->setStyleSheet(LABEL_STYLE);
    contentLayout->addWidget(sizeLabel);
    contentLayout->addSpacing(6);

    m_sizeSpin = new QSpinBox();
    m_sizeSpin->setRange(CUSTOM_SIZE_MIN, CUSTOM_SIZE_MAX);
    m_sizeSpin->setValue(CUSTOM_SIZE_DEFAULT);
    m_sizeSpin->setFixedHeight(36);
    m_sizeSpin->setStyleSheet(SPINBOX_STYLE);
    contentLayout->addWidget(m_sizeSpin);
    contentLayout->addSpacing(6);

    m_sizeHintLabel = new QLabel();
    m_sizeHintLabel->setStyleSheet(HINT_STYLE);
    contentLayout->addWidget(m_sizeHintLabel);
    contentLayout->addSpacing(16);

    // --- Number of mines ---
    QLabel *mineLabel = new QLabel(STR_MINES_LABEL);
    mineLabel->setStyleSheet(LABEL_STYLE);
    contentLayout->addWidget(mineLabel);
    contentLayout->addSpacing(6);

    m_mineSpin = new QSpinBox();
    m_mineSpin->setFixedHeight(36);
    m_mineSpin->setStyleSheet(SPINBOX_STYLE);
    contentLayout->addWidget(m_mineSpin);
    contentLayout->addSpacing(6);

    m_mineHintLabel = new QLabel();
    m_mineHintLabel->setStyleSheet(HINT_STYLE);
    contentLayout->addWidget(m_mineHintLabel);
    contentLayout->addSpacing(16);

    // --- Buttons ---
    QPushButton *playBtn = new QPushButton(STR_BTN_APPLY);
    playBtn->setFixedHeight(40);
    playBtn->setCursor(Qt::PointingHandCursor);
    playBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #333333;"
        "  color: #ffffff;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 14px;"
        "  font-weight: bold;"
        "}"
        "QPushButton:hover { background-color: #444444; }"
        "QPushButton:pressed { background-color: #222222; }"
    );
    contentLayout->addWidget(playBtn);
    contentLayout->addSpacing(12);

    QPushButton *cancelBtn = new QPushButton(STR_BTN_CANCEL);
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
        "}"
        "QPushButton:hover { background-color: #f0f0f0; }"
        "QPushButton:pressed { background-color: #e0e0e0; }"
    );
    contentLayout->addWidget(cancelBtn);

    mainLayout->addLayout(contentLayout);

    // Connections
    connect(m_sizeSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &MVC_CustomSizeDialog::onSizeChanged);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(playBtn, &QPushButton::clicked, this, [this]() {
        emit customSizeConfirmed(boardSize(), mineCount());
        accept();
    });

    // Initialize hints
    onSizeChanged(m_sizeSpin->value());
}

int MVC_CustomSizeDialog::boardSize() const
{
    return m_sizeSpin->value();
}

int MVC_CustomSizeDialog::mineCount() const
{
    return m_mineSpin->value();
}

void MVC_CustomSizeDialog::setSizeValue(int size)
{
    m_sizeSpin->setValue(size);
}

void MVC_CustomSizeDialog::setMineValue(int mines)
{
    m_mineSpin->setValue(mines);
}

void MVC_CustomSizeDialog::onSizeChanged(int size)
{
    m_sizeHintLabel->setText(
        QString("Allowed: %1 ~ %2 size.").arg(CUSTOM_SIZE_MIN).arg(CUSTOM_SIZE_MAX));

    int maxMine = (size * size - 1) - ((size + size) * 2);
    int minMine = 10;

    if (size <= 8)
        minMine = 10;
    else if (size <= 16)
        minMine = 40;
    else
        minMine = 80;

    m_mineSpin->setRange(minMine, maxMine);

    if (m_mineSpin->value() < minMine)
        m_mineSpin->setValue(minMine);

    m_mineHintLabel->setText(
        QString("Allowed: %1 ~ %2 mines.").arg(minMine).arg(maxMine));
}

void MVC_CustomSizeDialog::paintEvent(QPaintEvent *event)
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
