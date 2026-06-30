#pragma once

#include <mw_sdk.h>

#include <QDialog>

class MwClassManager;
class MwParamSelectTree;

class MwParamSelectDialog : public QDialog
{
    Q_OBJECT

public:
    MwParamSelectDialog(MwClassManager *class_mgr, MWint cur_key, QWidget *parent = nullptr);
    ~MwParamSelectDialog();

public:
    void GetSelectedParamNameList(QStringList &param_name_list);
    void InitParamSelectTreeCheckState(const QStringList &param_name_list);

private:
    void SetupUi();

private:
    MWint curKey;
    MwClassManager *classMgr;

    MwParamSelectTree *paramTree;
};