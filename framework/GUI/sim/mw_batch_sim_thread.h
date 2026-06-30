#pragma once

#include <QThread>

class MwSimControl;
class MwSimData;
class MwBatchSimControl;
class QSemaphore;

class MwBatchSimThread : public QThread
{
    Q_OBJECT

public:
    MwBatchSimThread(MwBatchSimControl *batch_sim_ctrl);
    ~MwBatchSimThread();

protected:
    virtual void run() override;

private:
    bool CreateCloneDataAndMakeDir(MwSimData* &clone_data);

private slots:
    void SlotSimStopped(int exit_code);

private:
    MwSimControl *simCtrl;
    MwBatchSimControl *batchSimCtrl;

    int batchID;
    QSemaphore *semSim;
};