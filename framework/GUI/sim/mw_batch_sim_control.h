#pragma once

#include <QObject>
#include <QHash>

class MwSimData;
class QMutex;

class MwBatchSimControl : public QObject
{
    Q_OBJECT

public:
    MwBatchSimControl();
    ~MwBatchSimControl();

public:
    void RebindBaseData(MwSimData *base_data, const std::wstring &sim_path);  //必须调用
    void SetBatchSimDataSrc(const QStringList &param_name_list, const QList<QStringList> &param_val_list);
    void StartBatchSim();

public:
    void Lock();
    void UnLock();

    MwSimData* GetBaseData() { return baseData; }
    int GetDataID();
    int GetDataSetSize() { return paramValList.size(); }
    int GetParamListSize() { return paramNameList.size(); }
    std::wstring GetSimPath() { return simPath; }
    QString GetParamName(int param_index) { return paramNameList.at(param_index); }
    QString GetParamValue(int data_set_index, int param_index) { return paramValList[data_set_index].at(param_index); }
    void AppenBatchSimResult(int batch_id, MwSimData *data);
    int GetBatchSimProgress() { return batchSimResult.size() * 100 / paramValList.size(); }
    MwSimData* GetBatchSimResult(int batch_id) { return batchSimResult.value(batch_id); }

private:
    void ReSet();

signals:
    void SigSingleSimFinish();

private:
    QMutex *dataMutex;
    int dataID;
    std::wstring simPath;
    int simConcurrency;  //批量仿真并发数

    MwSimData *baseData;
    QStringList paramNameList;
    QList<QStringList> paramValList;

    QHash<int, MwSimData*> batchSimResult;  //批量仿真结果
};