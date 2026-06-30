#include "mw_param_select_dialog.h"
#include "mw_param_select_tree.h"

#include <QLayout>
#include <QPushButton>

MwParamSelectDialog::MwParamSelectDialog(MwClassManager *class_mgr, MWint cur_key, QWidget* parent)
    : QDialog(parent)
    , classMgr(class_mgr)
    , curKey(cur_key)
{
    SetupUi();
}

MwParamSelectDialog::~MwParamSelectDialog()
{
    
}

void MwParamSelectDialog::GetSelectedParamNameList(QStringList &param_name_list)
{
    paramTree->GetSelectedParamNameList(param_name_list);
}

void MwParamSelectDialog::InitParamSelectTreeCheckState(const QStringList &param_name_list)
{
    paramTree->InitParamSelectTreeCheckState(param_name_list);
}

void MwParamSelectDialog::SetupUi()
{
    QVBoxLayout *vbox_layout = new QVBoxLayout(this);

    paramTree = new MwParamSelectTree(classMgr, curKey, this);

    QHBoxLayout *hbox_layout = new QHBoxLayout(this);
    QSpacerItem *spacer_item = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
    QPushButton *btn_ok = new QPushButton(QStringLiteral("确定"), this);
    QPushButton *btn_cancel = new QPushButton(QStringLiteral("取消"), this);
    hbox_layout->addItem(spacer_item);
    hbox_layout->addWidget(btn_ok);
    hbox_layout->addWidget(btn_cancel);
    connect(btn_ok, &QPushButton::clicked, this, &MwParamSelectDialog::accept);
    connect(btn_cancel, &QPushButton::clicked, this, &MwParamSelectDialog::reject);

    vbox_layout->addWidget(paramTree);
    vbox_layout->addLayout(hbox_layout);

    this->resize(600, 800);
}