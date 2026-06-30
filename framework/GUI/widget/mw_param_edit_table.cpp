#include "mw_param_edit_table.h"

#include <QHeaderView>

MwParamEditTable::MwParamEditTable(MwClassManager* class_mgr, MWint cur_key, QWidget* parent)
    : QTableWidget(parent)
    , classMgr(class_mgr)
    , curKey(cur_key)
    , dataSetCtr(0)
{
    SetupUi();
}

MwParamEditTable::~MwParamEditTable()
{
    
}

void MwParamEditTable::UpdateParamEditTable(const QStringList &param_name_list)
{
    ResetParamEditTable();

    if (param_name_list.isEmpty())
    {
        return;
    }
    this->setColumnCount(dataSetCtr + 1);
    this->setRowCount(param_name_list.size());
    for (int i = 0; i < this->rowCount(); ++i)
    {
        QTableWidgetItem *item = new QTableWidgetItem(param_name_list.at(i));
        item->setFlags(item->flags() & (~Qt::ItemIsEditable));
        this->setItem(i, 0, item);
        this->setRowHeight(i, 20);
    }
    paramList = param_name_list;
    UpdateParamDefaultValue();

    AddDataSet();  //默认添加一组数据集
    UpdateHeaderView();
}

void MwParamEditTable::GetParamNameList(QStringList &param_name_list)
{
    param_name_list = paramList;
}

void MwParamEditTable::GetParamDataSetList(QList<QStringList> &param_data_list)
{
    for (int i = 0; i < dataSetCtr; ++i)
    {
        QStringList lst_val;
        for (int j = 0; j < paramList.size(); ++j)
        {
            lst_val.append(this->item(j, i + 1)->text());
        }
        param_data_list.append(lst_val);
    }
}

void MwParamEditTable::SetupUi()
{
    this->verticalHeader()->setVisible(false);
    this->setSelectionMode(QAbstractItemView::NoSelection);
    this->setSelectionBehavior(QAbstractItemView::SelectColumns);
    this->setHorizontalScrollMode(QAbstractItemView::ScrollPerPixel);
    this->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
}

void MwParamEditTable::UpdateHeaderView()
{
    if (paramList.isEmpty())
    {
        return;
    }
    QStringList header_label;
    header_label << QStringLiteral("名字");
    for (int i = 0; i < dataSetCtr; ++i)
    {
        header_label << (QStringLiteral("数据集") + QString::number(i + 1));
    }
    this->setHorizontalHeaderLabels(header_label);

    this->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
}

void MwParamEditTable::UpdateParamDefaultValue()
{
    for (auto param_name : paramList)
    {
        QStringList param_nodes = param_name.split(".");
        MwStrList param_nodes_lst;
        for (auto param_node_name : param_nodes)
        {
            param_nodes_lst.push_back(param_node_name.toStdString());
        }
        QString param_value = QString::fromStdString(classMgr->GetMoHandler()->GetParamValue(curKey, param_nodes_lst));
        paramDefaultVal.append(param_value);
    }
}

void MwParamEditTable::ResetParamEditTable()
{
    this->clear();
    this->setRowCount(0);
    this->setColumnCount(0);
    paramList.clear();
    paramDefaultVal.clear();
    dataSetCtr = 0;
}

void MwParamEditTable::AddDataSet()
{
    this->setColumnCount(this->columnCount() + 1);
    dataSetCtr += 1;
    for (int i = 0; i < this->rowCount(); ++i)
    {
        QTableWidgetItem *item = new QTableWidgetItem(paramDefaultVal.at(i));
        this->setItem(i, dataSetCtr, item);
    }
}

void MwParamEditTable::RemoveDataSet()
{
    if (dataSetCtr < 1)
    {
        return;
    }
    dataSetCtr -= 1;
    this->setColumnCount(dataSetCtr + 1);
}

void MwParamEditTable::SlotAddDataSet()
{
    AddDataSet();
    UpdateHeaderView();
}

void MwParamEditTable::SlotRemoveDataSet()
{
    RemoveDataSet();
    UpdateHeaderView();
}