#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    QApplication::setOrganizationName("testTaskQt");
    QApplication::setApplicationName("showWorkWithXml");
    MainWindow w;
    w.show();

    return a.exec();
}
