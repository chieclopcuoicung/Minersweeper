#include "MVC_AboutDialog.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QPaintEvent>
#include <QShowEvent>

MVC_AboutDialog::MVC_AboutDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    setFixedSize(280, 220);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(0);

    // Icon
    auto *iconLabel = new QLabel();
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setPixmap(
        QPixmap(":/icons/info.png").scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    iconLabel->setStyleSheet("background: transparent;");
    mainLayout->addWidget(iconLabel);
    mainLayout->addSpacing(6);

    // Title
    QLabel *titleLabel = new QLabel("Minesweeper");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "color: #333333; font-size: 14px; font-weight: bold; background: transparent;");
    mainLayout->addWidget(titleLabel);

    // Version
    QLabel *versionLabel = new QLabel("Version 1.0.0");
    versionLabel->setAlignment(Qt::AlignCenter);
    versionLabel->setStyleSheet(
        "color: #999999; font-size: 11px; background: transparent;");
    mainLayout->addWidget(versionLabel);

    mainLayout->addSpacing(8);

    // Information
    QLabel *infoLabel = new QLabel(
        "<b>Developed by:</b> HuyNX<br>"
        "<b>Email:</b> ...<br>"
        "<b>Built with:</b> Qt 5, C++17<br>"
        "<b>License:</b> MIT"
    );
    infoLabel->setAlignment(Qt::AlignCenter);
    infoLabel->setWordWrap(true);
    infoLabel->setStyleSheet(
        "color: #555555; font-size: 11px; line-height: 1.6; background: transparent;");
    mainLayout->addWidget(infoLabel);

    mainLayout->addStretch();

    // Close button
    QPushButton *closeBtn = new QPushButton("Close");
    closeBtn->setFixedHeight(32);
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setStyleSheet(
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
    mainLayout->addWidget(closeBtn);

    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
}

void MVC_AboutDialog::showEvent(QShowEvent *event)
{
    QDialog::showEvent(event);
    if (parentWidget()) {
        int x = parentWidget()->geometry().x() + (parentWidget()->geometry().width() - width()) / 2;
        int y = parentWidget()->geometry().y() + (parentWidget()->geometry().height() - height()) / 2;
        move(x, y);
    }
}

void MVC_AboutDialog::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setBrush(QColor("#f5f5f5"));
    painter.setPen(QPen(QColor("#cccccc"), 1));
    painter.drawRoundedRect(rect().adjusted(1, 1, -1, -1), 16, 16);
}
