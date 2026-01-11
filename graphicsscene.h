#ifndef GRAPHICSSCENE_H
#define GRAPHICSSCENE_H

#include "dbwork.h"
#include "qgraphicsscene.h"
#include <QObject>

class GraphicsScene
{
public:
    explicit GraphicsScene(QObject *parent = nullptr);
    ~GraphicsScene();
    void grapghicsItem(QList<QStringList>list);
    // void taskName();
    void print();
    QGraphicsScene *scensFunc(QStringList nameTask,QList<QString> dat, QVector<int>, QVector<QDate>,QVector<QString>task);
    void minStart();
    void maxFinish();
private:
    QStringList task;
    QStringList dateStart;
    QStringList dateFinish;
};

#endif // GRAPHICSSCENE_H
