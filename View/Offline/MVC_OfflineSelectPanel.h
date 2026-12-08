#ifndef MVC_OFFLINESELECTPANEL_H
#define MVC_OFFLINESELECTPANEL_H

#include <QWidget>
#include <QVector>

class QPushButton;
class QButtonGroup;

class MVC_OfflineSelectPanel : public QWidget {
    Q_OBJECT

public:
    explicit MVC_OfflineSelectPanel(QWidget *parent = nullptr);

    int selectedRows() const;
    int selectedCols() const;
    int selectedMines() const;

signals:
    void playGameConfirmed(int rows, int cols, int mines);
    void backRequested();

private:
    void onCustomButtonClicked();

    QButtonGroup *m_sizeGroup;
    QPushButton *m_customBtn;

    struct SizeOption {
        int rows;
        int cols;
        int mines;
    };
    QVector<SizeOption> m_sizeOptions;

    int m_customRows = 0;
    int m_customCols = 0;
    int m_customMines = 0;
};

#endif // MVC_OFFLINESELECTPANEL_H
