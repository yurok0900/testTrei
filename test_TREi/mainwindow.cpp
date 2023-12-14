#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "ui_templatetree.h"
#include <QtWidgets>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    readSettings();
    if(dirName.isEmpty())
        open();
    showListFiles();
    ui->textEdit->setText(dirName);

}

MainWindow::~MainWindow()
{
    writeSettings();
    delete ui;
}

void MainWindow::open()
{
    // When opening the program for the first time
    if (!dirName.isEmpty())
        return;
    //the first time you enter, you need to set the path, so we poll
    dirName = QFileDialog::getExistingDirectory(this, tr("Open a directory"))+"/";

}

void MainWindow::readSettings()
{
    // Reading user settings
    QSettings settings("settings_trei.ini", QSettings::IniFormat);
    settings.beginGroup("directory");
    dirName = settings.value("dirName").toString();
    settings.endGroup();

    settings.beginGroup("openTab");
    if(settings.value("count").toInt() != 0)
    {
        int countTab = settings.value("count").toInt();
        for(int i = 0; i < countTab; ++i)
        {
            QString nameTab = settings.value(QString("Tab%1").arg(i)).toString();
            addNewTab(nameTab);
        }
        ui->tabWidget->setCurrentIndex(settings.value("currentIndex").toInt());
    }
    settings.endGroup();
}

void MainWindow::writeSettings()
{
    // Saving user settings
    QSettings settings("settings_trei.ini", QSettings::IniFormat);
    settings.beginGroup("directory");
    settings.setValue("dirName", dirName);
    settings.endGroup();

    settings.beginGroup("openTab");
    settings.setValue("count", ui->tabWidget->count());
    for(int i = 0; i < ui->tabWidget->count(); ++i)
    {
        settings.setValue(QString("Tab%1").arg(i), ui->tabWidget->tabText(i));
    }
    settings.setValue("currentIndex", ui->tabWidget->currentIndex());
    settings.endGroup();
}

void MainWindow::showListFiles()
{
    // Displaying all files in a folder
    QDir dirPath(dirName);
    dirPath.setFilter(QDir::Files | QDir::Hidden | QDir::NoSymLinks);
    dirPath.setSorting(QDir::Name);

    /*If we consider only .xml files
    dirPath.setNameFilters(QStringList() << "*.xml");*/

    fileList = dirPath.entryList();
    ui->listWidget->addItems(fileList);
}

void MainWindow::addNewTab(QString fileName)
{
    result = usePars.doParseXML(dirName + fileName);
    TemplateTree *treeObj = new TemplateTree();
    int tabIndex = checkingExistTab(fileName);
    if(tabIndex == -1)
    {
        tabIndex = ui->tabWidget->addTab(treeObj, fileName);
        ui->tabWidget->setCurrentIndex(tabIndex);
        auto tree = treeObj->treeUi->treeWidget;
        if(tree)
        {
            // спрятать пространство вкладок
            //tree->setVisible(false);
            /* спрятать вкладки
            QTabBar* tabBar=tree->findChild<QTabBar *>();
            tabBar->hide();*/

            tree->clear();
            tree->setSelectionMode(QAbstractItemView::MultiSelection);

            // Enabling editing all cells
            tree->setSelectionBehavior(QAbstractItemView::SelectItems);
            tree->setColumnCount(5);
            tree->header()->setSectionResizeMode(QHeaderView::ResizeToContents);
            tree->headerItem()->setText(0,"Название");


            tree->headerItem()->setText(1,"Значение");
            tree->headerItem()->setText(2,"Размер");
            tree->headerItem()->setText(3,"Тип");
            tree->headerItem()->setText(4,"Комментарий");

            // BLK Tags
            for (const auto& blk : result.blks)
            {
                QTreeWidgetItem *rootBlk = new QTreeWidgetItem(tree);
                rootBlk->setFlags(rootBlk->flags() | Qt::ItemIsEditable);
                //tree->openPersistentEditor(rootBlk, 0);
                rootBlk->setText(0, blk.struct_name);
                rootBlk->setText(1, blk.attr);
                rootBlk->setText(2, "");
                rootBlk->setText(3, blk.type);
                rootBlk->setText(4, blk.name);

                // VAR Tags
                for (const auto& var : blk.vars)
                {
                    QTreeWidgetItem *childRootBlk1 = new QTreeWidgetItem();
                    childRootBlk1->setFlags(childRootBlk1->flags() | Qt::ItemIsEditable);
                    childRootBlk1->setText(0, var.name); // name
                    childRootBlk1->setText(1, var.value); // value
                    childRootBlk1->setText(2, var.size); // size
                    childRootBlk1->setText(3, ""); // type
                    childRootBlk1->setText(4, var.comment); // comment
                    rootBlk->addChild(childRootBlk1);
                }

                // SUBBLK Tags
                for (const auto& subblk : blk.subblks)
                {
                    QTreeWidgetItem *childRootBlk2 = new QTreeWidgetItem();
                    childRootBlk2->setFlags(childRootBlk2->flags()
                                            | Qt::ItemIsEditable);
                    childRootBlk2->setText(0, subblk.struct_name); // name
                    childRootBlk2->setText(1, subblk.cut_end); // value
                    childRootBlk2->setText(2, ""); //size
                    childRootBlk2->setText(3, subblk.type); // type
                    childRootBlk2->setText(4, subblk.name); // comment
                    rootBlk->addChild(childRootBlk2);
                    for (const auto& var : subblk.vars)
                    {
                        // VAR Tags
                        QTreeWidgetItem *childRootSubblk = new QTreeWidgetItem();
                        childRootSubblk->setFlags(childRootSubblk->flags()
                                                  | Qt::ItemIsEditable);
                        childRootSubblk->setText(0, var.name); // name
                        childRootSubblk->setText(1, var.value); // value
                        childRootSubblk->setText(2, var.size); // size
                        childRootSubblk->setText(3, ""); // type
                        childRootSubblk->setText(4, var.comment); // comment
                        childRootBlk2->addChild(childRootSubblk);
                    }
                }
            }
        }
    }
    else
    {
        ui->tabWidget->setCurrentIndex(tabIndex);
    }
}

void MainWindow::doExportCSV(QTreeWidgetItem *item, QTextStream &stream,
                             int level , QString separator)
{
    /*
     * QString indentation;
     * add if you need to use a space to design the levels
     * for (int i = 0; i < level; ++i)
     * {
     *      indentation += "  ";
     *  }*/
    if (item)
    {
        //stream << indentation;
        int columnCount = item->columnCount();
        for (int column = 0; column < columnCount; ++column)
        {
            QString data = item->text(column);
            if(column != columnCount - 1)
                stream << data << separator;
            else
                stream << "\"" << data << "\"";
        }
        stream << endl;
        int childCount = item->childCount();
        for (int i = 0; i < childCount; ++i)
        {
            QTreeWidgetItem *childItem = item->child(i);
            // For the loop above, use the following call
            // doExportCSV(childItem, stream, level + 1, separator);
            doExportCSV(childItem, stream);
        }
    }
}


void MainWindow::doExportSelectedCSV(QTreeWidgetItem *item, QTextStream &stream,
                             int level , QString separator)
{
    /*
     * QString indentation;
     * add if you need to use a space to design the levels
     * for (int i = 0; i < level; ++i)
     * {
     *      indentation += "  ";
     *  }*/
    if (item)
    {
        //stream << indentation;
        bool checkAdd = false;
        int columnCount = item->columnCount();
        for (int column = 0; column < columnCount; ++column)
        {
            QString data0 = item->text(column);
            if (item->isSelected() == true)
            {
                checkAdd = true;
                QString data = item->text(column);
                if(column != columnCount - 1)
                    stream << data << separator;
                else
                    stream << "\"" << data << "\"";
            }
        }
        if(checkAdd)
            stream << endl;

        int childCount = item->childCount();
        for (int i = 0; i < childCount; ++i)
        {
            QTreeWidgetItem *childItem = item->child(i);
            // For the loop above, use the following call
            // doExportSelectedCSV(childItem, stream, level + 1, separator);
            doExportSelectedCSV(childItem, stream);
        }
    }
}



void MainWindow::writeToCSV(int version)
{
    QFile csvFile("res.csv");
    if(csvFile.open(QIODevice::WriteOnly | QIODevice::Text
                  | QIODevice::Truncate))
    {
        QTextStream out(&csvFile);

        QWidget* selectedTabWidget = ui->tabWidget->currentWidget();
        TemplateTree *treeObj = qobject_cast<TemplateTree*>(selectedTabWidget);
        auto tree = treeObj->treeUi->treeWidget;
        int columnCount = tree->columnCount();

        for (int i = 0; i < columnCount; ++i)
        {
            if(i != (columnCount - 1) )
                out << tree->headerItem()->text(i) << ",";
            else
                out << tree->headerItem()->text(i);
        }
        out << "\n";
        for (int i = 0; i < tree->topLevelItemCount();++i)
        {
            QTreeWidgetItem *item = tree->topLevelItem(i);
            if(!version)
                doExportCSV(item, out);
            else
                doExportSelectedCSV(item, out);
        }
        csvFile.close();

    }
    else {
        QMessageBox::critical(nullptr,
                              QObject::tr("Error writing file"),
                              QObject::tr("Cannot writing file %1.\n")
                              .arg("res.csv"),
                              QMessageBox::Ok);
        return;

    }
}

int MainWindow::checkingExistTab(QString tabName)
{
    int isDuplicate = -1;

    for (int i = 0; i < ui->tabWidget->count(); ++i)
    {
        if (ui->tabWidget->tabText(i) == tabName)
            isDuplicate = i;
    }
    return isDuplicate;
}

void MainWindow::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    QString fileName = item->text();
    addNewTab(fileName);
}

void MainWindow::on_pushButton_clicked()
{
    // Сhange the path by clicking
    QString buff;
    buff = QFileDialog::getExistingDirectory(this, tr("Open a directory"));
    if(!buff.isEmpty())
        dirName = buff + "/";
    ui->listWidget->clear();

    //changing the path display
    ui->textEdit->setText(dirName);
    showListFiles();
}

void MainWindow::on_pushButton_2_clicked()
{
    writeToCSV(0);
}

void MainWindow::on_pushButton_3_clicked()
{
    writeToCSV(1);
}


void MainWindow::on_tabWidget_tabCloseRequested(int index)
{
    ui->tabWidget->removeTab(index);
}

