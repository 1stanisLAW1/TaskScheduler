#ifndef TASKLIST_H
#define TASKLIST_H

#include "dbwork.h"
#include "qcombobox.h"
#include "qmessagebox.h"
#include "qplaintextedit.h"
#include <QFontComboBox>
#include <QObject>

class TaskList : public QObject
{
    Q_OBJECT
public:
    explicit TaskList(QObject *parent = nullptr);
    QWidget* compos();
  //  void curIndexComBox(int indx);
    void save();
    void downloadText();
    void txtSettingSize(int);
    void txtSettingFormat(QString);
    void historyShow();

private:
    QTextEdit* txt;
    //QComboBox*comBox;
    QVector<QString> vect;
    QMessageBox* msgBox;
    QComboBox*comBoxSize;
    QFontComboBox*comBoxFormat;
    bool bold = false;
    bool italic= false;
    bool underlined= false;
    bool strikethrough= false;
    DBWork*dbwork;
    QString path;
};

#endif // TASKLIST_H
