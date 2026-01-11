#include "loginmain.h"
#include "mainwindow.h"
#include "qgroupbox.h"
#include "regd.h"
#include "ui_loginmain.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>

LoginMain::LoginMain(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginMain)
{
    ui->setupUi(this);


    QGroupBox *gb = new QGroupBox(this);
    setCentralWidget(gb);
    gb->setTitle("Login");
    gb->setAlignment(Qt::AlignHCenter);
    gb->setStyleSheet("QGroupBox { font-size: 24px; }");
    gb->setFixedSize(300, 200);
    QVBoxLayout* vBox = new QVBoxLayout;
    gb->setLayout(vBox);
    QLabel* lbLogin = new QLabel;
    lbLogin->setText("Login");
    lbLogin->setStyleSheet("QLabel { font-size: 18px; }");
    QLabel* lbPassword = new QLabel;
    lbPassword->setText("Password");
    lbPassword->setStyleSheet("QLabel { font-size: 18px; }");
    editLogin = new QLineEdit;
    editLogin->setStyleSheet("QLineEdit { font-size: 18px; }");
    editPass = new QLineEdit;
    editPass->setStyleSheet("QLineEdit { font-size: 18px; }");
    QPushButton* btn = new QPushButton;
    QPushButton* reg = new QPushButton;
    QHBoxLayout* hBox = new QHBoxLayout;
    btn->setText("Login");
    reg->setText("Registration");
    vBox->addWidget(lbLogin);
    vBox->addWidget(editLogin);
    vBox->addWidget(lbPassword);
    vBox->addWidget(editPass);
    vBox->addLayout(hBox);
    hBox->addWidget(btn);
    hBox->addWidget(reg);
    connect(btn,&QPushButton::clicked,this,&LoginMain::loginEnter);
    connect(reg,&QPushButton::clicked,this,&LoginMain::regist);
}

LoginMain::~LoginMain()
{
    delete ui;
}

void LoginMain::loginEnter()
{
    mw.show();
    this->hide();
}

void LoginMain::regist()
{
    regD r;
    r.show();
    this->hide();
    r.exec();
}
