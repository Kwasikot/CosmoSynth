#include "mainwindow.h"
#include <QApplication>
#include <QTimer>
#include "print.h"

void myMessageOutput(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    QByteArray localMsg = msg.toLocal8Bit();
    switch (type) {
    case QtDebugMsg:
        fprintf(stdout, "%s\n", localMsg.constData());
        prn("%s\n", localMsg.constData());
        break;
    case QtInfoMsg:
        fprintf(stderr, "Info: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        break;
    case QtWarningMsg:
        fprintf(stderr, "Warning: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        break;
    case QtCriticalMsg:
        fprintf(stderr, "Critical: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        break;
    case QtFatalMsg:
        fprintf(stderr, "Fatal: %s (%s:%u, %s)\n", localMsg.constData(), context.file, context.line, context.function);
        abort();
    }
}

int main(int argc, char *argv[])
{
    qApp->addLibraryPath("./plugins");
    QApplication a(argc, argv);
   // QtMessageHandler prev = qInstallMessageHandler(myMessageOutput);
    MainWindow w;
    w.show();

    if (argc > 1)
        QTimer::singleShot(500, &w, [&w, argv]() { w.playMidiTxtFile(QString::fromLocal8Bit(argv[1])); });

    return a.exec();
}
