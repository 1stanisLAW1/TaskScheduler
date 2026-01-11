#include "regd.h"
#include "ui_regd.h"

regD::regD(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::regD)
{
    ui->setupUi(this);
}

regD::~regD()
{
    delete ui;
}
