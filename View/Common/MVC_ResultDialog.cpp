#include "MVC_ResultDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QPaintEvent>
#include <QShowEvent>
#include <QTimer>

MVC_ResultDialog::MVC_ResultDialog(ResultType type, const QString &message, QWidget *parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    setFixedSize(200, 200);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(12);

    mainLayout->addStretch();

    // Icon
    QLabel *iconLabel = new QLabel();
    iconLabel->setFixedSize(64, 64);
    iconLabel->setAlignment(Qt::AlignCenter);
    QString iconPath;
    if (type == Success) iconPath = ":/icons/success.png";
    else if (type == Sad) iconPath = ":/icons/sad.png";
    else iconPath = ":/icons/error.png";
    iconLabel->setPixmap(QPixmap(iconPath).scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    iconLabel->setStyleSheet("background: transparent;");

    QHBoxLayout *iconLayout = new QHBoxLayout();
    iconLayout->addStretch();
    iconLayout->addWidget(iconLabel);
    iconLayout->addStretch();
    mainLayout->addLayout(iconLayout);

    mainLayout->addSpacing(8);

    // Message
    QLabel *msgLabel = new QLabel(message);
    msgLabel->setAlignment(Qt::AlignCenter);
    msgLabel->setWordWrap(true);
    QString color;
    if (type == Success) color = "#2e7d32";
    else if (type == Sad) color = "#555555";
    else color = "#c62828";
    msgLabel->setStyleSheet(QString("color: %1; font-size: 13px; font-weight: bold; background: transparent;").arg(color));
    mainLayout->addWidget(msgLabel);

    mainLayout->addStretch();

    // OK button
    QPushButton *okBtn = new QPushButton("OK");
    okBtn->setFixedHeight(36);
    okBtn->setCursor(Qt::PointingHandCursor);
    okBtn->setStyleSheet(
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

    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(okBtn);
    btnLayout->addStretch();
    mainLayout->addLayout(btnLayout);

    connect(okBtn, &QPushButton::clicked, this, [this]() {
        hide();
        emit dialogClosed();
    });
}

void MVC_ResultDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (parentWidget()) {
        int x = parentWidget()->geometry().x() + (parentWidget()->geometry().width() - width()) / 2;
        int y = parentWidget()->geometry().y() + (parentWidget()->geometry().height() - height()) / 2;
        move(x, y);
    }
}

void MVC_ResultDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QColor("#f5f5f5"));
    painter.setPen(QPen(QColor("#cccccc"), 1));
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 16, 16);
}
