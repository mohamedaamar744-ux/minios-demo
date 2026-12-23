#include <QApplication>
#include "Desktop.h"
#include "MainWindow.h"
#include "Theme.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    applyTheme(app);
    MainWindow window;
    window.controller()->loadDemo();       // start with something to show
    window.showMaximized();
    window.desktop()->open("overview");
    return app.exec();
}
