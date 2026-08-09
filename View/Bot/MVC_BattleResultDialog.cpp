#include "MVC_BattleResultDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QPixmap>
#include <QGraphicsDropShadowEffect>
#include <QShowEvent>

MVC_BattleResultDialog::MVC_BattleResultDialog(const Stats &stats, QWidget *parent)
    : QDialog(parent, Qt::Dialog | Qt::FramelessWindowHint)
{
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_DeleteOnClose);
    setModal(true);
    setFixedWidth(350);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    auto *card = new QWidget(this);
    card->setObjectName("resultCard");
    card->setStyleSheet("#resultCard { background-color: #ffffff; border-radius: 10px; }");

    auto *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(20, 24, 20, 20);
    cardLayout->setSpacing(12);

    // Title
    auto *titleLabel = new QLabel(stats.isWin ? "Congratulations" : "You Lose", card);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #333333;");
    cardLayout->addWidget(titleLabel);

    // Icon
    auto *iconLabel = new QLabel(card);
    iconLabel->setAlignment(Qt::AlignCenter);
    QString iconPath = stats.isWin ? ":/icons/happy.png" : ":/icons/sad.png";
    iconLabel->setPixmap(QPixmap(iconPath).scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    cardLayout->addWidget(iconLabel);

    // Stats
    auto *statsWidget = new QWidget(card);
    auto *statsLayout = new QVBoxLayout(statsWidget);
    statsLayout->setContentsMargins(10, 0, 10, 0);
    statsLayout->setSpacing(6);

    auto addStatRow = [&](const QString &label, const QString &value) {
        auto *row = new QHBoxLayout;
        auto *lbl = new QLabel(label, statsWidget);
        lbl->setStyleSheet("font-size: 13px; color: #666666;");
        auto *val = new QLabel(value, statsWidget);
        val->setStyleSheet("font-size: 13px; font-weight: bold; color: #333333;");
        val->setAlignment(Qt::AlignRight);
        row->addWidget(lbl);
        row->addWidget(val);
        statsLayout->addLayout(row);
    };

    addStatRow("Time:", stats.time);
    addStatRow("Mine Hits:", QString::number(stats.mineHits));
    addStatRow("Correct Flags:", QString::number(stats.correctFlags));
    addStatRow("Progress:", QString("You: %1% vs %2: %3%").arg(stats.myProgress).arg(stats.enemyName).arg(stats.enemyProgress));

    cardLayout->addWidget(statsWidget);

    // OK Button
    auto *btnOk = new QPushButton("OK", card);
    btnOk->setFixedHeight(32);
    btnOk->setCursor(Qt::PointingHandCursor);
    btnOk->setStyleSheet(
        "QPushButton { background-color: #333333; color: #ffffff; border-radius: 6px;"
        "font-size: 13px; font-weight: bold; }"
        "QPushButton:hover { background-color: #555555; }");
    connect(btnOk, &QPushButton::clicked, this, [this]() {
        emit okClicked();
        close();
    });
    cardLayout->addWidget(btnOk);

    mainLayout->addWidget(card);

    // Shadow effect
    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setOffset(0, 4);
    shadow->setColor(QColor(0, 0, 0, 80));
    card->setGraphicsEffect(shadow);
}

void MVC_BattleResultDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (parentWidget()) {
        int x = parentWidget()->geometry().x() + (parentWidget()->geometry().width() - width()) / 2;
        int y = parentWidget()->geometry().y() + (parentWidget()->geometry().height() - height()) / 2;
        move(x, y);
    }
}

void MVC_BattleResultDialog::paintEvent(QPaintEvent *)
{
}
