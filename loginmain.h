#ifndef LOGINMAIN_H
#define LOGINMAIN_H

#include "mainwindow.h"
#include <QLineEdit>

QT_BEGIN_NAMESPACE
namespace Ui {
class LoginMain;
}
QT_END_NAMESPACE

class LoginMain : public QMainWindow
{
    Q_OBJECT

public:
    LoginMain(QWidget *parent = nullptr);
    ~LoginMain();
private slots:
    void loginEnter();
    void regist();

private:
    Ui::LoginMain *ui;
    QLineEdit* editLogin;
    QLineEdit* editPass;
    MainWindow mw;
};
#endif // LOGINMAIN_H
