#include "mw_batch_sim_dialog.h"
#include "sim/mw_batch_sim_control.h"

#include <QPushButton>
#include <QToolButton>
#include <QProgressBar>
#include <QLayout>
#include <QCloseEvent>

MwBatchSimDialog::MwBatchSimDialog(MwClassManager *class_mgr, MWint cur_key, MwSimData *base_sim_data, QWidget* parent)
	: QDialog(parent)
	, classMgr(class_mgr)
	, curKey(cur_key)
	, batchSimCtrl(new MwBatchSimControl)
	, baseSimData(base_sim_data)
{
	SetupUi();
	InitConnection();
}

MwBatchSimDialog::~MwBatchSimDialog()
{
	delete batchSimCtrl;
}

void MwBatchSimDialog::SetupUi()
{
	// 创建对话框的布局，改图标和文字
	QVBoxLayout *vbox_layout = new QVBoxLayout(this);

	QHBoxLayout *hbox_layout1 = new QHBoxLayout(this);
	btnSelectParam = new QPushButton(QStringLiteral("选择参数"), this);
	QSpacerItem *spacer_item1 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
	tbtnAddDataSet = new QToolButton(this);
	tbtnAddDataSet->setIcon(QIcon(":/MwBatchSimPlugin/Resources/add.ico"));
	tbtnDelDataSet = new QToolButton(this);
	tbtnDelDataSet->setIcon(QIcon(":/MwBatchSimPlugin/Resources/del.ico"));
	hbox_layout1->addWidget(btnSelectParam);
	hbox_layout1->addSpacerItem(spacer_item1);
	hbox_layout1->addWidget(tbtnAddDataSet);
	hbox_layout1->addWidget(tbtnDelDataSet);

	//增加/删除数据组，保留
	//paramTable = new MwParamEditTable(classMgr, curKey, this);
	//connect(tbtnAddDataSet, &QToolButton::clicked, paramTable, &MwParamEditTable::SlotAddDataSet);
	//connect(tbtnDelDataSet, &QToolButton::clicked, paramTable, &MwParamEditTable::SlotRemoveDataSet);

	QHBoxLayout *hbox_layout2 = new QHBoxLayout(this);
	tbtnBatchSim = new QToolButton(this);
	tbtnBatchSim->setIcon(QIcon(":/MwBatchSimPlugin/Resources/sim_start.ico"));
	progressBar = new QProgressBar(this);
	btnLoadResult = new QPushButton(QStringLiteral("加载结果"), this);
	hbox_layout2->addWidget(tbtnBatchSim);
	hbox_layout2->addWidget(progressBar);
	hbox_layout2->addWidget(btnLoadResult);

	vbox_layout->addLayout(hbox_layout1);
	//vbox_layout->addWidget(paramTable);
	vbox_layout->addLayout(hbox_layout2);
	this->setLayout(vbox_layout);

	this->resize(800, 600);
	this->setWindowFlag(Qt::WindowStaysOnTopHint);
}

void MwBatchSimDialog::InitConnection()
{
	// 初始化信号和槽的连接
	connect(btnSelectParam, &QPushButton::clicked, this, &MwBatchSimDialog::SlotSelectParam);
	connect(tbtnBatchSim, &QToolButton::clicked, this, &MwBatchSimDialog::SlotBatchSim);
	connect(btnLoadResult, &QPushButton::clicked, this, &MwBatchSimDialog::SlotLoadResult);

	connect(batchSimCtrl, &MwBatchSimControl::SigSingleSimFinish, this, &MwBatchSimDialog::SlotSingleSimFinish);
}

void MwBatchSimDialog::SlotSelectParam()
{
	// 选择参数的槽函数，改为加载模型
	//MwParamSelectDialog param_select_dlg(classMgr, curKey, this);
	//QStringList param_name_list;
	//paramTable->GetParamNameList(param_name_list);
	//param_select_dlg.InitParamSelectTreeCheckState(param_name_list);
	//if (param_select_dlg.exec() == QDialog::Accepted)
	//{
	//	param_name_list.clear();
	//	param_select_dlg.GetSelectedParamNameList(param_name_list);
	//	paramTable->UpdateParamEditTable(param_name_list);
	//}
}

void MwBatchSimDialog::SlotBatchSim()
{
	// 批量仿真的槽函数，改为仿真运行
	std::wstring sim_path = classMgr->GetCoreOption()->SimResultPath();
	batchSimCtrl->RebindBaseData(baseSimData, sim_path);
	QStringList param_name_list;
	QList<QStringList> param_val_list;
	//paramTable->GetParamNameList(param_name_list);
	//paramTable->GetParamDataSetList(param_val_list);
	batchSimCtrl->SetBatchSimDataSrc(param_name_list, param_val_list);
	progressBar->setRange(0, 100);
	progressBar->setValue(0);
	this->setEnabled(false);
	batchSimCtrl->StartBatchSim();
}

void MwBatchSimDialog::SlotLoadResult()
{
	// 加载结果的槽函数，保留
	QString sim_path = QString::fromStdWString(classMgr->GetCoreOption()->SimResultPath());
	int data_set_size = batchSimCtrl->GetDataSetSize();
	for (int i = 0; i < data_set_size; ++i)
	{
		QString inst_path = sim_path + QString("/Result-%1/Result.msr").arg(i + 1);
		MwAppPtr->GetWorkbench()->OpenSimResult(inst_path);
	}
}

void MwBatchSimDialog::SlotSingleSimFinish()
{
	// 单次仿真完成的槽函数，保留
	int progress = batchSimCtrl->GetBatchSimProgress();
	progressBar->setValue(progress);
	if (progress == 100)
	{
		progressBar->reset();
		this->setEnabled(true);
	}
}
