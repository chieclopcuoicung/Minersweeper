#ifndef MVC_CREATEROOMDIALOG_H
#define MVC_CREATEROOMDIALOG_H

#include <QDialog>
#include "BLK_DefineCommon.h"

class QPushButton;
class QLabel;
class QButtonGroup;

class MVC_CreateRoomDialog : public QDialog {
    Q_OBJECT

public:
    explicit MVC_CreateRoomDialog(const QString &opponentName, bool isOnline = true, QWidget *parent = nullptr);

    APIE_GameMode selectedMode() const;
    APIE_BotDifficulty selectedDifficulty() const;
    QString opponentName() const { return m_opponentName; }
    int selectedRows() const;
    int selectedCols() const;
    int selectedMines() const;

    void setReadOnly(bool readOnly);
    void updateSelection(APIE_GameMode mode, int rows, int cols, int mines);

signals:
    void createRoomConfirmed(APIE_GameMode mode, int rows, int cols, int mines);
    void playGameConfirmed(int rows, int cols, int mines);
    void selectionChanged(APIE_GameMode mode, int rows, int cols, int mines);
    void dialogClosed();
    void leaveRoomRequested();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QPushButton* createOptionButton(const QString &text, const QString &subText = "");
    void onCustomButtonClicked();

    QString m_opponentName;
    bool m_isOnline;
    QButtonGroup *m_modeGroup;
    QButtonGroup *m_sizeGroup;
    QPushButton *m_customBtn;
    QPushButton *m_closeBtn;
    QPushButton *m_cancelBtn;
    QPushButton *m_createBtn;
    QWidget *m_btnContainer;
    QWidget *m_modeContainer;
    QWidget *m_difficultyContainer;
    QButtonGroup *m_difficultyGroup;
    QLabel *m_readOnlyLabel;

    struct SizeOption {
        int rows;
        int cols;
        int mines;
    };
    QVector<SizeOption> m_sizeOptions;

    int m_customRows = 0;
    int m_customCols = 0;
    int m_customMines = 0;
    bool m_readOnly = false;
};

#endif // MVC_CREATEROOMDIALOG_H
