#ifndef MVC_BATTLERESULTDIALOG_H
#define MVC_BATTLERESULTDIALOG_H

#include <QDialog>

class MVC_BattleResultDialog : public QDialog
{
    Q_OBJECT
public:
    struct Stats {
        bool isWin;
        QString time;
        int mineHits;
        int correctFlags;
        int myProgress;
        int enemyProgress;
        QString enemyName;
    };

    explicit MVC_BattleResultDialog(const Stats &stats, QWidget *parent = nullptr);

signals:
    void okClicked();

protected:
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
};

#endif // MVC_BATTLERESULTDIALOG_H
