#include "Settings.h"
#include "ui_Settings.h"
#include<QListWidget>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QStandardItemModel>
#include<QPushButton>
#include<QLabel>
#include<QTreeWidget>
#include<QHeaderView>
#include<QStackedWidget>
#include<QDebug>
#include <QTabWidget>



Settings::Settings(QWidget *parent)
	: QDialog(parent),
	ui(new Ui::SettingsUI)
{
	ui->setupUi(this);

	//把默认的"?"改为“最小化”、“最大化”
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

	// 创建左侧菜单栏
	QTreeWidget *menuTreeWidget = new QTreeWidget(this);

	// 设置列数
	menuTreeWidget->setColumnCount(1);

	// 隐藏QTreeWidget的列标题
	menuTreeWidget->header()->setHidden(true);

	// 设置菜单栏的宽度
	int menuWidth = 200;
	menuTreeWidget->setFixedWidth(menuWidth);

	// 添加根节点
	QTreeWidgetItem *rootItem_Solver = new QTreeWidgetItem(menuTreeWidget);
	rootItem_Solver->setText(0, "Solver");

	QTreeWidgetItem *rootItem_DataIE = new QTreeWidgetItem(menuTreeWidget);
	rootItem_DataIE->setText(0, "Data Import/Export");

	QTreeWidgetItem *rootItem_MathDataTypes = new QTreeWidgetItem(menuTreeWidget);
	rootItem_MathDataTypes->setText(0, "Math and Data Types");

	QTreeWidgetItem *rootItem_Diagnostics = new QTreeWidgetItem(menuTreeWidget);
	rootItem_Diagnostics->setText(0, "Diagnostics");

	// 添加Diagnostics的子节点
	QTreeWidgetItem *item_SampleTime = new QTreeWidgetItem(rootItem_Diagnostics);
	item_SampleTime->setText(0, "Sample Time");

	QTreeWidgetItem *item_DataValidity = new QTreeWidgetItem(rootItem_Diagnostics);
	item_DataValidity->setText(0, "Data Validity");

	QTreeWidgetItem *item_TypeConversion = new QTreeWidgetItem(rootItem_Diagnostics);
	item_TypeConversion->setText(0, "Type Conversion");

	QTreeWidgetItem *item_Connectivity = new QTreeWidgetItem(rootItem_Diagnostics);
	item_Connectivity->setText(0, "Connectivity");

	QTreeWidgetItem *item_Compatibility = new QTreeWidgetItem(rootItem_Diagnostics);
	item_Compatibility->setText(0, "Compatibility");

	QTreeWidgetItem *item_ModelReferencing = new QTreeWidgetItem(rootItem_Diagnostics);
	item_ModelReferencing->setText(0, "Model Referencing");

	QTreeWidgetItem *item_Stateflow = new QTreeWidgetItem(rootItem_Diagnostics);
	item_Stateflow->setText(0, "Stateflow");
	//子节点添加完成

	QTreeWidgetItem *rootItem_HardwareImplementation = new QTreeWidgetItem(menuTreeWidget);
	rootItem_HardwareImplementation->setText(0, "Hardware Implementation");

	QTreeWidgetItem *rootItem_ModelReferencing = new QTreeWidgetItem(menuTreeWidget);
	rootItem_ModelReferencing->setText(0, "Model Referencing");

	QTreeWidgetItem *rootItem_SimulationTarget = new QTreeWidgetItem(menuTreeWidget);
	rootItem_SimulationTarget->setText(0, "Simulation Target");

	QTreeWidgetItem *rootItem_CodeGeneration = new QTreeWidgetItem(menuTreeWidget);
	rootItem_CodeGeneration->setText(0, "Code Generation");

	// 添加Code Generation的子节点
	QTreeWidgetItem *item_Optimization = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_Optimization->setText(0, "Optimization");

	QTreeWidgetItem *item_Report = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_Report->setText(0, "Report");

	QTreeWidgetItem *item_Comments = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_Comments->setText(0, "Comments");

	QTreeWidgetItem *item_Identifiers = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_Identifiers->setText(0, "Identifiers");

	QTreeWidgetItem *item_CustomCode = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_CustomCode->setText(0, "Custom Code");

	QTreeWidgetItem *item_Interface = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_Interface->setText(0, "Interface");

	QTreeWidgetItem *item_CodeStyle = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_CodeStyle->setText(0, "Code Style");

	QTreeWidgetItem *item_Verification = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_Verification->setText(0, "Verification");

	QTreeWidgetItem *item_Templates = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_Templates->setText(0, "Templates");

	QTreeWidgetItem *item_CodePlacement = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_CodePlacement->setText(0, "Code Placement");

	QTreeWidgetItem *item_DataTypePlacement = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_DataTypePlacement->setText(0, "Data Type Placement");

	QTreeWidgetItem *item_AUTOSARCodeGeneration = new QTreeWidgetItem(rootItem_CodeGeneration);
	item_AUTOSARCodeGeneration->setText(0, "AUTOSAR Code Generation");
	//子节点添加完成

	QTreeWidgetItem *rootItem_Coverage = new QTreeWidgetItem(menuTreeWidget);
	rootItem_Coverage->setText(0, "Coverage");

	QTreeWidgetItem *rootItem_HDLCodeGeneration = new QTreeWidgetItem(menuTreeWidget);
	rootItem_HDLCodeGeneration->setText(0, "HDL Code Generation");

	// 添加HDL Code Generation的子节点
	QTreeWidgetItem *item_Target = new QTreeWidgetItem(rootItem_HDLCodeGeneration);
	item_Target->setText(0, "Target");

	QTreeWidgetItem *item_HDLOptimization = new QTreeWidgetItem(rootItem_HDLCodeGeneration);
	item_HDLOptimization->setText(0, "Optimization");

	QTreeWidgetItem *item_FloatingPoint = new QTreeWidgetItem(rootItem_HDLCodeGeneration);
	item_FloatingPoint->setText(0, "Floating Point");

	QTreeWidgetItem *item_GlobalSettings = new QTreeWidgetItem(rootItem_HDLCodeGeneration);
	item_GlobalSettings->setText(0, "Global Settings");

	QTreeWidgetItem *item_HDLReport = new QTreeWidgetItem(rootItem_HDLCodeGeneration);
	item_HDLReport->setText(0, "Report");

	QTreeWidgetItem *item_TestBench = new QTreeWidgetItem(rootItem_HDLCodeGeneration);
	item_TestBench->setText(0, "Test Bench");

	QTreeWidgetItem *item_EDAToolScripts = new QTreeWidgetItem(rootItem_HDLCodeGeneration);
	item_EDAToolScripts->setText(0, "EDA Tool Scripts");
	//子节点添加完成

	// 创建主布局管理器
	QVBoxLayout *VmainLayout = new QVBoxLayout(this);
	VmainLayout->setContentsMargins(0, 0, 0, 0);

	// 将左侧菜单栏添加到主布局管理器中
	VmainLayout->addWidget(menuTreeWidget);

	// 设置布局管理器的伸展因子，以确保左侧菜单栏的高度始终与窗口高度相同
	VmainLayout->setStretch(0, 1);

	// 创建一个水平布局管理器，并将菜单栏和stackedWidget放置其中
	QHBoxLayout *mainLayout = new QHBoxLayout(this);
	mainLayout->addLayout(VmainLayout);
	mainLayout->addWidget(ui->stackedWidget);

	// 设置菜单栏的对齐方式为顶部对齐
	mainLayout->setAlignment(menuTreeWidget, Qt::AlignTop);
	mainLayout->setAlignment(ui->stackedWidget, Qt::AlignTop);

	// 设置主窗口的布局
	setLayout(mainLayout);

	//页面初始样式
		//Solver
	ui->pushButton_SolverDetails->setStyleSheet("border: none;");
	ui->groupBox_Tasking->setVisible(false);
	ui->groupBox_SolvingDetails->setVisible(false);

	ui->comboBox_Type->addItem("Variable-step");
	ui->comboBox_Type->addItem("Fixed-step");
	ui->comboBox_Type->setCurrentIndex(1);

	ui->comboBox_Solver->addItem("auto (Automatic solver selection)");
	ui->comboBox_Solver->addItem("disrete (no continuous states)");
	ui->comboBox_Solver->addItem("ode8 (Dormand-Prince)");
	ui->comboBox_Solver->addItem("ode5 (Dormand-Prince)");
	ui->comboBox_Solver->addItem("ode4 (Runge-Kutta)");
	ui->comboBox_Solver->addItem("ode3 (Bogacki-Shampine)");
	ui->comboBox_Solver->addItem("ode2 (Heun)");
	ui->comboBox_Solver->addItem("ode1 (Euler)");
	ui->comboBox_Solver->addItem("ode14x (extrapolation)");
	ui->comboBox_Solver->addItem("ode1be (Backward Euler)");
	ui->comboBox_Solver->setCurrentIndex(1);

	ui->comboBox_Periodical->addItem("Unconstrained");
	ui->comboBox_Periodical->addItem("Ensure sample time independent");
	ui->comboBox_Periodical->addItem("Specified");

	//Data I/E
	ui->pushButton_AdditionalParament->setStyleSheet("border: none;");
	ui->groupBox_SaveOptions->setVisible(false);

	ui->comboBox_Format->addItem("Array");
	ui->comboBox_Format->addItem("Structure");
	ui->comboBox_Format->addItem("Structure with time");
	ui->comboBox_Format->addItem("Dataset");
	ui->comboBox_Format->setCurrentIndex(3);

	//Math and Data Types
	ui->comboBox_SimulationBehavior->addItem("Gradual Underflow");
	ui->comboBox_SimulationBehavior->addItem("Flush To Zero(FTZ)");

	ui->comboBox_Default->addItem("double");
	ui->comboBox_Default->addItem("single");

	ui->comboBox_UseDivision->addItem("Off");
	ui->comboBox_UseDivision->addItem("On");
	ui->comboBox_UseDivision->addItem("Use division for reciprocals of intergers only");
	ui->comboBox_UseDivision->setCurrentIndex(1);

	//Diagnostics
	//0
	ui->comboBox_301->addItem("none");
	ui->comboBox_301->addItem("warning");
	ui->comboBox_301->addItem("error");
	ui->comboBox_301->setCurrentIndex(1);

	ui->comboBox_302->addItem("warning");
	ui->comboBox_302->addItem("error");
	ui->comboBox_302->setCurrentIndex(1);

	ui->comboBox_303->addItem("none");
	ui->comboBox_303->addItem("warning");
	ui->comboBox_303->addItem("error");

	ui->comboBox_304->addItem("none");
	ui->comboBox_304->addItem("warning");
	ui->comboBox_304->addItem("error");
	ui->comboBox_302->setCurrentIndex(2);

	ui->comboBox_305->addItem("none");
	ui->comboBox_305->addItem("warning");
	ui->comboBox_305->addItem("error");
	ui->comboBox_305->setCurrentIndex(1);

	ui->comboBox_306->addItem("none");
	ui->comboBox_306->addItem("warning");
	ui->comboBox_306->addItem("error");
	ui->comboBox_306->setCurrentIndex(1);

	ui->comboBox_307->addItem("none");
	ui->comboBox_307->addItem("warning");

	ui->comboBox_308->addItem("none");
	ui->comboBox_308->addItem("warning");
	ui->comboBox_308->addItem("error");
	ui->comboBox_308->setCurrentIndex(1);

	ui->stackedWidget->setCurrentIndex(0);
	connect(menuTreeWidget, &QTreeWidget::itemClicked, this, [=](QTreeWidgetItem* item) {
		//在窗口初始页
		ui->stackedWidget->setCurrentIndex(0);
		ui->stackedWidget_Diagnostics->setCurrentIndex(0);
		ui->stackedWidget_CodeGeneration->setCurrentIndex(0);
		ui->stackedWidget_HDL->setCurrentIndex(0);

		QTreeWidgetItem* parentItem = item->parent();

		int parentIndex = -1;
		if (parentItem) {
			parentIndex = menuTreeWidget->indexOfTopLevelItem(parentItem);
		}
		int topLevelIndex = menuTreeWidget->indexOfTopLevelItem(item);

		//点击纯父标题
		if (parentIndex == -1) {
			qDebug() << "par=-1";
			qDebug() << "Parent Index:" << topLevelIndex;
			qDebug() << "Parent Index2:" << parentIndex;
			ui->stackedWidget->setCurrentIndex(topLevelIndex);

		}

		//点击子标题
		if (topLevelIndex == -1) {
			qDebug() << "top==-1";
			qDebug() << "Parent Index:" << topLevelIndex;
			qDebug() << "Parent Index2:" << parentIndex;
			ui->stackedWidget->setCurrentIndex(parentIndex);
		}


		//Diagnostics的子标题
		if (topLevelIndex == -1 && parentIndex == 3) {
			ui->stackedWidget_Diagnostics->setCurrentIndex(0);
		}

		if (parentIndex == 3) {
			int childIndex = item->parent()->indexOfChild(item);
			qDebug() << "par==3";
			qDebug() << "Parent Index:" << topLevelIndex;
			qDebug() << "Parent Index2:" << parentIndex;
			qDebug() << "child:" << childIndex;

			ui->stackedWidget_Diagnostics->setCurrentIndex(childIndex + 1);
		}

		//Code Generation的子标题
		if (topLevelIndex == -1 && parentIndex == 7) {
			ui->stackedWidget_CodeGeneration->setCurrentIndex(0);
		}

		if (parentIndex == 7) {
			int childIndex = item->parent()->indexOfChild(item);

			qDebug() << "child:" << childIndex;

			ui->stackedWidget_CodeGeneration->setCurrentIndex(childIndex + 1);
		}

		//HDL的子标题
		if (topLevelIndex == -1 && parentIndex == 9) {
			ui->stackedWidget_HDL->setCurrentIndex(0);
		}

		if (parentIndex == 9) {
			int childIndex = item->parent()->indexOfChild(item);

			//           qDebug()<<"child:"<<childIndex;

			ui->stackedWidget_HDL->setCurrentIndex(childIndex + 1);
		}

		qDebug() << "------";

	});
}

Settings::~Settings()
{}

void Settings::on_okButton_clicked()
{

}

void Settings::on_cancelButton_clicked()
{
	close();
}

void Settings::on_helpButton_clicked()
{

}

void Settings::on_applyButton_clicked()
{

}

void Settings::on_pushButton_SolverDetails_clicked()
{
	ui->groupBox_Tasking->show();
	ui->groupBox_SolvingDetails->show();
}

void Settings::on_pushButton_AdditionalParament_clicked()
{
	ui->groupBox_SaveOptions->show();
}