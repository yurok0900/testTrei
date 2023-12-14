/********************************************************************************
** Form generated from reading UI file 'templatetree.ui'
**
** Created by: Qt User Interface Compiler version 5.12.12
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TEMPLATETREE_H
#define UI_TEMPLATETREE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TemplateTree
{
public:
    QGridLayout *gridLayout;
    QTreeWidget *treeWidget;

    void setupUi(QWidget *TemplateTree)
    {
        if (TemplateTree->objectName().isEmpty())
            TemplateTree->setObjectName(QString::fromUtf8("TemplateTree"));
        TemplateTree->resize(600, 600);
        gridLayout = new QGridLayout(TemplateTree);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setSizeConstraint(QLayout::SetMaximumSize);
        treeWidget = new QTreeWidget(TemplateTree);
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setText(0, QString::fromUtf8("1"));
        treeWidget->setHeaderItem(__qtreewidgetitem);
        treeWidget->setObjectName(QString::fromUtf8("treeWidget"));

        gridLayout->addWidget(treeWidget, 0, 0, 1, 1);


        retranslateUi(TemplateTree);

        QMetaObject::connectSlotsByName(TemplateTree);
    } // setupUi

    void retranslateUi(QWidget *TemplateTree)
    {
        TemplateTree->setWindowTitle(QApplication::translate("TemplateTree", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TemplateTree: public Ui_TemplateTree {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TEMPLATETREE_H
