#ifndef MVC_ABOUTDIALOG_H
#define MVC_ABOUTDIALOG_H

#include <QDialog>

class MVC_AboutDialog : public QDialog {
    Q_OBJECT

public:
    explicit MVC_AboutDialog(QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
};

#endif // MVC_ABOUTDIALOG_H
