#include "setting.h"
#include "qboxlayout.h"
#include "qpushbutton.h"

#include <QWidget>
#include <QTabWidget>

Setting::Setting(QObject *parent)
    : QObject{parent}
{}

QWidget *Setting::compos()
{
    QWidget* mainWidget = new QWidget();
    QHBoxLayout* hBox = new QHBoxLayout();
    QTabWidget* tabWidget = new QTabWidget();

    mainWidget->setLayout(hBox);
    hBox->addWidget(tabWidget);
    tabWidget->addTab(new QWidget,"Общее");
    tabWidget->addTab(new QWidget,"Заметки");
    tabWidget->addTab(new QWidget,"Блокнот");

    QWidget* genWidget = tabWidget->widget(0);
    QWidget* taskWidget = tabWidget->widget(1);
    QWidget* noteWidget = tabWidget->widget(2);

    QVBoxLayout* vGenLayout = generalLayout();
    genWidget->setLayout(vGenLayout);

    QVBoxLayout* vTaskLayout = new QVBoxLayout();
    taskWidget->setLayout(vTaskLayout);

    QVBoxLayout* vNoteLayout = new QVBoxLayout();
    noteWidget->setLayout(vNoteLayout);



    return mainWidget;
}

QVBoxLayout *Setting::generalLayout()
{
    QVBoxLayout* vGenLayout = new QVBoxLayout();
    QPushButton*btn = new QPushButton("Сохранить");
    vGenLayout->addWidget(btn);
    connect(btn,&QPushButton::clicked,this,[](){
        qDebug()<<"Button clicked";
    });

    return vGenLayout;

}

QVBoxLayout *Setting::taskLayout()
{
    QVBoxLayout* vTaskLayout = new QVBoxLayout();
    QPushButton*btn = new QPushButton("Сохранить");
    vTaskLayout->addWidget(btn);
    connect(btn,&QPushButton::clicked,this,[](){
        qDebug()<<"Button clicked";
    });

    return vTaskLayout;
}

QVBoxLayout* Setting::noteLayout()
{
    QVBoxLayout*vNoteLayout = new QVBoxLayout();
    QPushButton*btn = new QPushButton("Сохранить");
    vNoteLayout->addWidget(btn);
    connect(btn,&QPushButton::clicked,this,[](){
        qDebug()<<"Button clicked";
    });

    return vNoteLayout;
}
