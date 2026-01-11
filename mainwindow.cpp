#include "mainwindow.h"
#include "graphicspaintscene.h"
#include "qboxlayout.h"
#include "qdialog.h"
#include "qlabel.h"
#include "qlineedit.h"
#include "qpushbutton.h"
#include "ui_mainwindow.h"

#include <QComboBox>
#include <QDate>
#include <QGraphicsView>
#include <QMessageBox>
#include <QTableWidget>
#include <QHeaderView>
#include <QTimer>
#include <QGraphicsLineItem>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QWidget* centralWidget = new QWidget(this);
    QGraphicsView* upView = new QGraphicsView;
    QGraphicsView* downView = new QGraphicsView;
    QVBoxLayout* mainLt = new QVBoxLayout;
    centralWidget->setLayout(mainLt);
    setCentralWidget(centralWidget);
    QVBoxLayout* vBox1 = new QVBoxLayout;
    // Установим размеры для view
    upView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    downView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    QHBoxLayout* hBox_1 = new QHBoxLayout(upView->viewport());
    QString  datStr = QDate::currentDate().toString("dd.MM.yyyy");
    QLabel* Date = new QLabel(datStr);
    QLabel*timeLbl = new QLabel(QTime::currentTime().toString("HH:mm"));
    timer = new QTimer(this);
    connect(timer,&QTimer::timeout,this,[timeLbl](){
        QString currentTime = QTime::currentTime().toString("HH:mm");
        timeLbl->setText(currentTime);
    });
    timer->start(1000);

    Date->setFixedSize(60,20);
    timeLbl->setFixedSize(50,20);

    upView->setLayout(hBox_1);
    hBox_1->addWidget(Date);
    hBox_1->addWidget(timeLbl);

    // Установим минимальный и максимальный размер
    upView->setMinimumSize(1510,40);
    upView->setMaximumSize(1510,40);
    downView->setMinimumSize(550,60);
    downView->setMaximumSize(550,60);

    mainLt->addWidget(upView);
    mainLt->addLayout(vBox1);
    tbWidget = new QTabWidget();
    tbWidget->addTab(new QWidget(), "Профиль");
    tbWidget->addTab(new QWidget(), "Задачи");
    tbWidget->addTab(new QWidget(), "Заметки");
    tbWidget->addTab(new QWidget(), "Настройки");
    tbWidget->setTabPosition(QTabWidget::West);
    vBox1->addWidget(tbWidget);

    QWidget* sWidget = tbWidget->widget(1);
    QVBoxLayout* vBox11 = new QVBoxLayout;
    sWidget->setLayout(vBox11);

    tbWidget_2 = new QTabWidget();
    vBox11->addWidget(tbWidget_2);

    QPushButton* btnCreat = new QPushButton("+");
    QPushButton* rename = new QPushButton("Rename");
    QPushButton* removeBtn = new QPushButton("Delet");

    btnCreat->setMinimumSize(150,30);
    btnCreat->setMaximumSize(150,30);
    rename->setMinimumSize(150,30);
    rename->setMaximumSize(150,30);
    removeBtn->setMinimumSize(150,30);
    removeBtn->setMaximumSize(150,30);

    QHBoxLayout* hBox = new QHBoxLayout;
    vBox11->addWidget(downView);
    downView->setLayout(hBox);
    hBox->addWidget(btnCreat);
    hBox->addWidget(rename);
    hBox->addWidget(removeBtn);

    tskList = new TaskList();

    QWidget* taskWidget = tbWidget->widget(2);
    QHBoxLayout* Box2 = new QHBoxLayout;
    QWidget *w = tskList->compos();
    Box2->addWidget(w);
    taskWidget->setLayout(Box2);

    set = new Setting();

    QWidget* settingWidget = tbWidget->widget(3);
    QHBoxLayout* hBox3 = new QHBoxLayout;
    QWidget *mainWidget = set->compos();
    hBox3->addWidget(mainWidget);
    settingWidget->setLayout(hBox3);


    connect(btnCreat,&QPushButton::clicked,this,&MainWindow::addNewTab);
    connect(removeBtn,&QPushButton::clicked,this,&MainWindow::remove);
    connect(rename,&QPushButton::clicked,this,&MainWindow::renameCurrentTab);

    dbw= new DBWork();

    // connect(btn, &QPushButton::clicked, this, [=](){
    //     QWidget *currentTab = tbWidget_2->currentWidget();
    //     if (currentTab) {
    //         QGraphicsView *view = currentTab->findChild<QGraphicsView*>();
    //         if (view) {
    //             printerpdf->saveAllTabScenesToPdf(view);
    //         }
    //     }
    // });

    update();

    gPaintScene = new GraphicsPaintScene();
    gScene = new GraphicsScene();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::addNewTab()
{
    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle("Новая вкладка");
    dialog->setFixedSize(300, 150);

    QVBoxLayout* vBoxDialog = new QVBoxLayout(dialog);

    QLabel* lab = new QLabel("Введите название:");
    QLineEdit* ld = new QLineEdit;
    QPushButton* btn = new QPushButton("OK");

    vBoxDialog->addWidget(lab);
    vBoxDialog->addWidget(ld);
    vBoxDialog->addWidget(btn, 0, Qt::AlignRight);

    ld->setFocus();
    connect(ld, &QLineEdit::returnPressed, btn, &QPushButton::click);
    connect(btn, &QPushButton::clicked, this, [=](){
        if(ld->text().isEmpty()) {
            QMessageBox::warning(this, "Ошибка", "Имя не может быть пустым");
            return;
        }

        QWidget* newTabContent = new QWidget();
        QVBoxLayout* mainLayout = new QVBoxLayout(newTabContent);

        QHBoxLayout* buttonLayout = new QHBoxLayout();
        QPushButton* btnAdd = new QPushButton("+");
        QPushButton* btnDel = new QPushButton("-");
        btnAdd->setFixedSize(30, 30);
        btnDel->setFixedSize(30, 30);
        buttonLayout->addWidget(btnAdd);
        buttonLayout->addWidget(btnDel);
        buttonLayout->addStretch();

        QHBoxLayout* contentLayout = new QHBoxLayout();
        QTableWidget* table = new QTableWidget();
        table->setColumnCount(5);
        table->setHorizontalHeaderLabels({"Task Name", "Duration", "Start", "Finish", "Importance"});
        table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        table->setMaximumSize(650,840);

        QGraphicsScene *scene = new QGraphicsScene();
        QGraphicsView* graphicsView = new QGraphicsView(scene);
        graphicsView->setAlignment(Qt::AlignLeft | Qt::AlignTop);  // Отключаем центрирование
        graphicsView->centerOn(0, 0);

        contentLayout->addWidget(table, 3);
        contentLayout->addWidget(graphicsView, 1);


        mainLayout->addLayout(buttonLayout);
        mainLayout->addLayout(contentLayout);

        int newTabIndex = tbWidget_2->addTab(newTabContent, ld->text());
        tbWidget_2->setCurrentIndex(newTabIndex);
        dbw->createTable(ld->text());

        connect(btnAdd, &QPushButton::clicked, this, &MainWindow::addTask);
        connect(btnDel,&QPushButton::clicked,this,[table,this](){
            if(table->currentRow()<0){return;}
            if (QMessageBox::question(this, "Подтверждение", "Вы уверены что хотите удалить задачу?",
                                      QMessageBox::Ok | QMessageBox::Cancel) == QMessageBox::Ok){

                int row = table->currentRow();
                QStringList strList;
                for(int i = 0;i<table->columnCount();i++){
                    strList.append(table->item(row,i)->text());
                }
                table->removeRow(row);
                dbw->deletRow(tbWidget_2->tabText(tbWidget_2->currentIndex()),strList);
                strList.clear();
            }
        });
        dialog->close();
        dialog->deleteLater();
    });

    dialog->exec();
}

void MainWindow::renameCurrentTab()
{
    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle("Изменение имени");

    QVBoxLayout* vBoxDialog = new QVBoxLayout(dialog);

    QLabel* lab = new QLabel("Введите название:");
    QLineEdit* ld = new QLineEdit;
    QPushButton* btn = new QPushButton("OK");

    vBoxDialog->addWidget(lab);
    vBoxDialog->addWidget(ld);
    vBoxDialog->addWidget(btn);

    // Устанавливаем фокус на поле ввода для удобства
    ld->setFocus();

    // Позволяем подтверждать ввод нажатием Enter
    connect(ld, &QLineEdit::returnPressed, btn, &QPushButton::click);
    connect(btn, &QPushButton::clicked, this, [=](){
        if(ld->text().isEmpty()) {
            QMessageBox::information(0, "Внимание", "Название не может быть пустым");
            return;
        }

    int currIndx = tbWidget_2->currentIndex();
    dbw->renameTable(tbWidget_2->tabText(tbWidget_2->currentIndex()),ld->text());
    tbWidget_2->setTabText(currIndx,ld->text());
    dialog->close();
    dialog->deleteLater();});

    dialog->exec();
}

void MainWindow::remove()
{
    if (QMessageBox::question(this, "Подтверждение", "Вы уверены что хотите удалить вкладку?",
                              QMessageBox::Ok | QMessageBox::Cancel) == QMessageBox::Ok){

        if (tbWidget_2->count() == 0)return;
        int currIndx = tbWidget_2->currentIndex();
        dbw->deletTab(tbWidget_2->tabText(currIndx));
        tbWidget_2->removeTab(currIndx);
        return;
    }
}

void MainWindow::addTask()
{
    dbw = new DBWork(this);

    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle("Добавление задачи");
    QVBoxLayout* vBoxDialog = new QVBoxLayout(dialog);

    QPushButton* btn = new QPushButton("Добавить");

    QHBoxLayout* hBoxDialog_1 = new QHBoxLayout(dialog);
    QHBoxLayout* hBoxDialog_2 = new QHBoxLayout(dialog);
    QHBoxLayout* hBoxDialog_3 = new QHBoxLayout(dialog);
    QHBoxLayout* hBoxDialog_4 = new QHBoxLayout(dialog);

    QLabel* lbl_1 = new QLabel("Task Name");
    QLineEdit*lEdit_1 = new QLineEdit;
    hBoxDialog_1->addWidget(lbl_1);
    hBoxDialog_1->addWidget(lEdit_1);

    QLabel* lbl_2 = new QLabel("Duration(days)");
    QLineEdit*lEdit_2= new QLineEdit;
    hBoxDialog_2->addWidget(lbl_2);
    hBoxDialog_2->addWidget(lEdit_2);

    QLabel* lbl_3 = new QLabel("Start(date)");
    QLineEdit*lEdit_3 = new QLineEdit;
    hBoxDialog_3->addWidget(lbl_3);
    hBoxDialog_3->addWidget(lEdit_3);

    QLabel* lbl_4 = new QLabel("Importance");
    QComboBox* cBox = new QComboBox();
    cBox->addItem("Важные и срочные");
    cBox->addItem("Важные, но несрочные");
    cBox->addItem("Срочные, но неважные");
    cBox->addItem("Несрочные и неважные");
    hBoxDialog_4->addWidget(lbl_4);
    hBoxDialog_4->addWidget(cBox);

    vBoxDialog->addLayout(hBoxDialog_1);
    vBoxDialog->addLayout(hBoxDialog_2);
    vBoxDialog->addLayout(hBoxDialog_3);
    vBoxDialog->addLayout(hBoxDialog_4);
    vBoxDialog->addWidget(btn);


    connect(btn, &QPushButton::clicked, this, [dialog,lEdit_1,lEdit_2,lEdit_3,cBox, this]() {
        if(lEdit_1->text().isEmpty()){
            QMessageBox::information(0, "Внимание", "поле Task Name пустое");
            return;
        }

        if(lEdit_2->text().isEmpty()){
            QMessageBox::information(0, "Внимание", "поле Duration пустое");
            return;
        }
        try {
            int value = std::stoi(lEdit_2->text().toStdString());
            if(value <= 0) {
                QMessageBox::information(0, "Внимание", "Поле Duration должно быть положительным числом");
                return;
            }
        } catch(const std::exception&) {
            QMessageBox::information(0, "Внимание", "Поле Duration должно содержать число");
            return;
        }

        if(lEdit_3->text().isEmpty()){
            QMessageBox::information(0, "Внимание", "поле Start пустое");
            return;
        }

        QDate date = QDate::fromString(lEdit_3->text(), "dd.MM.yyyy"); // или другой формат

        if (!date.isValid()) {
            QMessageBox::warning(0, "Ошибка", "Некорректная дата. Используйте формат ДД.ММ.ГГГГ");
            return;
        }

        if (date < QDate::currentDate()) {
            QMessageBox::warning(0, "Ошибка", "Дата не может быть в прошлом");
            return;
        }

        if(cBox->currentIndex()<0||cBox->currentIndex()>=cBox->count()){return;}

        int dat = std::stoi(lEdit_2->text().toStdString());
        QDate d = QDate::fromString(lEdit_3->text(),"dd.MM.yyyy");
        QDate d_2 = d.addDays(dat);

        QString dateString = d_2.toString("dd.MM.yyyy");

        dbw->addData(lEdit_1->text(),lEdit_2->text(),lEdit_3->text(),cBox->currentText(),tbWidget_2->tabText(tbWidget_2->currentIndex()),dateString);
        tbWidget_2->clear();

        QStringList tables = dbw->loadTable();

        for(const QString &table : tables) {
            loadTables(table);
        }

        dialog->accept();
    });

    dialog->exec();
}

void MainWindow::loadTables(const QString &tableName)
{
    if(tableName == "history"||tableName == "sqlite_sequence"){return;}
    QWidget* newTab = new QWidget();
    QVBoxLayout* mainLayout = new QVBoxLayout(newTab);

    // Панель кнопок
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QPushButton* btnAdd = new QPushButton("+");
    QPushButton* btnDel = new QPushButton("-");
    btnAdd->setFixedSize(30, 30);
    btnDel->setFixedSize(30, 30);
    buttonLayout->addWidget(btnAdd);
    buttonLayout->addWidget(btnDel);
    buttonLayout->addStretch();

    // Основное содержимое
    QHBoxLayout* contentLayout = new QHBoxLayout();
    QTableWidget* tableV = new QTableWidget();
    tableV->setColumnCount(5);
    tableV->setHorizontalHeaderLabels({"Task Name", "Duration", "Start", "Finish", "Importance"});
    tableV->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
   // tableV->setMaximumSize(650,840);
    tableV->setFixedWidth(670);

    // Загрузка данных
    QString query = QString("SELECT TaskName,Duration,Start,Finish,Importance FROM %1").arg(tableName);
    QList<QStringList> data = dbw->loadData(query);
   // gScene->grapghicsItem(data);

    tableV->setRowCount(data.size());
    for (int j = 0; j < data.size(); j++) {
        QStringList row = data.at(j);
        for (int i = 0; i < row.size(); i++) {
            tableV->setItem(j, i, new QTableWidgetItem(row.at(i)));
        }
    }

    tbWidget_2->addTab(newTab, tableName);

    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::addTask);
    connect(btnDel,&QPushButton::clicked,this,[tableV,this](){
        if(tableV->currentRow()<0){return;}
        if (QMessageBox::question(this, "Подтверждение", "Вы уверены что хотите удалить задачу?",
                                  QMessageBox::Ok | QMessageBox::Cancel) == QMessageBox::Ok){

            int row = tableV->currentRow();
            QStringList strList;
            for(int i = 0;i<tableV->columnCount();i++){
                strList.append(tableV->item(row,i)->text());
            }
            tableV->removeRow(row);
            dbw->deletRow(tbWidget_2->tabText(tbWidget_2->currentIndex()),strList);
             tbWidget_2->clear();
            update();
            strList.clear();
        }
    });
    //Graphics work
    nameTask = gPaintScene->taskNameList(data);
    dat = gPaintScene->dateList(data);
    QVector<int> countD = gPaintScene->countDays(data);
    QVector<QDate>datsStart = gPaintScene->dateStart(data);
    QVector<QString>task = gPaintScene->task(data);

    scene= new QGraphicsScene();
    scene = gScene->scensFunc(nameTask,dat,countD,datsStart,task);
    QGraphicsView* graphicsView = new QGraphicsView(scene);
    graphicsView->setRenderHint(QPainter::Antialiasing);

    contentLayout->addWidget(tableV, 3);
    contentLayout->addWidget(graphicsView, 1);

    mainLayout->addLayout(buttonLayout);
    mainLayout->addLayout(contentLayout);
}

void MainWindow::update()
{
    QStringList tables = dbw->loadTable();

    qDebug() << "Количество таблиц:" << tables.size();

    for(const QString &table : tables) {
        if(table == "history"||table == "sqlite_sequence"){continue;}

        loadTables(table);
    }
}
