#ifndef MVC_MINEBOARDGAME_H
#define MVC_MINEBOARDGAME_H

#include <QWidget>
#include <QVector>
#include <QGridLayout>
#include <QPushButton>
#include <vector>
#include <utility>

class MVC_MineBoardGame : public QWidget
{
    Q_OBJECT
public:
    explicit MVC_MineBoardGame(QWidget *parent = nullptr);
    void setBoardSize(int size);
    void rebuildBoard();
    void openCell(int row, int col, int value);
    void resetBoard();
    void revealMine(int row, int col, bool flagMineTriggered);
    void showPausedOverlay(bool show);
    void setFlag(int row, int col, bool flagged);
    void setInteractive(bool interactive);
    void highlightStartCell(int row, int col);
    void lockBoard();
    void unlockBoard();
    void closeCell(int row, int col);
    void playMinePenaltyAnimation(int centerRow, int centerCol, const std::vector<std::pair<int,int>> &cellsToClose);
    void showMineHint(int row, int col);
    void clearMineHints();
    bool isDebugMineVisible() const { return m_debugMineVisible; }
    void setDebugMineVisible(bool visible) { m_debugMineVisible = visible; }
    bool isFirstClickDone() const { return m_firstClickDone; }
    void setFirstClickDone(bool done) { m_firstClickDone = done; }

signals:
    void cellClicked(int row, int col);
    void cellRightClicked(int row, int col);

private:
    void updateCellFont();
    bool inBounds(int r, int c) const;

    QVector<QVector<QPushButton*>> m_buttons;
    QGridLayout *m_grid = nullptr;
    QWidget *m_pauseOverlay = nullptr;
    QWidget *m_lockOverlay = nullptr;
    int m_boardSize = 0;
    int m_buttonCellSize = 0;
    bool m_firstClickDone = false;
    bool m_debugMineVisible = false;
};

#endif // MVC_MINEBOARDGAME_H
