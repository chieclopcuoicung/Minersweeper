#ifndef MVC_MINEVIEWMANAGER_H
#define MVC_MINEVIEWMANAGER_H

#include <QMainWindow>
#include <QPoint>
#include <vector>

class QStackedWidget;
class MVC_TitleBar;
class MVC_SelectModePanel;
class MVC_BoardGameContainer;
class MVC_OfflineSelectPanel;
class MVC_BattleRaceRoomPanel;
class MVC_MineBoardGame;
class MVC_SidePanel;
class MVC_BestTimesDialog;
struct BestTimeEntry;
class MVC_MineViewManager : public QMainWindow {
    Q_OBJECT

public:
    explicit MVC_MineViewManager(QWidget *parent = nullptr);

    MVC_MineViewManager* self();
    MVC_TitleBar *titleBar() const { return m_titleBar; }
    MVC_OfflineSelectPanel *offlineSelectPanel() const { return m_offlineSelectPanel; }
    MVC_BoardGameContainer *boardScreen() const { return m_boardScreen; }
    MVC_BattleRaceRoomPanel *battleRaceRoomPanel() const { return m_battleRaceRoom; }

    void showSelectMode();
    void showOfflineSelect();
    void showBoardScreen();
    void showBattleRaceRoom();
    void setBoardSize(int size);
    void clearFixedSize();

    MVC_MineBoardGame *mineBoard() const;
    MVC_SidePanel *sidePanel() const;
    MVC_BestTimesDialog *bestTimesDialog() const;
    void showBestTimesRequested(std::vector<BestTimeEntry> entries);
    void showWinMode(const BestTimeEntry entry);

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

signals:
    void onlineModeSelected();
    void offlineModeSelected();
    void loginRequested(const QString &username, const QString &password);
    void registerRequested(const QString &nickname, const QString &username, const QString &password);
    void registerClicked();
    void registerBackClicked();

private slots:
    void onMinimize();
    void onMaximize();
    void onClose();

private:
    MVC_TitleBar *m_titleBar;
    QStackedWidget *m_stackedWidget;
    MVC_SelectModePanel *m_selectModePanel;
    MVC_BoardGameContainer* m_boardScreen;
    MVC_OfflineSelectPanel* m_offlineSelectPanel;
    MVC_BattleRaceRoomPanel* m_battleRaceRoom;

    QPoint dragPosition;
    bool dragging = false;
};

#endif // MVC_MINEVIEWMANAGER_H
