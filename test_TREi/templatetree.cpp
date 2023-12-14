#include "templatetree.h"
#include "ui_templatetree.h"
#include <QKeyEvent>

TemplateTree::TemplateTree(QWidget *parent) :
    QWidget(parent),
    treeUi(new Ui::TemplateTree)
{
    treeUi->setupUi(this);
}

TemplateTree::~TemplateTree()
{

    delete treeUi;
}

void TemplateTree::keyPressEvent(QKeyEvent *event)
{
    if(event->key() == Qt::Key_Escape)
    {
        treeUi->treeWidget->clearSelection();
    }
    else
    {
        QWidget::keyPressEvent(event);
    }
}
