#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "dbwork.h"
#include "graphicspaintscene.h"
#include "setting.h"
#include "tasklist.h"
#include <GraphicsScene.h>
#include <QMainWindow>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void addNewTab();
    void renameCurrentTab();
    void remove();
    void addTask();
    void loadTables(const QString &tableName);
    void update();

private:
    Ui::MainWindow *ui;
    QTabWidget* tbWidget;
    QTabWidget* tbWidget_2;
    DBWork* dbw;
    QTimer*timer;
    GraphicsPaintScene* gPaintScene;
    QStringList nameTask;
    QList<QString> dat;
    GraphicsScene*gScene;
    QGraphicsScene*scene;
    TaskList* tskList;
    Setting*set;

};

#endif // MAINWINDOW_H
