#include "dbwork.h"
#include "qcoreapplication.h"
#include "qdatetime.h"
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <QMessageBox>

DBWork::DBWork(QObject *parent)
    : QObject{parent}
{
    QString executablePath =  QCoreApplication::applicationDirPath();
    QString dbPath = executablePath + "/../../../DB/FirstDB.db";//  "/../DB/FirstDB.db" if release

    DB_Connect = QSqlDatabase::addDatabase("QSQLITE");
    DB_Connect.setDatabaseName(dbPath);
    if(!DB_Connect.open()){
        QMessageBox::warning(0,"Error",DB_Connect.lastError().text());
        qDebug()<<dbPath;
    }
}

DBWork::~DBWork()
{
    DB_Connect.close();
}

QList<QString> DBWork::loadTable()
{
    QStringList tables = DB_Connect.tables(QSql::Tables);
    return tables;
}

QVector<QStringList> DBWork::loadData(QString quer)
{
        QList<QStringList> resultList;
        QSqlQuery query(DB_Connect);

        if(!query.prepare(quer)) {
            QMessageBox::warning(0, "Ошибка", "Не удалось подготовить запрос: " + query.lastError().text());
            qDebug()<<"Не удалось подготовить запрос: "<<query.lastError().text();
            return resultList;
        }

        if(!query.exec()) {
            QMessageBox::warning(0, "Ошибка", "Не удалось выполнить запрос: " + query.lastError().text());
            qDebug()<<"Не удалось выполнить запрос: "<<query.lastError().text();
            return resultList;
        }

        while(query.next()) {
            QStringList row;
            for(int i = 0; i < query.record().count(); ++i) {
                row.append(query.value(i).toString());
            }
            resultList.append(row);
        }

        if(resultList.isEmpty()) {
            qDebug() << "Запрос не вернул результатов";
        }

        return resultList;
}

void DBWork::addData(QString TaskNAme, QString duraton, QString start, QString Importance,QString nameTable, QString finish)
{
    QSqlQuery query(DB_Connect);

    QString str = QString("INSERT INTO %1 (TaskName, Duration, Start, Importance,Finish) VALUES(:name,:dur,:start,:import,:finish)").arg(nameTable);

    query.prepare(str);
    query.bindValue(":name",TaskNAme);
    query.bindValue(":dur",duraton);
    query.bindValue(":start",start);
    query.bindValue(":import",Importance);
    query.bindValue(":finish",finish);

    if(!query.exec()) {
        QMessageBox::warning(0, "Ошибка", "Не удалось выполнить запрос: " + query.lastError().text());
        qDebug()<<"Не удалось выполнить запрос: "<<query.lastError().text();
        return;
    }
}

void DBWork::renameTable(QString old_name, QString new_name)
{
    QSqlQuery query(DB_Connect);

    QString str = QString("ALTER TABLE %1 RENAME TO %2").arg(old_name)
                      .arg(new_name);

    if(!query.exec(str)) {
        QMessageBox::warning(0, "Ошибка", "Не удалось выполнить запрос: " + query.lastError().text());
        qDebug()<<"Не удалось выполнить запрос: "<<query.lastError().text();
        return;
    }
}

void DBWork::deletTab(QString name)
{
    QSqlQuery query(DB_Connect);

    QString str = QString("DROP TABLE %1").arg(name);

    if(!query.exec(str)) {
        QMessageBox::warning(0, "Ошибка", "Не удалось выполнить запрос: " + query.lastError().text());
        qDebug()<<"Не удалось выполнить запрос: "<<query.lastError().text();
        return;
    }
}

void DBWork::createTable(QString name)
{
    QSqlQuery query(DB_Connect);

    QString str = QString("CREATE TABLE \%1\ ("
                         "\"id\" INTEGER NOT NULL UNIQUE,"
                         "\"TaskName\" TEXT,"
                         "\"Duration\" INTEGER,"
                         "\"Start\" TEXT,"
                         "\"Finish\" TEXT,"
                         "\"Importance\" TEXT,"
                         "PRIMARY KEY (\"id\"));").arg(name);

    if(!query.exec(str)) {
        QMessageBox::warning(0, "Ошибка", "Не удалось выполнить запрос: " + query.lastError().text());
        qDebug()<<"Не удалось выполнить запрос: "<<query.lastError().text();
        return;
    }
    qDebug()<<str;
}

void DBWork::deletRow(QString name, QStringList list)
{
    QSqlQuery query(DB_Connect);
    QString str = QString("DELETE From %1 WHERE TaskName='%2' AND Duration ='%3' AND Start = '%4' "
"AND Finish = '%5' AND Importance = '%6'").arg(name)
        .arg(list.at(0))
        .arg(list.at(1))
        .arg(list.at(2))
        .arg(list.at(3))
        .arg(list.at(4));

    if(!query.exec(str)) {
        QMessageBox::warning(0, "Ошибка", "Не удалось выполнить запрос: " + query.lastError().text());
        qDebug()<<"Не удалось выполнить запрос: "<<query.lastError().text();
        qDebug()<<str;
        return;
    }
}

void DBWork::history(QString path)
{
    QSqlQuery query(DB_Connect);
    QString str = QString("INSERT INTO history (path, dats) VALUES(:path,:dats)");
    query.prepare(str);
    query.bindValue(":path",path);
    query.bindValue(":dats",QDate::currentDate());
    if(!query.exec()) {
        QMessageBox::warning(0, "Ошибка", "Не удалось выполнить запрос: " + query.lastError().text());
        qDebug()<<"Не удалось выполнить запрос: "<<query.lastError().text();
        return;
    }
}

