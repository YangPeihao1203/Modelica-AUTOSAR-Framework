#pragma once

#include <mw_sdk.h>

#include <QTableWidget>

class MwClassManager;

class MwParamEditTable : public QTableWidget
{
    Q_OBJECT

public:
    MwParamEditTable(MwClassManager *class_mgr, MWint cur_key, QWidget *parent = nullptr);
    ~MwParamEditTable();

public:
    void UpdateParamEditTable(const QStringList &param_name_list);
    void GetParamNameList(QStringList &param_name_list);
    void GetParamDataSetList(QList<QStringList> &param_data_list);
    int GetParamDataSetSize() { return dataSetCtr; }

private:
    void SetupUi();
    void UpdateHeaderView();
    void UpdateParamDefaultValue();
    void ResetParamEditTable();
    void AddDataSet();
    void RemoveDataSet();

public slots:
    void SlotAddDataSet();
    void SlotRemoveDataSet();

private:
    MwClassManager *classMgr;
    MWint curKey;

    QStringList paramList;
    QStringList paramDefaultVal;
    int dataSetCtr;  //数据集个数
};