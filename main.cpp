#include <QApplication>
#include <QStyleFactory>
#include <QFont>
#include "MVC_MineViewManager.h"
#include "MCC_MineController.h"


int main(int argc, char *argv[]) {

    qputenv("QT_SCALE_FACTOR", "1");

    QApplication app(argc, argv);
    app.setStyle(QStyleFactory::create("Fusion"));
    app.setFont(QFont("Ubuntu", 10));

    MVC_MineViewManager window;
    MCC_MineController::initInstance(&window);

    QObject::connect(&app, &QCoreApplication::aboutToQuit, []() {
        MCC_MineController::deleteInstance();
    });

    window.show();
    return app.exec();
}
