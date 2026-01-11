#include "graphicspaintscene.h"
#include "qdebug.h"

GraphicsPaintScene::GraphicsPaintScene(QObject *parent)
    : QObject{parent}
{}

QList<QString> GraphicsPaintScene::dateList(QList<QStringList> data)
{
    QList<QDate>dats;
    QList<QString>datsString;
    //список дат от мин до макс
    QStringList dateStart, dateFinish;
    for (int i = 0; i < data.size(); i++) {
        QStringList s = data.at(i);
        if (s.size() >= 4) {
            dateStart.append(s.at(2));
            dateFinish.append(s.at(3));
        }
    }

    QList<QDate> datStart, datFinish;
    for (int i = 0; i < dateStart.size(); i++) {
        QDate dMin = QDate::fromString(dateStart.at(i), "dd.MM.yyyy");
        QDate dMax = QDate::fromString(dateFinish.at(i), "dd.MM.yyyy");
        if (dMin.isValid() && dMax.isValid()) {
            datStart.append(dMin);
            datFinish.append(dMax);
        }
    }
    if (datStart.isEmpty() || datFinish.isEmpty()) {
        qDebug() << "Нет валидных дат для обработки!";
        return datsString;
    }

    // min и max даты
    QDate minDat = datStart.at(0);
    QDate maxDat = datFinish.at(0);
    for (int a = 0; a < datStart.size(); a++) {
        if (minDat > datStart.at(a)) minDat = datStart.at(a);
        if (maxDat < datFinish.at(a)) maxDat = datFinish.at(a);
    }

    QDate current = minDat;
    while (current <= maxDat) {
        dats.append(current);
        current = current.addDays(1);
    }
    for(int i = 0;i<dats.size();i++){
        datsString.append(dats.at(i).toString("dd.MM.yyyy"));
    }

    return datsString;
}

QStringList GraphicsPaintScene::taskNameList(QVector<QStringList> data)
{
    // список задач
    //qDebug()<<"----------------------------------------------------------------";
    QStringList d;
    for(int i = 0;i<data.size();i++){
        QStringList strList = data.at(i);
        d.append(strList.at(0));
    }
    // for(const QString &str:d){
    //     qDebug()<<str;
    // }
    return d;
}

QVector<int> GraphicsPaintScene::countDays(QList<QStringList> data)
{
    QDate start;
    QDate finish;
    QVector<int>dats;
    for(int i = 0; i <data.size();i++){
        int count = 0;
        QStringList noConst = data.at(i);
        start = QDate::fromString(noConst.at(2),"dd.MM.yyyy");
        finish = QDate::fromString(noConst.at(3),"dd.MM.yyyy");
        for(int a = 0;start<finish;a++){
            start = start.addDays(1);
            count++;
        }
        dats.append(count);
       // qDebug()<<"Count "<<count;
    }
    return dats;

}

QVector<QDate> GraphicsPaintScene::dateStart(QList<QStringList> date)
{
    QVector<QDate>dats;
    for(int i = 0; i <date.size();i++){
        QStringList noConst = date.at(i);
        QDate start = QDate::fromString(noConst.at(2),"dd.MM.yyyy");
        dats.append(start);
    }
    return dats;
}

QVector<QString> GraphicsPaintScene::task(QList<QStringList> date)
{
    QVector<QString> task;
    for(int i = 0;i<date.size();i++){
        QStringList strList = date.at(i);
        task.append(strList.at(4));
    }
        return task;
}
