#ifndef DBWORK_H
#define DBWORK_H

#include "qsqldatabase.h"
#include <QObject>

class DBWork : public QObject
{
    Q_OBJECT
public:
    explicit DBWork(QObject *parent = nullptr);
    ~DBWork();
public slots:
    QVector<QString>loadTable();
    QVector<QStringList>loadData(QString);
    void addData(QString TaskNAme,QString duraton,QString start,QString Importance,QString nameTable,QString finish);
    void renameTable(QString old_name,QString new_name);
    void deletTab(QString name);
    void createTable(QString name);
    void deletRow(QString name, QStringList list);
    void history(QString);
private:
    QSqlDatabase DB_Connect;

};

#endif // DBWORK_H
