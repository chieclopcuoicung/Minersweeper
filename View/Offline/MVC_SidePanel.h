#ifndef MVC_SIDEPANEL_H
#define MVC_SIDEPANEL_H

#include <QWidget>
#include <QTimer>
#include <QLabel>
#include <QPushButton>

class MVC_SidePanel : public QWidget
{
    Q_OBJECT
public:
    explicit MVC_SidePanel(QWidget *parent = nullptr);

    void setPauseEnabled(bool enabled);
    void setStartOverEnabled(bool enabled);
    void setPauseButtonText(const QString &text);
    void setStartOverButtonText(const QString &text);
    void setChangeDifficultyButtonText(const QString &text);

    void startClock();
    void pauseClock();
    void resumeClock();
    void resetClock();

    void setFlagCount(int used, int total);
    void resetFlagCount(int total);
    int getFinalTime();

signals:
    void changeDifficultyRequested();
    void pauseRequested();
    void startOverRequested();

private:
    QPushButton *m_btnStartOver;
    QPushButton *m_btnChangeDifficulty;
    QPushButton *m_myStatusBtn;

    QLabel *m_flagLabel;
    QLabel *m_flagCountLabel;
    QLabel *m_clockIcon;
    QLabel *m_timeLabel;

    QTimer m_timer;
    int m_elapsedSec = 0;
};

#endif // MVC_SIDEPANEL_H
