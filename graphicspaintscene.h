#ifndef GRAPHICSPAINTSCENE_H
#define GRAPHICSPAINTSCENE_H

#include <QDate>
#include <QObject>

class GraphicsPaintScene : public QObject
{
    Q_OBJECT
public:
    explicit GraphicsPaintScene(QObject *parent = nullptr);
    QList<QString>dateList(QList<QStringList> data);
    QStringList taskNameList(QList<QStringList> data);
    QVector<int> countDays(QList<QStringList> data);
    QVector<QDate>dateStart(QList<QStringList> date);
    QVector<QString>task(QList<QStringList> date);


};

#endif // GRAPHICSPAINTSCENE_H
