#include "MyMainWindow.h"
#include"ui_MyMainWindow.h"
#include<QDialog>
#include<QMenu>
#include<QAction>
#include<QIcon>
#include<QToolBar>
#include<QDebug>
#include<QComboBox>
#include<QToolButton>
#include<QAbstractItemView>
#include<QLayout>
#include<QStandardItemModel>
#include<QStyledItemDelegate>
#include<QPushButton>
#include <QAbstractButton>
#include<QProxyStyle>
#include<QStyle>
#include"AUTOSARDialog.h"
#include"QuickStart.h"
#include "CodeAdvisor.h"
#include "Settings.h"
#include "CodeInterface.h"
#include "CodeFor.h"
#include "GenerateCode.h"
#include "ViewCode.h"
#include "ShareDialog.h"

MyMainWindow::MyMainWindow(QWidget *parent)
	: QMainWindow(parent)
	, ui(new Ui::MyMainWindow) // 初始化ui
{
	ui->setupUi(this);

	//工具栏图标大小
	ui->mainToolBar->setIconSize(QSize(40, 40));
	// 工具栏图标下方的文字
	ui->mainToolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

	//设置全文字体及大小
	QFont font("Microsoft YaHei");
	font.setPointSize(8); 
	QApplication::setFont(font);

//AUTOSAR
	QAction* actionAUTOSAR_C = new QAction(this);
	actionAUTOSAR_C->setText("AUTOSAR");
	actionAUTOSAR_C->setIcon(QIcon(":/images/images/C.jpg"));

	// 创建工具按钮并将动作设置为其默认动作
	QToolButton* toolButton_AUTOSAR = new QToolButton();
	toolButton_AUTOSAR->setDefaultAction(actionAUTOSAR_C);
	toolButton_AUTOSAR->setToolButtonStyle(Qt::ToolButtonTextUnderIcon); // 设置图标在上，文字在下

	// 设置样式表，将图标和文字居中对齐
	QString styleSheet_AUTOSAR = "QToolButton {"
		"    icon-size: 64px 64px;"
		"    qproperty-toolButtonStyle: subcontrol-position: below center;"
		"}";

	toolButton_AUTOSAR->setStyleSheet(styleSheet_AUTOSAR);

	// 在首位置添加工具按钮
	ui->mainToolBar->insertWidget(ui->mainToolBar->actions().first(), toolButton_AUTOSAR);

	AUTOSARDialog1 = new AUTOSARDialog(this);
	AUTOSARDialog1->setWindowTitle("AUTOSAR");
	QIcon windowIcon_AUTOSARDialog(":/images/images/AUTOSARAdaptive.jpg");
	this->setWindowIcon(windowIcon_AUTOSARDialog);

	connect(actionAUTOSAR_C, &QAction::triggered, this, &MyMainWindow::openAUTOSARDialog);

//QuickStart
	QAction* actionQuickStart = new QAction(this);
	actionQuickStart->setText("Quick Start");
	actionQuickStart->setIcon(QIcon(":/images/images/QuickStart.jpg"));

	// 创建工具按钮并将动作设置为其默认动作
	QToolButton* toolButton_QuickStart = new QToolButton();
	toolButton_QuickStart->setDefaultAction(actionQuickStart);
	toolButton_QuickStart->setToolButtonStyle(Qt::ToolButtonTextUnderIcon); // 设置图标在上，文字在下

	// 设置样式表，将图标和文字居中对齐
	QString styleSheet_QuickStart = "QToolButton {"
		"    icon-size: 64px 64px;"
		"    qproperty-toolButtonStyle: subcontrol-position: below center;"
		"}";

	toolButton_QuickStart->setStyleSheet(styleSheet_QuickStart);

	// 在首位置添加工具按钮
	ui->mainToolBar->insertWidget(ui->mainToolBar->actions().first() + 1, toolButton_QuickStart);

	QuickStartDialog = new QuickStart(this);
	QuickStartDialog->setWindowTitle("Quick Start");
	QIcon windowIcon_QuickStart(":/images/images/QuickStart.jpg");
	this->setWindowIcon(windowIcon_QuickStart);

	connect(actionQuickStart, &QAction::triggered, this, &MyMainWindow::openQuickStartDialog);

//CodeAdvisor
	QWidget* toolWidget_CodeAdvisor = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_CodeAdvisor = new QVBoxLayout(toolWidget_CodeAdvisor);
	layout_CodeAdvisor->setContentsMargins(0, 0, 0, 0);
	layout_CodeAdvisor->setSpacing(0);

	// 图标大小
	QToolButton* toolButton_CodeAdvisor = new QToolButton(toolWidget_CodeAdvisor);
	QIcon icon_CodeAdvisor(":/images/images/code.jpg");
	QPixmap pixmap_CodeAdvisor = icon_CodeAdvisor.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_CodeAdvisor = pixmap_CodeAdvisor.scaled(QSize(40, 40), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_CodeAdvisor->setIcon(QIcon(scaledPixmap_CodeAdvisor));
	toolButton_CodeAdvisor->setIconSize(scaledPixmap_CodeAdvisor.size());
	toolButton_CodeAdvisor->setFixedSize(scaledPixmap_CodeAdvisor.size());

	// 创建一个下拉框
	QComboBox* comboBox_CodeAdvisor = new QComboBox(toolWidget_CodeAdvisor);
	comboBox_CodeAdvisor->setFixedWidth(135); // 设置为所需的宽度

	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_CodeAdvisor->addItem("C/C++ Code Advisor");
	comboBox_CodeAdvisor->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_CodeAdvisor->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标，并在每个选项中添加"11"
	comboBox_CodeAdvisor->addItem(QIcon(":/images/images/code.jpg"), "C/C++ Code Advisor");
	comboBox_CodeAdvisor->addItem(QIcon(":/images/images/interface.jpg"), "AUTOSAR Dictionary");

	// 自定义委托用于渲染下拉框中的选项
	QStyledItemDelegate* delegate_CodeAdvisor = new QStyledItemDelegate(comboBox_CodeAdvisor);
	comboBox_CodeAdvisor->setItemDelegate(delegate_CodeAdvisor);

	// 将工具栏按钮和下拉框添加到布局管理器中
	layout_CodeAdvisor->addWidget(toolButton_CodeAdvisor, 0, Qt::AlignHCenter);
	layout_CodeAdvisor->addWidget(comboBox_CodeAdvisor, 0, Qt::AlignHCenter);

	// 将工具栏小部件添加到工具栏中
	ui->mainToolBar->addWidget(toolWidget_CodeAdvisor);

	CodeAdvisorDialog = new CodeAdvisor(this);
	// 设置对话框的标题
	CodeAdvisorDialog->setWindowTitle("System Selector");
	// 在 codeadvisor.ui 页面的构造函数中设置窗口图标
	QIcon windowIcon_CodeAdvisor(":/images/images/sim.jpg");
	this->setWindowIcon(windowIcon_CodeAdvisor);

	connect(toolButton_CodeAdvisor, &QToolButton::clicked, this, &MyMainWindow::showCodeAdvisorDialog);
	connect(comboBox_CodeAdvisor, SIGNAL(activated(int)), this, SLOT(onCodeAdvisorSelected(int)));

//Settings
	QWidget* toolWidget_Settings = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_Settings = new QVBoxLayout(toolWidget_Settings);
	layout_Settings->setContentsMargins(0, 0, 0, 0);
	layout_Settings->setSpacing(0);

	// 图标大小
	QToolButton* toolButton_Settings = new QToolButton(toolWidget_Settings);
	QIcon icon_Settings(":/images/images/settings.jpg");
	QPixmap pixmap_Settings = icon_Settings.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_Settings = pixmap_Settings.scaled(QSize(40, 40), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_Settings->setIcon(QIcon(scaledPixmap_Settings));
	toolButton_Settings->setIconSize(scaledPixmap_Settings.size());
	toolButton_Settings->setFixedSize(scaledPixmap_Settings.size());

	// 创建一个下拉框
	QComboBox* comboBox_Settings = new QComboBox(toolWidget_Settings);
	comboBox_Settings->setFixedWidth(75); // 设置为所需的宽度

	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_Settings->addItem("Settings");
	comboBox_Settings->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_Settings->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标
	comboBox_Settings->addItem(QIcon(":/images/images/settings.jpg"), "C/C++ code generation settings");
	comboBox_Settings->addItem(QIcon(":/images/images/Hardware.jpg"), "Hardware Implementation");

	// 自定义委托用于渲染下拉框中的选项
	QStyledItemDelegate* delegate_Settings = new QStyledItemDelegate(comboBox_Settings);
	comboBox_Settings->setItemDelegate(delegate_Settings);

	// 将工具栏按钮和下拉框添加到布局管理器中
	layout_Settings->addWidget(toolButton_Settings, 0, Qt::AlignHCenter);
	layout_Settings->addWidget(comboBox_Settings, 0, Qt::AlignHCenter);

	// 将工具栏小部件添加到工具栏中
	ui->mainToolBar->addWidget(toolWidget_Settings);

	SettingsDialog = new Settings(this);
	SettingsDialog->setWindowTitle("Configuration");
	QIcon windowIcon_Settings(":/images/images/Configuration.jpg");
	this->setWindowIcon(windowIcon_Settings);

	connect(toolButton_Settings, &QToolButton::clicked, this, &MyMainWindow::showSettingsDialog);
	connect(comboBox_Settings, SIGNAL(activated(int)), this, SLOT(onSettingsSelected(int)));

	//CodeInterface
	QAction* actionCodeInterface = new QAction(this);
	actionCodeInterface->setText("Code Interface");
	actionCodeInterface->setIcon(QIcon(":/images/images/interface.jpg"));

	// 创建工具按钮并将动作设置为其默认动作
	QToolButton* toolButton_CodeInterface = new QToolButton();
	toolButton_CodeInterface->setDefaultAction(actionCodeInterface);
	toolButton_CodeInterface->setToolButtonStyle(Qt::ToolButtonTextUnderIcon); // 设置图标在上，文字在下

	// 设置样式表，将图标和文字居中对齐
	QString styleSheet_CodeInterface = "QToolButton {"
		"    icon-size: 64px 64px;"
		"    qproperty-toolButtonStyle: subcontrol-position: below center;"
		"}";

	toolButton_CodeInterface->setStyleSheet(styleSheet_CodeInterface);

	// 在首位置添加工具按钮
	ui->mainToolBar->insertWidget(ui->mainToolBar->actions().first() + 4, toolButton_CodeInterface);

	CodeInterfaceDialog = new CodeInterface(this);
	CodeInterfaceDialog->setWindowTitle("Code Interface");
	QIcon windowIcon_CodeInterface(":/images/images/interface.jpg");
	this->setWindowIcon(windowIcon_CodeInterface);

	connect(actionCodeInterface, &QAction::triggered, this, &MyMainWindow::openCodeInterfaceDialog);

//CodeFor
			// 创建一个自定义的工具栏小部件
	QWidget *tWidget_CodeFor = new QWidget(this);

	// 创建一个垂直布局管理器
	QVBoxLayout *layout_CodeFor = new QVBoxLayout(tWidget_CodeFor);
	layout_CodeFor->setContentsMargins(0, 0, 0, 4);
	layout_CodeFor->setSpacing(0);

	// 创建一个标签
	QLabel *label_CodeFor = new QLabel("Code for:", tWidget_CodeFor);

	// 创建一个下拉框
	QComboBox *comboBox_CodeFor = new QComboBox(tWidget_CodeFor);
	comboBox_CodeFor->addItem("demo1");
	comboBox_CodeFor->setFixedWidth(120); // 设置为所需的宽度

	// 将标签和下拉框添加到布局管理器中
	layout_CodeFor->addWidget(label_CodeFor);
	layout_CodeFor->addWidget(comboBox_CodeFor);

	// 将工具栏小部件添加到工具栏中
	ui->mainToolBar->addWidget(tWidget_CodeFor);

	CodeForDialog = new CodeFor(this);
	CodeForDialog->setWindowTitle("Code for");
	QIcon windowIcon_CodeFor(":/images/images/code.jpg");
	this->setWindowIcon(windowIcon_CodeFor);

	connect(comboBox_CodeFor, SIGNAL(activated(int)), this, SLOT(onCodeForSelected(int)));

//GenerateCode
	QWidget* toolWidget_GenerateCode = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_GenerateCode = new QVBoxLayout(toolWidget_GenerateCode);
	layout_GenerateCode->setContentsMargins(0, 0, 0, 0);
	layout_GenerateCode->setSpacing(0);

	// 图标大小
	QToolButton* toolButton_GenerateCode = new QToolButton(toolWidget_GenerateCode);
	QIcon icon_GenerateCode(":/images/images/GenerateCode.jpg");
	QPixmap pixmap_GenerateCode = icon_GenerateCode.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_GenerateCode = pixmap_GenerateCode.scaled(QSize(40, 40), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_GenerateCode->setIcon(QIcon(scaledPixmap_GenerateCode));
	toolButton_GenerateCode->setIconSize(scaledPixmap_GenerateCode.size());
	toolButton_GenerateCode->setFixedSize(scaledPixmap_GenerateCode.size());

	// 创建一个下拉框
	QComboBox* comboBox_GenerateCode = new QComboBox(toolWidget_GenerateCode);
	comboBox_GenerateCode->setFixedWidth(73); // 设置为所需的宽度

	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_GenerateCode->addItem("Generate Code");
	comboBox_GenerateCode->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_GenerateCode->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标
	comboBox_GenerateCode->addItem(QIcon(":/images/images/GenerateCode.jpg"), "Build");
	comboBox_GenerateCode->addItem(QIcon(":/images/images/GenerateCode.jpg"), "Generate Code");

	// 自定义委托用于渲染下拉框中的选项
	QStyledItemDelegate* delegate = new QStyledItemDelegate(comboBox_GenerateCode);
	comboBox_GenerateCode->setItemDelegate(delegate);

	// 将工具栏按钮和下拉框添加到布局管理器中
	layout_GenerateCode->addWidget(toolButton_GenerateCode, 0, Qt::AlignHCenter);
	layout_GenerateCode->addWidget(comboBox_GenerateCode, 0, Qt::AlignHCenter);

	// 将工具栏小部件添加到工具栏中
	ui->mainToolBar->addWidget(toolWidget_GenerateCode);

	GenerateCodeDialog = new GenerateCode(this);
	GenerateCodeDialog->setWindowTitle("Configuration");
	QIcon windowIcon_GenerateCode(":/images/images/Configuration.jpg");
	this->setWindowIcon(windowIcon_GenerateCode);

	connect(toolButton_GenerateCode, &QToolButton::clicked, this, &MyMainWindow::showGenerateCodeDialog);
	connect(comboBox_GenerateCode, SIGNAL(activated(int)), this, SLOT(onGenerateCodeSelected(int)));

	//ViewCode
	QAction* actionViewCode = new QAction(this);
	actionViewCode->setText("View Code");
	actionViewCode->setIcon(QIcon(":/images/images/ViewCode.jpg"));

	// 创建工具按钮并将动作设置为其默认动作
	QToolButton* toolButton_ViewCode = new QToolButton();
	toolButton_ViewCode->setDefaultAction(actionViewCode);
	toolButton_ViewCode->setToolButtonStyle(Qt::ToolButtonTextUnderIcon); // 设置图标在上，文字在下

	// 设置样式表，将图标和文字居中对齐
	QString styleSheet_ViewCode = "QToolButton {"
		"    icon-size: 64px 64px;"
		"    qproperty-toolButtonStyle: subcontrol-position: below center;"
		"}";

	toolButton_ViewCode->setStyleSheet(styleSheet_ViewCode);

	// 在首位置添加工具按钮
	ui->mainToolBar->insertWidget(ui->mainToolBar->actions().first() + 7, toolButton_ViewCode);

	ViewCodeDialog = new ViewCode(this);
	ViewCodeDialog->setWindowTitle("View Code");
	QIcon windowIcon_ViewCodeDialog(":/images/images/ViewCode.jpg");
	this->setWindowIcon(windowIcon_ViewCodeDialog);

	connect(actionViewCode, &QAction::triggered, this, &MyMainWindow::openViewCodeDialog);

	//OpenObject、RemoveHighlighting
		// 创建一个下拉框
	QComboBox* comboBox_OpenRemove = new QComboBox(this);

	// 添加选项及其图标和文本
	comboBox_OpenRemove->addItem(QIcon(":/images/images/OpenObject.jpg"), "Open Report");
	comboBox_OpenRemove->addItem(QIcon(":/images/images/ReportOptions.jpg"), "Report Options");

	// 设置下拉框的样式
	comboBox_OpenRemove->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
	comboBox_OpenRemove->setFixedHeight(comboBox_OpenRemove->sizeHint().height());

	// 创建第二个垂直分布的动作
	QToolButton* toolButton_OpenRemove = new QToolButton(this);
	toolButton_OpenRemove->setIcon(QIcon(":/images/images/RemoveHighlighting.jpg"));
	toolButton_OpenRemove->setText("Remove Highlighting");
	toolButton_OpenRemove->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

	// 创建一个垂直布局管理器
	QVBoxLayout* layout_OpenRemove = new QVBoxLayout;
	layout_OpenRemove->addWidget(comboBox_OpenRemove);
	layout_OpenRemove->addWidget(toolButton_OpenRemove);

	// 创建一个小部件，并将布局管理器设置为其布局
	QWidget* widget_OpenRemove = new QWidget(this);
	widget_OpenRemove->setLayout(layout_OpenRemove);

	// 将小部件添加到工具栏中
	ui->mainToolBar->addWidget(widget_OpenRemove);

//Share
	QWidget* toolWidget_Share = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_Share = new QVBoxLayout(toolWidget_Share);
	layout_Share->setContentsMargins(0, 0, 0, 0);
	layout_Share->setSpacing(0);

	// 图标大小
	QToolButton* toolButton_Share = new QToolButton(toolWidget_Share);
	QIcon icon_Share(":/images/images/Share.jpg");
	QPixmap pixmap_Share = icon_Share.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_Share = pixmap_Share.scaled(QSize(40, 40), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_Share->setIcon(QIcon(scaledPixmap_Share));
	toolButton_Share->setIconSize(scaledPixmap_Share.size());
	toolButton_Share->setFixedSize(scaledPixmap_Share.size());

	// 创建一个下拉框
	QComboBox* comboBox_Share = new QComboBox(toolWidget_Share);
	comboBox_Share->setFixedWidth(55); // 设置为所需的宽度

	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_Share->addItem("Share");
	comboBox_Share->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_Share->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标
	comboBox_Share->addItem(QIcon(":/images/images/GeneratedProtectedModel.jpg"), "Generate Protected Model");
	comboBox_Share->addItem(QIcon(":/images/images/GPMFSMB.jpg"), "Generate Protected Model From Selected Model Block");

	// 自定义委托用于渲染下拉框中的选项
	QStyledItemDelegate* delegate_Share = new QStyledItemDelegate(comboBox_Share);
	comboBox_Share->setItemDelegate(delegate_Share);

	// 将工具栏按钮和下拉框添加到布局管理器中
	layout_Share->addWidget(toolButton_Share, 0, Qt::AlignHCenter);
	layout_Share->addWidget(comboBox_Share, 0, Qt::AlignHCenter);

	// 将工具栏小部件添加到工具栏中
	ui->mainToolBar->addWidget(toolWidget_Share);

	ShareDialog1 = new ShareDialog(this);
	ShareDialog1->setWindowTitle("Generate Protected Model");
	QIcon windowIcon_Share(":/images/images/sim.jpg");
	this->setWindowIcon(windowIcon_Share);

	connect(toolButton_Share, &QToolButton::clicked, this, &MyMainWindow::showShareDialog);
	connect(comboBox_Share, SIGNAL(activated(int)), this, SLOT(onShareSelected(int)));

//分隔符
	QAction* separatorAction1 = ui->mainToolBar->addSeparator();
	QAction* actionBeforeSeparator1 = ui->mainToolBar->actions().at(1);  
	ui->mainToolBar->insertAction(actionBeforeSeparator1, separatorAction1);

	QAction* separatorAction2 = ui->mainToolBar->addSeparator();
	QAction* actionBeforeSeparator2 = ui->mainToolBar->actions().at(3);
	ui->mainToolBar->insertAction(actionBeforeSeparator2, separatorAction2);

	QAction* separatorAction3 = ui->mainToolBar->addSeparator();
	QAction* actionBeforeSeparator3 = ui->mainToolBar->actions().at(7);
	ui->mainToolBar->insertAction(actionBeforeSeparator3, separatorAction3);

	QAction* separatorAction4 = ui->mainToolBar->addSeparator();
	QAction* actionBeforeSeparator4 = ui->mainToolBar->actions().at(10);
	ui->mainToolBar->insertAction(actionBeforeSeparator4, separatorAction4);

	QAction* separatorAction5 = ui->mainToolBar->addSeparator();
	QAction* actionBeforeSeparator5 = ui->mainToolBar->actions().at(13);
	ui->mainToolBar->insertAction(actionBeforeSeparator5, separatorAction5);

	QAction* separatorAction6 = ui->mainToolBar->addSeparator();
	QAction* actionBeforeSeparator6 = ui->mainToolBar->actions().at(15);
	ui->mainToolBar->insertAction(actionBeforeSeparator6, separatorAction6);


}

MyMainWindow::~MyMainWindow()
{}



void MyMainWindow::openAUTOSARDialog()
{
	AUTOSARDialog1->show();
}

void MyMainWindow::openQuickStartDialog()
{
	QuickStartDialog->show();
}

void MyMainWindow::showCodeAdvisorDialog()
{
	CodeAdvisorDialog->show();
}

void MyMainWindow::onCodeAdvisorSelected(int index)
{
	if (index == 1) CodeAdvisorDialog->show();
}

void MyMainWindow::showSettingsDialog()
{
	SettingsDialog->show();
}

void MyMainWindow::onSettingsSelected(int index)
{
	if (index == 1) SettingsDialog->show();
}

void MyMainWindow::openCodeInterfaceDialog()
{
	CodeInterfaceDialog->show();
}

void MyMainWindow::onCodeForSelected(int index)
{
	if (index == 0) CodeForDialog->show();
}

void MyMainWindow::showGenerateCodeDialog()
{
	GenerateCodeDialog->show();
}

void MyMainWindow::onGenerateCodeSelected(int index)
{
	if (index == 1) GenerateCodeDialog->show();
}

void MyMainWindow::openViewCodeDialog()
{
	ViewCodeDialog->show();
}

void MyMainWindow::showShareDialog()
{
	ShareDialog1->show();
}

void MyMainWindow::onShareSelected(int index)
{
	if (index == 1) ShareDialog1->show();
}