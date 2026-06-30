#pragma once

#include <mw_sdk.h>

#include <QDialog>

class MwParamEditTable;
class MwBatchSimControl;
class MwClassManager;
class MwSimData;
class QToolButton;
class QProgressBar;

class MwBatchSimDialog : public QDialog
{
    Q_OBJECT

public:
    MwBatchSimDialog(MwClassManager *class_mgr, MWint cur_key, MwSimData *base_sim_data, QWidget *parent = nullptr);
    ~MwBatchSimDialog();

private:
    void SetupUi();
    void InitConnection();

private slots:
    void SlotSelectParam();
    void SlotBatchSim();
    void SlotLoadResult();
    void SlotSingleSimFinish();

private:
    QPushButton *btnSelectParam;
    QPushButton *btnLoadResult;

    QToolButton *tbtnAddDataSet;
    QToolButton *tbtnDelDataSet;
    QToolButton *tbtnBatchSim;

    QProgressBar *progressBar;

    MwParamEditTable *paramTable;
    MwBatchSimControl *batchSimCtrl;

    MwClassManager *classMgr;
    MWint curKey;
    MwSimData *baseSimData;
};