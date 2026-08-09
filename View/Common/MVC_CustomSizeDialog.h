#ifndef MVC_CUSTOMSIZEDIALOG_H
#define MVC_CUSTOMSIZEDIALOG_H

#include <QDialog>

class QSpinBox;
class QLabel;
class QPushButton;

class MVC_CustomSizeDialog : public QDialog {
    Q_OBJECT

public:
    explicit MVC_CustomSizeDialog(QWidget *parent = nullptr);

    int boardSize() const;
    int mineCount() const;
    void setSizeValue(int size);
    void setMineValue(int mines);

signals:
    void customSizeConfirmed(int size, int mines);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onSizeChanged(int size);

private:
    QSpinBox *m_sizeSpin;
    QSpinBox *m_mineSpin;
    QLabel *m_sizeHintLabel;
    QLabel *m_mineHintLabel;
};

#endif // MVC_CUSTOMSIZEDIALOG_H
