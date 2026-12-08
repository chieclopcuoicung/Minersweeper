#ifndef MVC_SELECTMODEPANEL_H
#define MVC_SELECTMODEPANEL_H

#include <QWidget>

class MVC_SelectModePanel : public QWidget {
    Q_OBJECT

public:
    explicit MVC_SelectModePanel(QWidget *parent = nullptr);

signals:
    void onlineModeSelected();
    void offlineModeSelected();
};

#endif // MVC_SELECTMODEPANEL_H
