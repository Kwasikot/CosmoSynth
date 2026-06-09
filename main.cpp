#include "mainwindow.h"
#include <QApplication>
#include <QTimer>
#include "print.h"

int main(int argc, char *argv[])
{
    QCoreApplication::setAttribute(Qt::AA_UseDesktopOpenGL);
    QApplication a(argc, argv);
    a.addLibraryPath("./plugins");
    MainWindow w;
    w.show();

    if (argc > 1)
        QTimer::singleShot(500, &w, [&w, argv]() { w.playMidiTxtFile(QString::fromLocal8Bit(argv[1])); });

    return a.exec();
}
