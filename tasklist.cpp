#include "tasklist.h"
#include "qboxlayout.h"
#include "qcombobox.h"
#include "qfontcombobox.h"
#include "qgraphicsview.h"
#include "qheaderview.h"
#include "qlineedit.h"
#include "qpushbutton.h"
#include "qtablewidget.h"
#include "qwidget.h"

#include <QFileDialog>
#include <QTextEdit>

TaskList::TaskList(QObject *parent)
    : QObject{parent}
{
    txt = new QTextEdit();
    txtSettingSize(6);
    txt->setMaximumWidth(1800);

    msgBox= new QMessageBox();
    dbwork = new DBWork();
}

QWidget *TaskList::compos()
{
    QWidget *mainWidget = new QWidget();
    QWidget*leftWidget = new QWidget();
    QWidget* rightWidget = new QWidget();
    QWidget* rightWidget_2 = new QWidget();
    QVBoxLayout *vBox = new QVBoxLayout;
    QHBoxLayout *hBoxUp = new QHBoxLayout;
    QHBoxLayout *hBoxUp_2 = new QHBoxLayout;
    QHBoxLayout *hBoxUp_3 = new QHBoxLayout;
    QHBoxLayout *hBoxUp_4 = new QHBoxLayout;
    QHBoxLayout *hBoxDown = new QHBoxLayout;
    QWidget *up = new QWidget();
    QWidget*textWidget = new QWidget();
    comBoxFormat = new QFontComboBox();
    comBoxSize = new QComboBox();
    QVBoxLayout* vBox_2 = new QVBoxLayout();
    QPushButton*btnBold = new QPushButton("Bold");
    QPushButton*btnItalic = new QPushButton("Italic");
    QPushButton*btnUnderlined = new QPushButton("Underlined");
    QPushButton*btnStrikethrough = new QPushButton("Strikethrough");

    rightWidget->setLayout(vBox_2);
    rightWidget->setFixedWidth(400);
    vBox_2->addLayout(hBoxUp_3);
    vBox_2->addLayout(hBoxUp_4);
    comBoxFormat->setFixedSize(160,30);
    for(int i = 6;i<77;i++){
        comBoxSize->addItem(QString::number(i));
    }
    comBoxSize->setFixedSize(80,30);

    hBoxUp_4->addWidget(btnBold);
    hBoxUp_4->addWidget(btnItalic);
    hBoxUp_4->addWidget(btnUnderlined);
    hBoxUp_4->addWidget(btnStrikethrough);

    rightWidget->setLayout(hBoxUp_3);
    hBoxUp_3->addWidget(comBoxFormat);
    hBoxUp_3->addWidget(comBoxSize);

    up->setLayout(hBoxUp);
    textWidget->setLayout(hBoxDown);
    up->setMaximumHeight(100);

    hBoxUp->addWidget(leftWidget);
    hBoxUp->addWidget(rightWidget);
    leftWidget->setMaximumWidth(550);

    leftWidget->setLayout(hBoxUp_2);

    hBoxUp->addWidget(rightWidget_2);

    hBoxDown->addWidget(txt);

    vBox->addWidget(up);
    vBox->addWidget(textWidget);

    QPushButton* btnSaveAs = new QPushButton("Save As");
    QPushButton* btnClear = new QPushButton("Clear");
    QPushButton* btnDownload = new QPushButton("Download File");
    QPushButton* btnHistory = new QPushButton("History");
    QPushButton* btnSave = new QPushButton("Save");
    btnSaveAs->setFixedSize(100,30);
    hBoxUp_2->addWidget(btnSaveAs);

    btnSave->setFixedSize(100,30);
    hBoxUp_2->addWidget(btnSave);

    btnDownload->setFixedSize(100,30);
    hBoxUp_2->addWidget(btnDownload);

    btnClear->setFixedSize(100,30);
    hBoxUp_2->addWidget(btnClear);

    btnHistory->setFixedSize(100,30);
    hBoxUp_2->addWidget(btnHistory);

    connect(btnHistory,&QPushButton::clicked,this,&TaskList::historyShow);
    connect(btnSaveAs,&QPushButton::clicked,this,&TaskList::save);
    connect(btnDownload,&QPushButton::clicked,this,&TaskList::downloadText);
    connect(btnClear,&QPushButton::clicked,this,[this](){
        txt->clear();
    });
    connect(comBoxSize,&QComboBox::currentIndexChanged,this,[this](){
        int value = comBoxSize->itemText(comBoxSize->currentIndex()).toInt();
        txtSettingSize(value);
    });
    connect(comBoxFormat,&QComboBox::currentIndexChanged,this,[this](){
        txtSettingFormat(comBoxFormat->itemText(comBoxFormat->currentIndex()));
    });

    connect(btnSave,&QPushButton::clicked,this,[this,btnSaveAs](){
        if(path.isEmpty()){
            msgBox->setWindowTitle("Error!!!");
            msgBox->setText("Не указан путь сохранения");
            msgBox->exec();
            return;
        }else{
            QFile file(path);
            qDebug()<<path;

            if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
                qDebug() << "Ошибка открытия файла:" << file.errorString();
                return;
            }

            QTextStream stream(&file);
            stream << txt->toPlainText();

            file.close();
        }
    });


    connect(btnBold,&QPushButton::clicked,this,[this](){
        bold =!bold;
        if(bold == false){
            QFont f = txt->font();
            f.setBold(false);
            txt->setFont(f);
        }else{
            QFont f = txt->font();
            f.setBold(true);
            txt->setFont(f);
        }
    });
    connect(btnItalic,&QPushButton::clicked,this,[this](){
        italic =!italic;
        if(italic == false){
            QFont f = txt->font();
            f.setItalic(false);
            txt->setFont(f);
        }else{
            QFont f = txt->font();
            f.setItalic(true);
            txt->setFont(f);
        }
    });
    connect(btnUnderlined,&QPushButton::clicked,this,[this](){
        underlined =!underlined;
        if(underlined == false){
            QFont f = txt->font();
            f.setUnderline(false);
            txt->setFont(f);
        }else{
            QFont f = txt->font();
            f.setUnderline(true);
            txt->setFont(f);
        }
    });
    connect(btnStrikethrough,&QPushButton::clicked,this,[this](){
        strikethrough =!strikethrough;
        if(strikethrough == false){
            QFont f = txt->font();
            f.setStrikeOut(false);
            txt->setFont(f);
        }else{
            QFont f = txt->font();
            f.setStrikeOut(true);
            txt->setFont(f);
        }
    });


    mainWidget->setLayout(vBox);
    return mainWidget;
}

void TaskList::save()
{
    QString fileName = QString(QFileDialog::getSaveFileName(txt,
                                                    tr("Save File"),
                                                    QDir::homePath(),
                                                    tr("Text Documents"))+"%1").arg(".txt");
    if (!fileName.isEmpty()) {
        QFile file(fileName);
        if(file.open(QIODevice::WriteOnly | QIODevice::Text)){
            QTextStream stream(&file);
            stream <<txt->toPlainText();
            dbwork->history(fileName);
            if(stream.status() != QTextStream::Ok){
                qDebug() << "Ошибка записи данных: " << fileName << stream.status();
                msgBox->setWindowTitle("Error!!!");
                msgBox->setText("Ошибка записи данных");
                msgBox->exec();
                file.close();
            }
            if(file.error() != QFile::NoError){
                msgBox->setWindowTitle("Error!!!");
                msgBox->setText("Ошибка закрытия файла");
                msgBox->exec();
            }
        }
        else {
            msgBox->setWindowTitle("Error!!!");
            msgBox->setText("Не удалось открыть файл для записи");
            msgBox->exec();
        }
    }
}

void TaskList::downloadText()
{
    txt->clear();
    QString filePath= QString(QFileDialog::getOpenFileName());
    QFile file(filePath);

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        txt->append(stream.readAll());
        file.close();
    } else {
        msgBox->setWindowTitle("Error!!!");
        msgBox->setText("Не удалось открыть файл для записи");
        msgBox->exec();
    }
    path = filePath;
}

void TaskList::txtSettingSize(int i)
{
    QFont f = txt->font();
    f.setPointSize(i);
    txt->setFont(f);
}

void TaskList::txtSettingFormat(QString format)
{
    QFont f = txt->font();
    f.setFamily(format);
    txt->setFont(f);
}

void TaskList::historyShow()
{
    QDialog* dialog = new QDialog();
    QVBoxLayout* vBox = new QVBoxLayout();
    QPushButton*btnClose = new QPushButton("Close");
    QTableWidget *table = new QTableWidget();
    table->setColumnCount(2);
    table->setHorizontalHeaderLabels({"Path", "Date"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setFixedWidth(500);


    vBox->addWidget(table);
    vBox->addWidget(btnClose);

    QString query = "SELECT path,dats FROM history";
    QList<QStringList> data = dbwork->loadData(query);

    table->setRowCount(data.size());

    for (int j = 0; j < data.size(); j++) {
        QStringList row = data.at(j);
        for (int i = 0; i < row.size(); i++) {
            table->setItem(j, i, new QTableWidgetItem(row.at(i)));
        }
    }
    connect(btnClose,&QPushButton::clicked,this,[dialog](){
        dialog->accept();
    });

    dialog->setLayout(vBox);
    dialog->exec();
}
