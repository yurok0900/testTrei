#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "parsexml.h"
#include <templatetree.h>
#include <QMainWindow>
#include <QStringList>
#include <QListWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

//class ParseXML;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_pushButton_clicked();
    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);
    void on_pushButton_2_clicked();
    void on_pushButton_3_clicked();
    void on_tabWidget_tabCloseRequested(int index);

private:
    QStringList fileList;
    QString dirName;
    ParseXML usePars;
    CONF result {"","","",""};

    void open();
    void writeToCSV(int version = 0);
    void doExportCSV(QTreeWidgetItem *item, QTextStream &stream,
                     int level = 0, QString separator = ",");
    void doExportSelectedCSV (QTreeWidgetItem *item, QTextStream &stream,
                              int level = 0, QString separator = ",");
    int checkingExistTab(QString tabName);
    //void test(QTreeWidgetItem *item);
    void readSettings();
    void writeSettings();
    void showListFiles();
    void addNewTab(QString fileName);

    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
