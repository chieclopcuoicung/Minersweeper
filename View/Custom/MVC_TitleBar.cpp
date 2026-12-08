#include "MVC_TitleBar.h"
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMenu>
#include <QGraphicsDropShadowEffect>
#include <QEvent>

MVC_TitleBar::MVC_TitleBar(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_StyledBackground, true);
    setFixedHeight(40);
    setStyleSheet(
        "QWidget { background-color: #f0f0f0; }"
        "QPushButton { border: none; padding: 8px; }"
        "QPushButton:hover { background-color: #d9d9d9; }"
    );

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(4, 0, 4, 0);
    layout->setSpacing(0);

    // Left side: menu + settings
    menuBtn = new QPushButton();
    menuBtn->setIcon(QIcon(":/icons/menu.png"));
    menuBtn->setIconSize(QSize(20, 20));
    menuBtn->setFixedSize(36, 36);
    menuBtn->setStyleSheet(
        "QPushButton { border: none; padding: 8px; border-radius: 6px; }"
        "QPushButton:hover { background-color: #d9d9d9; }"
    );

    // Drop shadow effect on hover
    QGraphicsDropShadowEffect *shadowEffect = new QGraphicsDropShadowEffect(menuBtn);
    shadowEffect->setBlurRadius(12);
    shadowEffect->setColor(QColor(0, 0, 0, 60));
    shadowEffect->setOffset(0, 2);
    shadowEffect->setEnabled(false);
    menuBtn->setGraphicsEffect(shadowEffect);
    menuBtn->installEventFilter(this);
    m_menuShadow = shadowEffect;

    QMenu *menu = new QMenu(this);
    menu->setStyleSheet(
        "QMenu { background-color: #ffffff; border: 1px solid #cccccc; border-radius: 1px; padding: 4px 0px; }"
        "QMenu::item { padding: 8px 24px; font-size: 13px; }"
        "QMenu::item:selected { background-color: #e0e0e0; }"
    );

    QAction *aboutAction = menu->addAction("About");
    connect(aboutAction, &QAction::triggered, this, &MVC_TitleBar::aboutClicked);
    
    menu->addSeparator();
    
    QAction *logoutAction = menu->addAction("Logout");
    logoutAction->setVisible(false);
    m_logoutAction = logoutAction;
    connect(logoutAction, &QAction::triggered, this, &MVC_TitleBar::logoutClicked);
    connect(menuBtn, &QPushButton::clicked, this, [this, menu]() {
        menu->exec(menuBtn->mapToGlobal(QPoint(0, menuBtn->height())));
    });

    settingsBtn = new QPushButton();
    settingsBtn->setIcon(QIcon(":/icons/settings.png"));
    settingsBtn->setIconSize(QSize(20, 20));
    settingsBtn->setFixedSize(36, 36);

    QMenu *settingsMenu = new QMenu(this);
    settingsMenu->setStyleSheet(
        "QMenu { background-color: #ffffff; border: 1px solid #cccccc; border-radius: 1px; padding: 4px 0px; }"
        "QMenu::item { padding: 8px 24px; font-size: 13px; }"
        "QMenu::item:selected { background-color: #e0e0e0; }"
    );

#ifdef QT_DEBUG
    QAction *debugAction = settingsMenu->addAction("Debug Mine");
    connect(debugAction, &QAction::triggered, this, &MVC_TitleBar::debugMineClicked);
#endif
    connect(settingsBtn, &QPushButton::clicked, this, [this, settingsMenu]() {
        settingsMenu->exec(settingsBtn->mapToGlobal(QPoint(0, settingsBtn->height())));
    });

    layout->addWidget(menuBtn);
    layout->addWidget(settingsBtn);

    // Center: title
    layout->addStretch(1);

    titleLabel = new QLabel("Minersweeper");
    titleLabel->setStyleSheet("color: #333333; font-size: 14px; font-weight: bold;");
    titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(titleLabel);

    layout->addStretch(1);

    // Right side: minimize + maximize + close
    minimizeBtn = new QPushButton();
    minimizeBtn->setIcon(QIcon(":/icons/minimize.png"));
    minimizeBtn->setIconSize(QSize(20, 20));
    minimizeBtn->setFixedSize(36, 36);

    maximizeBtn = new QPushButton();
    maximizeBtn->setIcon(QIcon(":/icons/fullscreen.png"));
    maximizeBtn->setIconSize(QSize(20, 20));
    maximizeBtn->setFixedSize(36, 36);

    closeBtn = new QPushButton();
    closeBtn->setIcon(QIcon(":/icons/close.png"));
    closeBtn->setIconSize(QSize(20, 20));
    closeBtn->setFixedSize(36, 36);
    closeBtn->setStyleSheet(
        "QPushButton:hover { background-color: #e81123; }"
    );

    layout->addWidget(minimizeBtn);
    layout->addWidget(maximizeBtn);
    layout->addWidget(closeBtn);

    connect(minimizeBtn, &QPushButton::clicked, this, &MVC_TitleBar::minimizeClicked);
    connect(maximizeBtn, &QPushButton::clicked, this, &MVC_TitleBar::maximizeClicked);
    connect(closeBtn, &QPushButton::clicked, this, &MVC_TitleBar::closeClicked);
}

void MVC_TitleBar::setTitle(const QString &title)
{
    titleLabel->setText(title);
}

void MVC_TitleBar::setLogoutVisible(bool visible)
{
    m_logoutAction->setVisible(visible);
}

bool MVC_TitleBar::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == menuBtn) {
        if (event->type() == QEvent::Enter) {
            m_menuShadow->setEnabled(true);
        } else if (event->type() == QEvent::Leave) {
            m_menuShadow->setEnabled(false);
        }
    }
    return QWidget::eventFilter(obj, event);
}
