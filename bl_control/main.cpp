#include "interface/maingui.h"

#include <QApplication>

int main(int argc, char *argv[])
{

    QApplication a(argc, argv);
    mainGui w;
    w.show();
    return a.exec();
}
