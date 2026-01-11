#ifndef SETTING_H
#define SETTING_H

#include "qboxlayout.h"
#include <QObject>

class Setting : public QObject
{
    Q_OBJECT
public:
    explicit Setting(QObject *parent = nullptr);
    QWidget* compos();
    QVBoxLayout*generalLayout();
    QVBoxLayout*taskLayout();
    QVBoxLayout*noteLayout();


signals:
};

#endif // SETTING_H
