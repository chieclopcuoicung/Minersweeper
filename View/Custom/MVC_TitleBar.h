#ifndef MVC_TITLEBAR_H
#define MVC_TITLEBAR_H

#include <QWidget>

class QLabel;
class QPushButton;
class QMenu;
class QGraphicsDropShadowEffect;

class MVC_TitleBar : public QWidget {
    Q_OBJECT

public:
    explicit MVC_TitleBar(QWidget *parent = nullptr);

    void setTitle(const QString &title);
    void setLogoutVisible(bool visible);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

signals:
    void minimizeClicked();
    void maximizeClicked();
    void aboutClicked();
    void closeClicked();
    void logoutClicked();
    void debugMineClicked();

private:
    QLabel *titleLabel;
    QPushButton *menuBtn;
    QPushButton *settingsBtn;
    QPushButton *minimizeBtn;
    QPushButton *maximizeBtn;
    QPushButton *closeBtn;
    QGraphicsDropShadowEffect *m_menuShadow;
    QAction *m_logoutAction;
};

#endif // MVC_TITLEBAR_H
