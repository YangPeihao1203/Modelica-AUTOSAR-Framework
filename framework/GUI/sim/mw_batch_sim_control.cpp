#include "mw_batch_sim_control.h"

#include <mw_sdk.h>

#include <QMutex>
#include <QDir>

//管理批量仿真的控制流程，包括设置数据源、启动多线程进行批量仿真、处理仿真结果等操作

//MwBatchSimControl 类是批量仿真控制类的实现。
//它包含了一个数据互斥锁 (dataMutex)，一个数据ID计数器 (dataID)，
//基础仿真数据指针 (baseData)，以及并发仿真数量 (simConcurrency)
//锁、线程、计数器 去除
MwBatchSimControl::MwBatchSimControl()
    : dataMutex(new QMutex)
    , dataID(1)
    , baseData(nullptr)
    , simConcurrency(4)
{
    
}

MwBatchSimControl::~MwBatchSimControl()
{
    ReSet();
}

//重新绑定基础仿真数据和仿真路径，保留
void MwBatchSimControl::RebindBaseData(MwSimData *base_data, const std::wstring &sim_path)
{
    baseData = base_data;
    simPath = sim_path;
}
//设置批量仿真的数据源，包括参数名称列表和参数值列表，保留
void MwBatchSimControl::SetBatchSimDataSrc(const QStringList &param_name_list, const QList<QStringList> &param_val_list)
{
    paramNameList = param_name_list;
    paramValList = param_val_list;
}
//开始批量仿真。
//首先调用 ReSet() 函数重置批量仿真的状态，然后根据 simConcurrency 创建多个批量仿真线程，并启动这些线程。
//去除
void MwBatchSimControl::StartBatchSim()
{
    ReSet();
}
//重置批量仿真的状态。
//它首先删除已存储的批量仿真结果数据，然后删除之前创建的批量仿真实例目录。
//保留
void MwBatchSimControl::ReSet()
{
    QList<MwSimData*> lst_data = batchSimResult.values();
    for (auto data : lst_data)
    {
        delete data;
    }
    batchSimResult.clear();
    for (int i = 0; i < dataID; ++i)
    {
        std::wstring data_dir = simPath + QString("/Result-%1").arg(i+ 1).toStdWString();
        QDir dir(QString::fromStdWString(data_dir));  //创建批量仿真实例目录
        if (dir.exists())
        {
            dir.removeRecursively();
        }
    }
    dataID = 1;
}
//对数据互斥锁进行加锁和解锁操作，去除
void MwBatchSimControl::Lock()
{
}

void MwBatchSimControl::UnLock()
{
}
//获取下一个可用的数据ID，去除
//int MwBatchSimControl::GetDataID()
//{
//}
//用于将批量仿真的结果数据添加到批量仿真结果集合中，并发出 SigSingleSimFinish 信号表示单个仿真完成。
//修改，只需要单次仿真
void MwBatchSimControl::AppenBatchSimResult(int batch_id, MwSimData *data)
{
    batchSimResult.insert(batch_id, data);
    emit SigSingleSimFinish();
}