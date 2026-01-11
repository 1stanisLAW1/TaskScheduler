#ifndef REGD_H
#define REGD_H

#include <QDialog>

namespace Ui {
class regD;
}

class regD : public QDialog
{
    Q_OBJECT

public:
    explicit regD(QWidget *parent = nullptr);
    ~regD();

private:
    Ui::regD *ui;
};

#endif // REGD_H
