#include "MVC_SelectModePanel.h"
#include <QHBoxLayout>
#include <QPushButton>

MVC_SelectModePanel::MVC_SelectModePanel(QWidget *parent)
    : QWidget(parent)
{
    setStyleSheet("background-color: #f5f5f5;");

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(8);

    // Offline mode button
    QPushButton *offlineBtn = new QPushButton("SINGLE");
    offlineBtn->setFixedSize(180, 180);
    offlineBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #ffffff;"
        "  border: 1.5px solid #999999;"
        "  border-radius: 8px;"
        "  font-size: 18px;"
        "  font-weight: bold;"
        "  color: #333333;"
        "}"
        "QPushButton:hover {"
        "  background-color: #e8e8e8;"
        "}"
    );
    layout->addWidget(offlineBtn);

    // Online mode button
    QPushButton *onlineBtn = new QPushButton("PVE");
    onlineBtn->setFixedSize(180, 180);
    onlineBtn->setStyleSheet(
        "QPushButton {"
        "  background-color: #ffffff;"
        "  border: 1.5px solid #999999;"
        "  border-radius: 8px;"
        "  font-size: 18px;"
        "  font-weight: bold;"
        "  color: #333333;"
        "}"
        "QPushButton:hover {"
        "  background-color: #e8e8e8;"
        "}"
    );
    layout->addWidget(onlineBtn);

    connect(offlineBtn, &QPushButton::clicked, this, &MVC_SelectModePanel::offlineModeSelected);
    connect(onlineBtn, &QPushButton::clicked, this, &MVC_SelectModePanel::onlineModeSelected);
}
