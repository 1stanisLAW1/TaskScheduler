#include "loginmain.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    LoginMain w;
    w.resize(300,200);
    w.show();
    return a.exec();
}
