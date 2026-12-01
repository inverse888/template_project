#include <QApplication>

#include "basewindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    BaseWindow window;
    window.show();

    return app.exec();
}
