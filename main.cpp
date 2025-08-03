#include "mainwindow.h"
#include <QPaintDevice>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.setMinimumSize(500,500);
    w.setMaximumSize(1920,1080);
    w.show();
    return a.exec();
}
