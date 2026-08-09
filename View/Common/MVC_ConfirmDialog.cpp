#include "MVC_ConfirmDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QPaintEvent>
#include <QShowEvent>

MVC_ConfirmDialog::MVC_ConfirmDialog(const QString &message, const QString &warningText,
                                     QWidget *parent,
                                     const QString &noText, const QString &yesText)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    setFixedSize(380, 220);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 24, 24, 24);
    mainLayout->setSpacing(8);

    // Icon
    auto *iconLabel = new QLabel();
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setPixmap(
        QPixmap(":/icons/question.png").scaled(48, 48, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    iconLabel->setStyleSheet("background: transparent;");
    mainLayout->addWidget(iconLabel);
    mainLayout->addSpacing(8);

    // Question text
    QLabel *msgLabel = new QLabel(message);
    msgLabel->setAlignment(Qt::AlignCenter);
    msgLabel->setWordWrap(true);
    msgLabel->setStyleSheet(
        "color: #333333; font-size: 14px; font-weight: bold; background: transparent;");
    mainLayout->addWidget(msgLabel);

    // Warning text
    mainLayout->addSpacing(4);
    auto *warningLabel = new QLabel(warningText);
    warningLabel->setAlignment(Qt::AlignCenter);
    warningLabel->setWordWrap(true);
    warningLabel->setStyleSheet(
        "color: #999999; font-size: 13px; font-style: italic; background: transparent;");
    mainLayout->addWidget(warningLabel);

    mainLayout->addStretch();

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(8);

    QPushButton *noBtn = new QPushButton(noText);
    noBtn->setFixedHeight(36);
    noBtn->setCursor(Qt::PointingHandCursor);
    noBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #ffffff;"
        "  color: #333333;"
        "  border: 1.5px solid #999999;"
        "  border-radius: 8px;"
        "  font-size: 13px;"
        "  font-weight: bold;"
        "  padding: 0 12px;"
        "}"
        "QPushButton:hover { background-color: #f0f0f0; }"
        "QPushButton:pressed { background-color: #e0e0e0; }"
    );
    btnLayout->addWidget(noBtn);

    QPushButton *yesBtn = new QPushButton(yesText);
    yesBtn->setFixedHeight(36);
    yesBtn->setCursor(Qt::PointingHandCursor);
    yesBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #333333;"
        "  color: #ffffff;"
        "  border: none;"
        "  border-radius: 8px;"
        "  font-size: 13px;"
        "  font-weight: bold;"
        "  padding: 0 12px;"
        "}"
        "QPushButton:hover { background-color: #444444; }"
        "QPushButton:pressed { background-color: #222222; }"
    );
    btnLayout->addWidget(yesBtn);

    mainLayout->addLayout(btnLayout);

    connect(noBtn, &QPushButton::clicked, this, [this]() {
        hide();
        emit cancelled();
        deleteLater();
    });
    connect(yesBtn, &QPushButton::clicked, this, [this]() {
        hide();
        emit confirmed();
        deleteLater();
    });
}

void MVC_ConfirmDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (parentWidget()) {
        int x = parentWidget()->geometry().x() + (parentWidget()->geometry().width() - width()) / 2;
        int y = parentWidget()->geometry().y() + (parentWidget()->geometry().height() - height()) / 2;
        move(x, y);
    }
}

void MVC_ConfirmDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QColor("#f5f5f5"));
    painter.setPen(QPen(QColor("#cccccc"), 1));
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 16, 16);
}
