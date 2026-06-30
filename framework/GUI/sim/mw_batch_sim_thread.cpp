#include "mw_batch_sim_thread.h"
#include "mw_batch_sim_control.h"

#include <mw_sdk.h>

#include <QDir>
#include <QSemaphore>


//批量仿真线程的实现，去除
//负责执行单个批量仿真任务，包括创建克隆数据对象、启动仿真、处理仿真结果等操作
//批量仿真控制指针 (batchSimCtrl)，仿真控制指针 (simCtrl)，信号量 (semSim) 和批量仿真ID (batchID)
MwBatchSimThread::MwBatchSimThread(MwBatchSimControl *batch_sim_ctrl)
    : batchSimCtrl(batch_sim_ctrl)
    , simCtrl(new MwSimControl)
    , semSim(new QSemaphore(0))
    , batchID(0)
{
    connect(simCtrl, &MwSimControl::SigSimStopped, this, &MwBatchSimThread::SlotSimStopped, Qt::QueuedConnection);
}

MwBatchSimThread::~MwBatchSimThread()
{
    delete simCtrl;
}

//批量仿真线程的入口函数。
//首先创建一个克隆数据对象 (clone_data)，并尝试创建批量仿真实例目录。然后，进入循环：
//将克隆数据对象绑定到仿真控制中，并以批量仿真模式启动仿真。
//通过信号量(semSim) 进行等待，直到仿真完成。
//在仿真完成后，重新创建克隆数据对象并更新批量仿真实例目录。
//循环会根据数据源是否取完来判断是否继续进行批量仿真
void MwBatchSimThread::run()
{
    MwSimData *clone_data = nullptr;
    bool is_success = false;

    batchSimCtrl->Lock();
    is_success = CreateCloneDataAndMakeDir(clone_data);
    batchSimCtrl->UnLock();

    while (is_success)
    {
        simCtrl->RebindSimData(clone_data);
        simCtrl->StartSimulate(MwSimControl::Sim_ContinueMode, MwSimControl::Sim_Batch);
        semSim->acquire();

        batchSimCtrl->Lock();
        is_success = CreateCloneDataAndMakeDir(clone_data);
        batchSimCtrl->UnLock();
    }
}
//创建克隆数据对象并创建批量仿真实例目录。它首先获取一个可用的批量仿真ID (batchID)
//然后从批量仿真控制中获取基础数据对象 (base_data)。接下来，它创建批量仿真实例目录
//并使用基础数据对象的 CloneData 方法克隆一个新的数据对象 (clone_data)，同时将其保存到指定的文件路径。
//最后，它根据参数列表设置克隆数据对象的初始值。
bool MwBatchSimThread::CreateCloneDataAndMakeDir(MwSimData* &clone_data)
{
    batchID = batchSimCtrl->GetDataID();
    if (batchID > batchSimCtrl->GetDataSetSize())
    {
        return false;  //数据集取完了
    }
    MwSimData *base_data = batchSimCtrl->GetBaseData();
    if (base_data == nullptr)
    {
        return false;
    }
    std::wstring sim_path = batchSimCtrl->GetSimPath();
    std::wstring data_dir = sim_path + QString("/Result-%1").arg(batchID).toStdWString();
    QDir dir(QString::fromStdWString(data_dir));  //创建批量仿真实例目录
    if (!dir.exists())
    {
        if (!dir.mkpath(QString::fromStdWString(data_dir)))
        {
            return false;
        }
    }
    std::wstring data_path = data_dir + L"/Result.msr";
    clone_data = base_data->CloneData(data_path);
    if (clone_data == nullptr)
    {
        return false;
    }
    //设置参数初始值
    for (int i = 0; i < batchSimCtrl->GetParamListSize(); ++i)
    {
        QString param_name = batchSimCtrl->GetParamName(i);
        QString param_val = batchSimCtrl->GetParamValue(batchID - 1, i);
        clone_data->SetInitialValue(param_name.toStdWString(), param_val.toDouble());
    }
    return true;
}
//仿真停止的槽函数。
//在仿真停止后，它将批量仿真ID (batchID) 和仿真数据对象 (simCtrl->GetSimData()) 传递
//给批量仿真控制的 AppenBatchSimResult 函数，并通过信号量 (semSim) 发出释放信号。
void MwBatchSimThread::SlotSimStopped(int exit_code)
{
    batchSimCtrl->AppenBatchSimResult(batchID, simCtrl->GetSimData());
    semSim->release();
}