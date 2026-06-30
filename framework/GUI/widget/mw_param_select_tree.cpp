#include "mw_param_select_tree.h"

#include <QHeaderView>

MwParamSelectTree::MwParamSelectTree(MwClassManager *class_mgr, MWint cur_key, QWidget *parent)
    : QTreeWidget(parent)
    , curKey(cur_key)
    , classMgr(class_mgr)
{
    this->setColumnCount(2);
    this->setHeaderLabels(QStringList() << QStringLiteral("名字") << QStringLiteral("描述"));
    this->header()->setSectionResizeMode(QHeaderView::ResizeToContents);

    InitParamSelectTree();
}

MwParamSelectTree::~MwParamSelectTree()
{
    
}

void MwParamSelectTree::GetSelectedParamNameList(QStringList &param_name_list)
{
    for (auto item : lstItem)
    {
        if (item->checkState(0) == Qt::Checked)
        {
            param_name_list.append(item->data(0, Qt::UserRole).value<QString>());
        }
    }
}

void MwParamSelectTree::InitParamSelectTreeCheckState(const QStringList &param_name_list)
{
    for (auto item : lstItem)
    {
        QString param_name = item->data(0, Qt::UserRole).value<QString>();
        if (param_name_list.contains(param_name))
        {
            item->setCheckState(0, Qt::Checked);
        }
    }
}

void MwParamSelectTree::InitParamSelectTree()
{
    //获取顶层参数信息
    std::vector<MwParamInfo> top_param_lst;
    if (!classMgr->GetMoHandler()->GetParamInfoEx(curKey, MwStrList(), &top_param_lst))
    {
        return;
    }
    for (auto top_param_info : top_param_lst)
    {
        QTreeWidgetItem *top_item = CreateParamItem("", &top_param_info);
        this->addTopLevelItem(top_item);
    }
    //获取嵌套组件信息
    std::vector<MWint> comp_keys;
    classMgr->GetMoHandler()->GetNestedCompKeys(curKey, comp_keys);
    for (auto nested_comp_key : comp_keys)
    {
        QTreeWidgetItem *comp_item = CreateCompItem(nested_comp_key);
        //获取嵌套组件下的参数信息
        std::vector<MwParamInfo> nested_param_lst;
        std::string nested_comp_name = classMgr->GetMoHandler()->GetNameProp(nested_comp_key);
        MwStrList comp_nodes;
        comp_nodes.push_back(nested_comp_name);
        if (classMgr->GetMoHandler()->GetParamInfoEx(curKey, comp_nodes, &nested_param_lst))
        {
            if (!nested_param_lst.empty())
            {
                this->addTopLevelItem(comp_item);
            }
            for (auto nested_param_info : nested_param_lst)
            {
                QTreeWidgetItem *nested_param_item = CreateParamItem(QString::fromStdString(nested_comp_name), &nested_param_info);
                comp_item->addChild(nested_param_item);
            }
        }
    }
}

QTreeWidgetItem* MwParamSelectTree::CreateParamItem(const QString &comp_full_name, MwParamInfo *param_info)
{
    QTreeWidgetItem *item = new QTreeWidgetItem();
    item->setText(0, QString::fromStdString(param_info->ident));
    item->setText(1, QString::fromStdString(param_info->description));
    item->setData(0, Qt::UserRole, QVariant::fromValue(comp_full_name.isEmpty() ?
        QString::fromStdString(param_info->ident) :
        comp_full_name + "." + QString::fromStdString(param_info->ident)));
    item->setCheckState(0, Qt::Unchecked);
    lstItem.push_back(item);
    return item;
}

QTreeWidgetItem* MwParamSelectTree::CreateCompItem(MWint comp_key)
{
    QTreeWidgetItem *item = new QTreeWidgetItem();
    item->setText(0, QString::fromStdString(classMgr->GetMoHandler()->GetNameProp(comp_key)));
    return item;
}