#ifndef MVC_BOARDGAMECONTAINER_H
#define MVC_BOARDGAMECONTAINER_H

#include <QWidget>
#include <vector>

class MVC_MineBoardGame;
class MVC_SidePanel;
class MVC_BestTimesDialog;
struct BestTimeEntry;

class MVC_BoardGameContainer : public QWidget
{
    Q_OBJECT
public:
    explicit MVC_BoardGameContainer(QWidget *parent = nullptr);
    void setBoardSize(int size);
    MVC_MineBoardGame* mineBoard() const;
    MVC_SidePanel* sidePanel() const;
    MVC_BestTimesDialog* bestTimesDialog() const;
    void showBestTimesRequested(std::vector<BestTimeEntry> entries);
    void showWinMode(const BestTimeEntry entry);

signals:
    void changeDifficultyRequested();
    void bestTimeEntryConfirmed(const BestTimeEntry entry);

private:
    MVC_MineBoardGame *m_board;
    MVC_SidePanel *m_side;
    MVC_BestTimesDialog *m_bestTimesDialog;
};

#endif // MVC_BOARDGAMECONTAINER_H
