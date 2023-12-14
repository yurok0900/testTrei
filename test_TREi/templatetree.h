#ifndef TEMPLATETREE_H
#define TEMPLATETREE_H

#include <QTreeWidget>

namespace Ui {
class TemplateTree;
}

class TemplateTree : public QWidget
{
    Q_OBJECT

public:
    explicit TemplateTree(QWidget *parent = nullptr);
    ~TemplateTree();
    QTreeWidget *treeWidget;
    Ui::TemplateTree *treeUi;

private:
    void keyPressEvent(QKeyEvent *event);

};

#endif // TEMPLATETREE_H
