// ============================================================
// Social Network V3 - Person 5: GUI
// File: main.cpp - starts the Qt application.
// ============================================================

#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    MainWindow window;
    window.show();
    return app.exec();
}
