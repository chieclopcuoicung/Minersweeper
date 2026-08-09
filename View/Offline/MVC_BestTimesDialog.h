#ifndef MVC_BESTTIMESDIALOG_H
#define MVC_BESTTIMESDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <vector>
#include "BestTimeEntry.h"

class MVC_BestTimesDialog : public QDialog
{
    Q_OBJECT
public:
    enum class Mode { View, Entry };

    explicit MVC_BestTimesDialog(QWidget *parent = nullptr);

    void showBestTimes(const std::vector<BestTimeEntry> times);
    void enterWinMode(const BestTimeEntry newEntry);

signals:
    void entryConfirmed(const BestTimeEntry entry);

protected:
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onDoneClicked();

private:
    void centerOnParent();
    void updateUiForMode();

    Mode m_mode = Mode::View;
    QTableWidget *m_table;
    QPushButton *m_actionButton;
    QLabel *m_title;
    int m_entryRow = -1;
};

#endif // MVC_BESTTIMESDIALOG_H
