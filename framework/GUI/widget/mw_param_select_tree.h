#pragma once

#include <mw_sdk.h>

#include <QTreeWidget>

class MwClassManager;
struct MwParamInfo;

class MwParamSelectTree : public QTreeWidget
{
    Q_OBJECT

public:
    MwParamSelectTree(MwClassManager *class_mgr, MWint cur_key, QWidget *parent = nullptr);
    ~MwParamSelectTree();

public:
    void GetSelectedParamNameList(QStringList &param_name_list);
    void InitParamSelectTreeCheckState(const QStringList &param_name_list);

private:
    void InitParamSelectTree();
    QTreeWidgetItem* CreateParamItem(const QString &comp_full_name, MwParamInfo *param_info);
    QTreeWidgetItem* CreateCompItem(MWint comp_key);

private:
    MWint curKey;
    MwClassManager *classMgr;
    QList<QTreeWidgetItem*> lstItem;
};