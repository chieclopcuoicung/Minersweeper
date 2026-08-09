#ifndef MVC_CONFIRMDIALOG_H
#define MVC_CONFIRMDIALOG_H

#include <QDialog>

class MVC_ConfirmDialog : public QDialog {
    Q_OBJECT

public:
    explicit MVC_ConfirmDialog(const QString &message, const QString &warningText,
                               QWidget *parent = nullptr,
                               const QString &noText = "No", const QString &yesText = "Yes");

signals:
    void confirmed();
    void cancelled();

protected:
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
};

#endif // MVC_CONFIRMDIALOG_H
