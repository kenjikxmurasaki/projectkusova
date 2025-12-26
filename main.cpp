#include "window1fnc.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    window1FNC w;
    w.show();
    return a.exec();
}
