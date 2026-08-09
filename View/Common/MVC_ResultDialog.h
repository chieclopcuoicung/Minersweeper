#ifndef MVC_RESULTDIALOG_H
#define MVC_RESULTDIALOG_H

#include <QDialog>

class QLabel;

class MVC_ResultDialog : public QDialog {
    Q_OBJECT

public:
    enum ResultType {
        Success,
        Error,
        Sad
    };

    explicit MVC_ResultDialog(ResultType type, const QString &message, QWidget *parent = nullptr);

signals:
    void dialogClosed();

protected:
    void showEvent(QShowEvent *event) override;
    void paintEvent(QPaintEvent *event) override;
};

#endif // MVC_RESULTDIALOG_H
