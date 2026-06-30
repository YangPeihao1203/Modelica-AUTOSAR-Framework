#include"ui_MyMainWindow.h"
#include "MyMainWindow.h"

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
#include <QResizeEvent>
#include <QMoveEvent>
#include <QFileDialog>

#include "utils.h"
#include "tinyxml2.h"
#include "autosar_configuration_class.h"
#include "Util4ConfigXML.h"
#include<Python.h>
#include"Util4ConfigXML.h"

MyMainWindow::MyMainWindow(QWidget *parent)
	: QMainWindow(parent)
	, ui(new Ui::MyMainWindow1)
{
	SetUpUI();
	InitConnections();
}

MyMainWindow::~MyMainWindow() {}

void MyMainWindow::SetUpUI()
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

	SetUpUI_AUTOSAR();
	SetUpUI_QuickStart();
	SetUpUI_CodeAdvisor();
	SetUpUI_Settings();
	SetUpUI_CodeInterface();
	SetUpUI_CodeFor();
	SetUpUI_GenerateCode();
	SetUpUI_ViewCode();
	SetUpUI_OpenObject_RemoveHighlighting();
	SetUpUI_Share();
	SetUpUI_addSeparator();
}

void MyMainWindow::InitConnections()
{
	connect(actionAUTOSAR_C, &QAction::triggered, this, &MyMainWindow::openAUTOSARDialog);
	connect(actionQuickStart, &QAction::triggered, this, &MyMainWindow::openQuickStartDialog);
	connect(toolButton_CodeAdvisor, &QToolButton::clicked, this, &MyMainWindow::showCodeAdvisorDialog);
	connect(comboBox_CodeAdvisor, SIGNAL(activated(int)), this, SLOT(onCodeAdvisorSelected(int)));
	connect(toolButton_Settings, &QToolButton::clicked, this, &MyMainWindow::showSettingsDialog);
	connect(comboBox_Settings, SIGNAL(activated(int)), this, SLOT(onSettingsSelected(int)));
	connect(comboBox_CodeInterface, QOverload<int>::of(&QComboBox::activated), this, &MyMainWindow::onCodeInterfaceSelected);
	connect(comboBox_CodeFor, SIGNAL(activated(int)), this, SLOT(onCodeForSelected(int)));
	connect(toolButton_GenerateCode, &QToolButton::clicked, this, &MyMainWindow::showGenerateCodeDialog);
	connect(comboBox_GenerateCode, SIGNAL(activated(int)), this, SLOT(onGenerateCodeSelected(int)));
	connect(actionViewCode, &QAction::triggered, this, &MyMainWindow::showViewCodeDialog);
	connect(toolButton_Share, &QToolButton::clicked, this, &MyMainWindow::showShareDialog);
	connect(comboBox_Share, SIGNAL(activated(int)), this, SLOT(onShareSelected(int)));

	//connect(MappingsSWComponentDlg, &MappingsSWComponent::Configurate_Clicked_Done, this, &MyMainWindow::showDictionary);

}

//初始化工具栏
void MyMainWindow::SetUpUI_AUTOSAR()
{
	actionAUTOSAR_C = new QAction(this);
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
}

void MyMainWindow::SetUpUI_QuickStart()
{
	actionQuickStart = new QAction(this);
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
}

void MyMainWindow::SetUpUI_CodeAdvisor()
{
	QWidget* toolWidget_CodeAdvisor = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_CodeAdvisor = new QVBoxLayout(toolWidget_CodeAdvisor);
	layout_CodeAdvisor->setContentsMargins(0, 0, 0, 0);
	layout_CodeAdvisor->setSpacing(0);

	// 图标大小
	toolButton_CodeAdvisor = new QToolButton(toolWidget_CodeAdvisor);
	QIcon icon_CodeAdvisor(":/images/images/code.jpg");
	QPixmap pixmap_CodeAdvisor = icon_CodeAdvisor.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_CodeAdvisor = pixmap_CodeAdvisor.scaled(QSize(40, 40), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_CodeAdvisor->setIcon(QIcon(scaledPixmap_CodeAdvisor));
	toolButton_CodeAdvisor->setIconSize(scaledPixmap_CodeAdvisor.size());
	toolButton_CodeAdvisor->setFixedSize(scaledPixmap_CodeAdvisor.size());

	// 创建一个下拉框
	comboBox_CodeAdvisor = new QComboBox(toolWidget_CodeAdvisor);
	comboBox_CodeAdvisor->setFixedWidth(135); // 设置为所需的宽度

	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_CodeAdvisor->addItem("C/C++ Code Advisor");
	comboBox_CodeAdvisor->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_CodeAdvisor->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标，并在每个选项中添加"11"
	comboBox_CodeAdvisor->addItem(QIcon(":/images/images/code.jpg"), "C/C++ Code Advisor");
	comboBox_CodeAdvisor->addItem(QIcon(":/images/images/interface.jpg"), "AUTOSAR Dictionary");

	// 获取下拉框的视图
	QListView* listView_CodeAdvisor = qobject_cast<QListView*>(comboBox_CodeAdvisor->view());

	// 获取最大文本宽度
	QComboBox* tmp = comboBox_CodeAdvisor;
	QFontMetrics fontMetrics(tmp->font());
	int maxWidth = 0;
	for (int i = 0; i < tmp->count(); ++i) {
		int textWidth = fontMetrics.width(tmp->itemText(i));
		if (i == 0) tmp->setFixedWidth(textWidth + 50); // 设置为所需的宽度
		maxWidth = qMax(maxWidth, textWidth);
	}
	// 设置视图的固定宽度，确保足够容纳所有选项的文本
	if (listView_CodeAdvisor) listView_CodeAdvisor->setFixedWidth(maxWidth + 35);

	// 自定义委托用于渲染下拉框中的选项
	QStyledItemDelegate* delegate_CodeAdvisor = new QStyledItemDelegate(comboBox_CodeAdvisor);
	comboBox_CodeAdvisor->setItemDelegate(delegate_CodeAdvisor);
	qDebug() << comboBox_CodeAdvisor->size();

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
}

void MyMainWindow::SetUpUI_Settings()
{
	QWidget* toolWidget_Settings = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_Settings = new QVBoxLayout(toolWidget_Settings);
	layout_Settings->setContentsMargins(0, 0, 0, 0);
	layout_Settings->setSpacing(0);

	// 图标大小
	toolButton_Settings = new QToolButton(toolWidget_Settings);
	QIcon icon_Settings(":/images/images/settings.jpg");
	QPixmap pixmap_Settings = icon_Settings.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_Settings = pixmap_Settings.scaled(QSize(40, 40), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_Settings->setIcon(QIcon(scaledPixmap_Settings));
	toolButton_Settings->setIconSize(scaledPixmap_Settings.size());
	toolButton_Settings->setFixedSize(scaledPixmap_Settings.size());

	// 创建一个下拉框
	comboBox_Settings = new QComboBox(toolWidget_Settings);
	comboBox_Settings->setFixedWidth(75); // 设置为所需的宽度

	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_Settings->addItem("Settings");
	comboBox_Settings->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_Settings->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标
	comboBox_Settings->addItem(QIcon(":/images/images/settings.jpg"), "C/C++ code generation settings");
	comboBox_Settings->addItem(QIcon(":/images/images/Hardware.jpg"), "Hardware Implementation");

	// 获取下拉框的视图
	QListView* listView_Settings = qobject_cast<QListView*>(comboBox_Settings->view());

	// 获取最大文本宽度
	QComboBox* tmp = comboBox_Settings;
	QFontMetrics fontMetrics(tmp->font());
	int maxWidth = 0;
	for (int i = 0; i < tmp->count(); ++i) {
		int textWidth = fontMetrics.width(tmp->itemText(i));
		if (i == 0) tmp->setFixedWidth(textWidth + 35); // 设置为所需的宽度
		maxWidth = qMax(maxWidth, textWidth);
	}
	// 设置视图的固定宽度，确保足够容纳所有选项的文本
	if (listView_Settings) listView_Settings->setFixedWidth(maxWidth + 50);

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
}

void MyMainWindow::SetUpUI_CodeInterface()
{
	QWidget* toolWidget_CodeInterface = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_CodeInterface = new QVBoxLayout(toolWidget_CodeInterface);
	layout_CodeInterface->setContentsMargins(0, 0, 0, 0);
	layout_CodeInterface->setSpacing(0);

	// 图标大小
	QToolButton* toolButton_CodeInterface = new QToolButton(toolWidget_CodeInterface);
	QIcon icon_CodeInterface(":/images/images/interface.jpg");
	QPixmap pixmap_CodeInterface = icon_CodeInterface.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_CodeInterface = pixmap_CodeInterface.scaled(QSize(40, 450), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_CodeInterface->setIcon(QIcon(scaledPixmap_CodeInterface));
	toolButton_CodeInterface->setIconSize(scaledPixmap_CodeInterface.size());
	toolButton_CodeInterface->setFixedSize(scaledPixmap_CodeInterface.size());
	toolButton_CodeInterface->setFixedSize(QSize(40, 40));
	qDebug() << toolButton_CodeInterface->size();
	// 创建一个下拉框
	comboBox_CodeInterface = new QComboBox(toolWidget_CodeInterface);


	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_CodeInterface->addItem("CodeInterface");
	comboBox_CodeInterface->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_CodeInterface->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标
	comboBox_CodeInterface->addItem(QIcon(":/images/images/IndividualElement.jpg"), "Individual Element Code Mappings");
	comboBox_CodeInterface->addItem(QIcon(":/images/images/AUTOSARDictionary.jpg"), "AUTOSAR Dictionary");

	// 获取下拉框的视图
	QListView* listView_CodeInterface = qobject_cast<QListView*>(comboBox_CodeInterface->view());

	// 获取最大文本宽度
	QComboBox* tmp = comboBox_CodeInterface;
	QFontMetrics fontMetrics(tmp->font());
	int maxWidth = 0;
	for (int i = 0; i < tmp->count(); ++i) {
		int textWidth = fontMetrics.width(tmp->itemText(i));
		if (i == 0) tmp->setFixedWidth(textWidth + 35); // 设置为所需的宽度
		maxWidth = qMax(maxWidth, textWidth);
	}
	// 设置视图的固定宽度，确保足够容纳所有选项的文本
	if (listView_CodeInterface) listView_CodeInterface->setFixedWidth(maxWidth + 50);

	// 自定义委托用于渲染下拉框中的选项
	QStyledItemDelegate* delegate_CodeInterface = new QStyledItemDelegate(comboBox_CodeInterface);
	comboBox_CodeInterface->setItemDelegate(delegate_CodeInterface);

	// 将工具栏按钮和下拉框添加到布局管理器中
	layout_CodeInterface->addWidget(toolButton_CodeInterface, 0, Qt::AlignHCenter);
	layout_CodeInterface->addWidget(comboBox_CodeInterface, 0, Qt::AlignHCenter);
	qDebug() << comboBox_CodeInterface->size();

	// 将工具栏小部件添加到工具栏中
	ui->mainToolBar->addWidget(toolWidget_CodeInterface);

	//MappingsPropertyInspectorDlg = new MappingsPropertyInspector(this);
	//MappingsPropertyInspectorDlg->setWindowTitle("Property Inspector");

	//MappingsSWComponentDlg = new MappingsSWComponent(this);
	//MappingsSWComponentDlg->setWindowTitle("Code Mappings - AUTOSAR SW Component");

	AUTOSARDictionaryDialog = new AUTOSARDictionaryDlg(this);
	AUTOSARDictionaryDialog->setWindowTitle("AUTOSAR Dictionary");
	QIcon windowIcon_AUTOSARDictionary(":/images/images/AUTOSARDictionary.jpg");
	this->setWindowIcon(windowIcon_AUTOSARDictionary);

}

void MyMainWindow::SetUpUI_CodeFor()
{
	// 创建一个自定义的工具栏小部件
	QWidget *tWidget_CodeFor = new QWidget(this);

	// 创建一个垂直布局管理器
	QVBoxLayout *layout_CodeFor = new QVBoxLayout(tWidget_CodeFor);
	layout_CodeFor->setContentsMargins(0, 0, 0, 4);
	layout_CodeFor->setSpacing(0);




	// 创建一个标签
	QLabel *label_CodeFor = new QLabel("Code for:", tWidget_CodeFor);
	QFontMetrics fontMetrics(label_CodeFor->font());
	int width = fontMetrics.width("Code for");
	label_CodeFor->setFixedSize(QSize(width + 5, 40));

	// 创建一个下拉框
	comboBox_CodeFor = new QComboBox(tWidget_CodeFor);
	Util4ConfigXML util4ConfigXML;
	QString nameFor = QString::fromStdString(util4ConfigXML.getModelicaName());
	QFontMetrics fontMetrics1(comboBox_CodeFor->font());
	comboBox_CodeFor->addItem(nameFor);
	comboBox_CodeFor->setFixedWidth(fontMetrics1.width(nameFor) + 35); // 设置为所需的宽度

	// 将标签和下拉框添加到布局管理器中
	layout_CodeFor->addWidget(label_CodeFor);
	layout_CodeFor->addWidget(comboBox_CodeFor);


	qDebug() << comboBox_CodeFor->size();

	// 将工具栏小部件添加到工具栏中
	ui->mainToolBar->addWidget(tWidget_CodeFor);

	CodeForDialog = new CodeFor(this);
	CodeForDialog->setWindowTitle("Code for");
	QIcon windowIcon_CodeFor(":/images/images/code.jpg");
	this->setWindowIcon(windowIcon_CodeFor);

}
void MyMainWindow::SetUpUI_GenerateCode()
{
	QWidget* toolWidget_GenerateCode = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_GenerateCode = new QVBoxLayout(toolWidget_GenerateCode);
	layout_GenerateCode->setContentsMargins(0, 0, 0, 0);
	layout_GenerateCode->setSpacing(0);

	// 图标大小
	toolButton_GenerateCode = new QToolButton(toolWidget_GenerateCode);
	QIcon icon_GenerateCode(":/images/images/GenerateCode.jpg");
	QPixmap pixmap_GenerateCode = icon_GenerateCode.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_GenerateCode = pixmap_GenerateCode.scaled(QSize(40, 40), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_GenerateCode->setIcon(QIcon(scaledPixmap_GenerateCode));
	toolButton_GenerateCode->setIconSize(scaledPixmap_GenerateCode.size());
	toolButton_GenerateCode->setFixedSize(scaledPixmap_GenerateCode.size());

	// 创建一个下拉框
	comboBox_GenerateCode = new QComboBox(toolWidget_GenerateCode);
	comboBox_GenerateCode->setFixedWidth(73); // 设置为所需的宽度

	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_GenerateCode->addItem("Generate Code");
	comboBox_GenerateCode->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_GenerateCode->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标
	comboBox_GenerateCode->addItem(QIcon(":/images/images/GenerateCode.jpg"), "Build");
	comboBox_GenerateCode->addItem(QIcon(":/images/images/GenerateCode.jpg"), "Generate Code");
	// 获取下拉框的视图
	QListView* listView_GenerateCode = qobject_cast<QListView*>(comboBox_GenerateCode->view());

	// 获取最大文本宽度
	QComboBox* tmp = comboBox_GenerateCode;
	QFontMetrics fontMetrics(tmp->font());
	int maxWidth = 0;
	for (int i = 0; i < tmp->count(); ++i) {
		int textWidth = fontMetrics.width(tmp->itemText(i));
		if (i == 0) tmp->setFixedWidth(textWidth + 35); // 设置为所需的宽度
		maxWidth = qMax(maxWidth, textWidth);
	}
	// 设置视图的固定宽度，确保足够容纳所有选项的文本
	if (listView_GenerateCode) listView_GenerateCode->setFixedWidth(maxWidth + 50);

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

}

void MyMainWindow::SetUpUI_ViewCode()
{
	actionViewCode = new QAction(this);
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

	// 添加工具按钮
	ui->mainToolBar->insertWidget(ui->mainToolBar->actions().first() + 7, toolButton_ViewCode);

	ViewCodeDialog = new ViewCode(this);
	ViewCodeDialog->setWindowTitle("View Code");
	QIcon windowIcon_ViewCodeDialog(":/images/images/ViewCode.jpg");
	this->setWindowIcon(windowIcon_ViewCodeDialog);

}

void MyMainWindow::SetUpUI_OpenObject_RemoveHighlighting()
{
	// 创建一个下拉框
	QComboBox* comboBox_OpenRemove = new QComboBox(this);

	// 添加选项及其图标和文本
	comboBox_OpenRemove->addItem(QIcon(":/images/images/OpenObject.jpg"), "Open Report");
	comboBox_OpenRemove->addItem(QIcon(":/images/images/ReportOptions.jpg"), "Report Options");

	// 获取下拉框的视图
	QListView* listView_OpenRemove = qobject_cast<QListView*>(comboBox_OpenRemove->view());

	// 获取最大文本宽度
	QComboBox* tmp = comboBox_OpenRemove;
	QFontMetrics fontMetrics(tmp->font());
	int maxWidth = 0;
	for (int i = 0; i < tmp->count(); ++i) {
		int textWidth = fontMetrics.width(tmp->itemText(i));
		if (i == 0) tmp->setFixedWidth(textWidth + 60); // 设置为所需的宽度
		maxWidth = qMax(maxWidth, textWidth);
	}
	// 设置视图的固定宽度，确保足够容纳所有选项的文本
	if (listView_OpenRemove) listView_OpenRemove->setFixedWidth(maxWidth + 50);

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
}

void MyMainWindow::SetUpUI_Share()
{
	QWidget* toolWidget_Share = new QWidget(this);

	// 创建一个布局管理器，用于在工具栏小部件上布局图标和下拉框
	QVBoxLayout* layout_Share = new QVBoxLayout(toolWidget_Share);
	layout_Share->setContentsMargins(0, 0, 0, 0);
	layout_Share->setSpacing(0);

	// 图标大小
	toolButton_Share = new QToolButton(toolWidget_Share);
	QIcon icon_Share(":/images/images/Share.jpg");
	QPixmap pixmap_Share = icon_Share.pixmap(QSize(40, 40));
	QPixmap scaledPixmap_Share = pixmap_Share.scaled(QSize(40, 40), Qt::KeepAspectRatio, Qt::SmoothTransformation);
	toolButton_Share->setIcon(QIcon(scaledPixmap_Share));
	toolButton_Share->setIconSize(scaledPixmap_Share.size());
	toolButton_Share->setFixedSize(scaledPixmap_Share.size());

	// 创建一个下拉框
	comboBox_Share = new QComboBox(toolWidget_Share);
	comboBox_Share->setFixedWidth(55); // 设置为所需的宽度

	// 添加默认显示文本作为第一项，并设置为不可见
	comboBox_Share->addItem("Share");
	comboBox_Share->setItemData(0, QVariant(QColor(Qt::transparent)), Qt::BackgroundRole);
	comboBox_Share->setItemData(0, QSize(0, 0), Qt::SizeHintRole);

	// 添加其他选项及其图标
	comboBox_Share->addItem(QIcon(":/images/images/GeneratedProtectedModel.jpg"), "Generate Protected Model");
	comboBox_Share->addItem(QIcon(":/images/images/GPMFSMB.jpg"), "Generate Protected Model From Selected Model Block");

	// 获取下拉框的视图
	QListView* listView_Share = qobject_cast<QListView*>(comboBox_Share->view());

	// 获取最大文本宽度
	QComboBox* tmp = comboBox_Share;
	QFontMetrics fontMetrics(tmp->font());
	int maxWidth = 0;
	for (int i = 0; i < tmp->count(); ++i) {
		int textWidth = fontMetrics.width(tmp->itemText(i));
		if (i == 0) tmp->setFixedWidth(textWidth + 35); // 设置为所需的宽度
		maxWidth = qMax(maxWidth, textWidth);
	}
	// 设置视图的固定宽度，确保足够容纳所有选项的文本
	if (listView_Share) listView_Share->setFixedWidth(maxWidth + 50);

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

}

void MyMainWindow::SetUpUI_addSeparator()
{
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

//显示窗口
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

void MyMainWindow::onCodeInterfaceSelected(int index)
{
	if (index == 1)
	{
		showMappings();
	}
	else if (index == 2)
	{
		showDictionary();
	}
}

void MyMainWindow::showMappings()
{
	//MappingsPropertyInspectorDlg->show();
	//MappingsSWComponentDlg->show();
	AUTOSARMappingByYang* autosarMappingByYang = new AUTOSARMappingByYang();
	autosarMappingByYang->show();
}

void MyMainWindow::showDictionary()
{
	//AUTOSARDictionaryDialog->show();
	AUTOSARDictionaryByYang* autosarDictionary = new AUTOSARDictionaryByYang();
	autosarDictionary->show();

}

// 当MyMainWindow关闭时，同时关闭MappingsSWComponentDlg窗口
void MyMainWindow::closeEvent(QCloseEvent *event)
{

	//MappingsPropertyInspectorDlg->close();
	//MappingsSWComponentDlg->close();
	event->accept();
}

void MyMainWindow::onCodeForSelected(int index)
{
	if (index == 0) CodeForDialog->show();
}

void MyMainWindow::showGenerateCodeDialog()
{
	//GenerateCodeDialog->show();
// 弹出文件夹选择框
	QFileDialog dialog;
	dialog.setWindowTitle(QObject::tr("select file path"));  // 使用tr()进行国际化
	dialog.setDirectory(QDir::homePath());
	QString selectedFolderPath = dialog.getExistingDirectory(nullptr, QObject::tr("select file path to export arxmls"), QDir::homePath());
	if (!selectedFolderPath.isEmpty()) {
		// 用户选择了文件夹，可以在这里使用selectedFolderPath
		qDebug() << "选择的文件夹路径：" << selectedFolderPath;
		Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
		string xmlConfigPath = util4ConfigXML->getWorkPath() + "\\" + util4ConfigXML->getNameXmlConfiguration();

		//Py_SetPythonHome(L"D:\\Program Files\\MWORKS SDK 2023a(vs2017)\\bin\\win_msvc2017x64\\Release\\..\\external\\Python36");
		string pythonExcutablePath = util4ConfigXML->getInstallFilePath() + "\\..\\external\\Python36";
		std::wstring pythonHomeWide(pythonExcutablePath.begin(), pythonExcutablePath.end());
		Py_SetPythonHome(const_cast<wchar_t*>(pythonHomeWide.c_str()));
		//Finalize();


		if (!Py_IsInitialized()) {
			Py_Initialize();
		}
		if (!Py_IsInitialized())
		{
			printf("初始化失败！");
			return;
		}
		// 导入Python模块
		PyObject* pName = PyUnicode_DecodeFSDefault("convertARXML.autosarXmlConvert");
		// pName = PyUnicode_DecodeFSDefault("os");
		PyObject* pModule = PyImport_Import(pName);
		Py_XDECREF(pName);
		if (pModule != NULL) {
			// 获取Python函数对象
			PyObject* pFunc = PyObject_GetAttrString(pModule, "convertConfigXml2ARXMLFiles");

			if (PyCallable_Check(pFunc)) {
				// 创建参数列表
				PyObject* pArgs = PyTuple_Pack(2, PyUnicode_DecodeFSDefault(xmlConfigPath.c_str()), PyUnicode_DecodeFSDefault(selectedFolderPath.toStdString().c_str()));

				// 调用Python函数
				PyObject* pValue = PyObject_CallObject(pFunc, pArgs);

				// 处理返回值
				if (pValue != NULL) {
					// 打印Python函数的返回值
					if (PyList_Check(pValue)) {
						for (Py_ssize_t i = 0; i < PyList_Size(pValue); i++) {
							PyObject* pItem = PyList_GetItem(pValue, i);
							if (PyUnicode_Check(pItem)) {
								const char* str = PyUnicode_AsUTF8(pItem);
								std::cout << str << std::endl;
							}
						}
					}
					Py_DECREF(pValue);
				}
				else {
					PyErr_Print();
				}
				Py_DECREF(pArgs);
			}
			else {
				PyErr_Print();
			}
			Py_DECREF(pFunc);
			Py_DECREF(pModule);
		}
		else {
			PyErr_Print();
		}




		ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
		modelicaInfo.generateInitTxt(util4ConfigXML->getWorkPath() + "\\.." + "\\AR\\temp\\initParam.txt");
		if (!Py_IsInitialized()) {
			Py_Initialize();
		}
		if (!Py_IsInitialized())
		{
			printf("初始化失败！");
			return;
		}
		string xMLName = util4ConfigXML->getNameXmlConfiguration();
		string moFilePath = modelicaInfo.getMoFilePath();
		string modelPath = modelicaInfo.getFullName();
		string sysplorerPath = util4ConfigXML->getInstallFilePath() + "\\..";
		pName = PyUnicode_DecodeFSDefault("CCodeGenerate.c_codegen");
		//PyObject* pName = PyUnicode_DecodeFSDefault("os");

		pModule = PyImport_Import(pName);
		Py_XDECREF(pName);
		if (pModule != NULL) {
			// 获取Python函数对象
			PyObject* pFunc = PyObject_GetAttrString(pModule, "c_code_gen");

			if (PyCallable_Check(pFunc)) {
				// 创建参数列表
				PyObject* pArgs = PyTuple_Pack(5, PyUnicode_DecodeFSDefault(xMLName.c_str()), PyUnicode_DecodeFSDefault(moFilePath.c_str()), PyUnicode_DecodeFSDefault(modelPath.c_str()), PyUnicode_DecodeFSDefault(sysplorerPath.c_str()), PyUnicode_DecodeFSDefault(selectedFolderPath.toStdString().c_str()));

				// 调用Python函数
				PyObject* pValue = PyObject_CallObject(pFunc, pArgs);

				// 处理返回值
				if (pValue != NULL) {
					// 打印Python函数的返回值
					if (PyList_Check(pValue)) {
						for (Py_ssize_t i = 0; i < PyList_Size(pValue); i++) {
							PyObject* pItem = PyList_GetItem(pValue, i);
							if (PyUnicode_Check(pItem)) {
								const char* str = PyUnicode_AsUTF8(pItem);
								std::cout << str << std::endl;
							}
						}
					}
					Py_DECREF(pValue);
				}
				else {
					PyErr_Print();
				}
				Py_DECREF(pArgs);
			}
			else {
				PyErr_Print();
			}
			Py_DECREF(pFunc);
			Py_DECREF(pModule);
		}
		else {
			PyErr_Print();
		}


	//	Py_Finalize();



	//	Py_Finalize();

		// 结束Python解释器
//		Py_Finalize();

	//	pythonExcutablePath = util4ConfigXML->getInstallFilePath() + "\\..\\external\\Python64";
	//	std::wstring pythonHomeWide2(pythonExcutablePath.begin(), pythonExcutablePath.end());
	//	Py_SetPythonHome(const_cast<wchar_t*>(pythonHomeWide2.c_str()));
		//  生成目标C代码
		// 第1个参数xml文件地址，第2个参数用户选择的路径，第3个参数模型名称
// 导入Python模块










	}
	else {
		// 用户取消了选择
		qDebug() << "用户取消选择文件夹";
	}
}

void MyMainWindow::onGenerateCodeSelected(int index)
{
	if (index == 1) GenerateCodeDialog->show();
}

void MyMainWindow::showViewCodeDialog()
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

void MyMainWindow::moveEvent(QMoveEvent* event)
{
	if (windowPosition != event->pos()) {
		windowPosition = event->pos();

		// 获取MyMainWindow的位置和大小信息  
		QRect mainWindowRect = this->geometry();
		int mainWindowWidth = mainWindowRect.width();
		int mainWindowHeight = mainWindowRect.height();
		int mainWindowRight = mainWindowRect.right();
		int mainWindowBottom = mainWindowRect.bottom();
		int menuHeight = 103;
		int PIwidth = 3; // PI的宽度占比  
		int SWCheight = 4; // SWC的高度占比  

		//MappingsPropertyInspectorDlg->setGeometry(mainWindowRight - mainWindowWidth / PIwidth, mainWindowBottom - mainWindowHeight + menuHeight, mainWindowWidth / PIwidth, mainWindowHeight - menuHeight);
		//MappingsSWComponentDlg->setGeometry(mainWindowRight - mainWindowWidth, mainWindowBottom - mainWindowHeight / SWCheight, mainWindowWidth * (PIwidth - 1) / PIwidth, mainWindowHeight / SWCheight);

	}
}

void MyMainWindow::resizeEvent(QResizeEvent* event)
{
	QMainWindow::resizeEvent(event);

	// 获取MyMainWindow的位置和大小信息  
	QRect mainWindowRect = this->geometry();
	int mainWindowWidth = mainWindowRect.width();
	int mainWindowHeight = mainWindowRect.height();
	int mainWindowRight = mainWindowRect.right();
	int mainWindowBottom = mainWindowRect.bottom();
	int menuHeight = 103;
	int PIwidth = 3; // PI的宽度占比  
	int SWCheight = 4; // SWC的高度占比  

	//MappingsPropertyInspectorDlg->setGeometry(mainWindowRight - mainWindowWidth / PIwidth, mainWindowBottom - mainWindowHeight + menuHeight, mainWindowWidth / PIwidth, mainWindowHeight - menuHeight);
	//MappingsSWComponentDlg->setGeometry(mainWindowRight - mainWindowWidth, mainWindowBottom - mainWindowHeight / SWCheight, mainWindowWidth * (PIwidth - 1) / PIwidth, mainWindowHeight / SWCheight);

}

