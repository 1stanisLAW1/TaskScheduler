#include "graphicsscene.h"
#include "qdebug.h"

#include <QDate>
#include <qgraphicsitem.h>

GraphicsScene::GraphicsScene(QObject *parent){}

void GraphicsScene::grapghicsItem(QVector<QStringList> list)
{

}

QGraphicsScene *GraphicsScene::scensFunc(QStringList nameTask, QList<QString> dat, QVector<int>countDays, QVector<QDate>datsStart,QVector<QString>task)
{
    QGraphicsScene *scene = new QGraphicsScene();

    int itemWidth = 120;
    int itemHeight = 40;

    QGraphicsLineItem *timeLineX = new QGraphicsLineItem(55, 9, itemWidth * (dat.size()), 5);
    scene->addItem(timeLineX);

    QGraphicsLineItem *LineY = new QGraphicsLineItem(100, 9 - itemHeight * nameTask.size(), 100, 10);
    scene->addItem(LineY);

    if (nameTask.isEmpty() || dat.isEmpty()) {
        return scene;
    }

    QDate firstDate = QDate::fromString(dat.at(0), "dd.MM.yyyy");

    for (int indx = 0; indx < nameTask.size(); indx++) {
        QDate start = datsStart.at(indx);
        int posLineX = firstDate.daysTo(start);

        QGraphicsRectItem* rect = new QGraphicsRectItem(0, 0, itemWidth * countDays.at(indx), itemHeight - 7);
        rect->setPos(120 + posLineX * (itemWidth / 1), -27 - itemHeight * indx);
        if(task.at(indx) == "Важные и срочные"){rect->setBrush(Qt::darkRed);}
        else if(task.at(indx) == "Важные, но несрочные"){rect->setBrush(Qt::yellow);}
        else if(task.at(indx) == "Срочные, но неважные"){rect->setBrush(Qt::darkBlue);}
        else{rect->setBrush(Qt::darkGreen);}

        scene->addItem(rect);

        QGraphicsTextItem *text = new QGraphicsTextItem(nameTask[indx]);
        text->setPos(55, -30 - itemHeight * indx);
        text->setTextWidth(itemWidth - 10);
        scene->addItem(text);

        QGraphicsLineItem *timeLineX = new QGraphicsLineItem(55, -30 - itemHeight * indx, itemWidth * (dat.size()), -30 - itemHeight * indx);
        scene->addItem(timeLineX);
    }

    for (int i = 0; i < dat.size(); ++i) {
        QGraphicsTextItem *dateText = new QGraphicsTextItem(dat[i]);
        dateText->setPos(120 + i * itemWidth, 75);
        dateText->setRotation(270);
        scene->addItem(dateText);
    }

    if(dat.isEmpty()){return scene;}
    QDate currDate = QDate::currentDate();
    int posLine = firstDate.daysTo(currDate);
    if(posLine<0){return scene;}

    QGraphicsLineItem *currentDateLine = new QGraphicsLineItem(120 + posLine * (itemWidth / 1),(9 - itemHeight * nameTask.size()),120 + posLine * (itemWidth / 1),10);
    scene->addItem(currentDateLine);

    QGraphicsTextItem *currText = new QGraphicsTextItem(currDate.toString("dd.MM.yyyy"));
    currText->setPos(120 + posLine * (itemWidth / 1), -12 - itemHeight * nameTask.size());
    scene->addItem(currText);

    return scene;
}
