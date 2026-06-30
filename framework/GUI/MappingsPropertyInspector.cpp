#include "MappingsPropertyInspector.h"
#include <QTabWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QDoubleValidator>
#include <QPixmap>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QDoubleSpinBox>
#include <QDebug>
#include <QComboBox>
#include <QCheckBox>

MappingsPropertyInspector::MappingsPropertyInspector(QWidget *parent)
	: QDialog(parent), Properties_General_List(0), Properties_ExternalData_List(0), Properties_Callbacks_List(0)
{
	ui.setupUi(this);

	// 把默认的"?"改为“最小化”、“最大化”
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);
	
	QTabWidget* tabWidget = new QTabWidget(this);

	tabPage_Properties = new QWidget();
	tabWidget->addTab(tabPage_Properties, "Properties");

	QWidget* tabPage_Info = new QWidget();
	tabWidget->addTab(tabPage_Info, "Info");

	QWidget* tabPage_Execution = new QWidget();
	tabWidget->addTab(tabPage_Execution, "Execution");

	tabWidget->setCurrentIndex(0);
	showProperties();

	QVBoxLayout* mainLayout = new QVBoxLayout(this);
	mainLayout->addWidget(tabWidget);
	setLayout(mainLayout);
	

	connect(tabWidget, &QTabWidget::currentChanged, this, &MappingsPropertyInspector::tabChanged);

}

MappingsPropertyInspector::~MappingsPropertyInspector()
{}

void MappingsPropertyInspector::tabChanged(int index)
{
	if (index == 0) showProperties();
	//else if (index==1) showInfo();
	//else if (index==1) showExecution();
}



void MappingsPropertyInspector::showProperties()
{
	// General Widget，表示的是General的界面
	Properties_General_Button = new LockerButton;
	Properties_General_Button->setObjectName("LockerButton");
	Properties_General_Button->SetTextLabel(u8"General");
	Properties_General_Button->SetImageLabel(QPixmap(":/images/images/shrinking.png"));
	Properties_General_Button->setStyleSheet("#LockerButton{background-color:transparent}"
		"#LockerButton:hover{background-color:rgba(195,195,195,0.4)}"
		"#LockerButton:pressed{background-color:rgba(127,127,127,0.4)}");
	Properties_General_Widget = new QWidget;
	Properties_General_Widget->setParent(tabPage_Properties);
	Properties_General_Widget->setFixedHeight(100);
	Properties_General_Widget->setVisible(false);
	QLabel* Properties_General_Label = Properties_General_Button->GetTextHandle();
	Properties_General_Label->setStyleSheet("QLabel{color: rgba(0, 0, 0, 1); font-weight: bold; font-family: '微软雅黑'; font-size: 10pt;}");


	QLabel* Label_General_Name = new QLabel(u8"Name:");
	QLineEdit* Edit_General_Name = new QLineEdit;
	Edit_General_Name->setText("test");
	QLabel* Label_General_SourceFie1 = new QLabel(u8"Source File:");
	QLabel* Label_General_SourceFie2 = new QLabel(u8"E:\\autosardemo\\test.slx");
	QLabel* Label_General_SLXCompression = new QLabel(u8"SLX Compression:");
	QComboBox *ComboBox_General_SLXCompression = new QComboBox(this);
	ComboBox_General_SLXCompression->addItem("Normal");
	ComboBox_General_SLXCompression->addItem("选项2");
	ComboBox_General_SLXCompression->addItem("选项3");
	ComboBox_General_SLXCompression->setCurrentIndex(0);

	QGridLayout* Properties_General_Layout = new QGridLayout;
	Properties_General_Layout->addWidget(Label_General_Name, 0, 0);
	Properties_General_Layout->addWidget(Edit_General_Name, 0, 1);
	Properties_General_Layout->addWidget(Label_General_SourceFie1, 1, 0);
	Properties_General_Layout->addWidget(Label_General_SourceFie2, 1, 1);
	Properties_General_Layout->addWidget(Label_General_SLXCompression, 2, 0);
	Properties_General_Layout->addWidget(ComboBox_General_SLXCompression, 2, 1);
	Properties_General_Widget->setLayout(Properties_General_Layout);




	// ExternalData Widget，表示的是External Data的界面
	Properties_ExternalData_Button = new LockerButton;
	Properties_ExternalData_Button->setObjectName("LockerButton");
	Properties_ExternalData_Button->SetTextLabel(u8"External Data");
	Properties_ExternalData_Button->SetImageLabel(QPixmap(":/images/images/shrinking.png"));
	Properties_ExternalData_Button->setStyleSheet("#LockerButton{background-color:transparent}"
		"#LockerButton:hover{background-color:rgba(195,195,195,0.4)}"
		"#LockerButton:pressed{background-color:rgba(127,127,127,0.4)}");
	Properties_ExternalData_Widget = new QWidget;
	Properties_ExternalData_Widget->setParent(tabPage_Properties);
	Properties_ExternalData_Widget->setFixedHeight(200);
	Properties_ExternalData_Widget->setVisible(false);
	QLabel* Properties_ExternalData_Label = Properties_ExternalData_Button->GetTextHandle();
	Properties_ExternalData_Label->setStyleSheet("QLabel{color: rgba(0, 0, 0, 1); font-weight: bold; font-family: '微软雅黑'; font-size: 10pt;}");

	QLabel* Label_ExternalData1 = new QLabel(u8"Design data are variables defined outside the model that parameterize the model and its blocks and signals.");
	Label_ExternalData1->setWordWrap(true);
	QLabel* Label_ExternalData2 = new QLabel(u8"Data Dictionary:");
	QHBoxLayout* Properties_ExternalData_Buttons = new QHBoxLayout;
	QPushButton* Button_ExternalData_Browse = new QPushButton(); Button_ExternalData_Browse->setText("Browse...");
	QPushButton* Button_ExternalData_New = new QPushButton(); Button_ExternalData_New->setText("New...");
	QPushButton* Button_ExternalData_Open = new QPushButton(); Button_ExternalData_Open->setText("Open");
	Button_ExternalData_Open->setEnabled(false);
	Properties_ExternalData_Buttons->addWidget(Button_ExternalData_Browse);
	Properties_ExternalData_Buttons->addWidget(Button_ExternalData_New);
	Properties_ExternalData_Buttons->addWidget(Button_ExternalData_Open);
	QLineEdit* Edit_ExternalData = new QLineEdit;
	QCheckBox* CheckBox_ExternalData = new QCheckBox();
	CheckBox_ExternalData->setText("Enable model accsee to base workspace");
	CheckBox_ExternalData->setChecked(true);
	QPushButton* Button_ExternalData_Migrate = new QPushButton(); Button_ExternalData_Migrate->setText("Migrate data...");

	QVBoxLayout* Properties_ExternalData_Layout = new QVBoxLayout;
	Properties_ExternalData_Layout->addWidget(Label_ExternalData1);
	Properties_ExternalData_Layout->addWidget(Label_ExternalData2);
	Properties_ExternalData_Layout->addLayout(Properties_ExternalData_Buttons);
	Properties_ExternalData_Layout->addWidget(Edit_ExternalData);
	Properties_ExternalData_Layout->addWidget(CheckBox_ExternalData);
	Properties_ExternalData_Layout->addWidget(Button_ExternalData_Migrate);
	Properties_ExternalData_Widget->setLayout(Properties_ExternalData_Layout);

	// Callbacks Widget，表示的是Callbacks的界面
	Properties_Callbacks_Button = new LockerButton;
	Properties_Callbacks_Button->setObjectName("LockerButton");
	Properties_Callbacks_Button->SetTextLabel(u8"Callbacks");
	Properties_Callbacks_Button->SetImageLabel(QPixmap(":/images/images/shrinking.png"));
	Properties_Callbacks_Button->setStyleSheet("#LockerButton{background-color:transparent}"
		"#LockerButton:hover{background-color:rgba(195,195,195,0.4)}"
		"#LockerButton:pressed{background-color:rgba(127,127,127,0.4)}");
	Properties_Callbacks_Widget = new QWidget;
	Properties_Callbacks_Widget->setParent(tabPage_Properties);
	Properties_Callbacks_Widget->setFixedHeight(200);
	Properties_Callbacks_Widget->setVisible(false);
	QLabel* Properties_Callbacks_Label = Properties_Callbacks_Button->GetTextHandle();
	Properties_Callbacks_Label->setStyleSheet("QLabel{color: rgba(0, 0, 0, 1); font-weight: bold; font-family: '微软雅黑'; font-size: 10pt;}");

	QComboBox *ComboBox_Callbacks_SLXCompression = new QComboBox(this);
	ComboBox_Callbacks_SLXCompression->addItem("PostLoadFcn");
	ComboBox_Callbacks_SLXCompression->addItem("选项2");
	ComboBox_Callbacks_SLXCompression->addItem("选项3");
	ComboBox_Callbacks_SLXCompression->setCurrentIndex(0);
	QLineEdit* Edit_SLXCompression = new QLineEdit; Edit_SLXCompression->setFixedHeight(150);
	
	QVBoxLayout* Properties_Callbacks_Layout = new QVBoxLayout;
	Properties_Callbacks_Layout->addWidget(ComboBox_Callbacks_SLXCompression);
	Properties_Callbacks_Layout->addWidget(Edit_SLXCompression);
	Properties_Callbacks_Widget->setLayout(Properties_Callbacks_Layout);

	//总分布
	QVBoxLayout* Properties_Layout = new QVBoxLayout;
	Properties_Layout->addWidget(Properties_General_Button);
	Properties_Layout->addWidget(Properties_General_Widget);
	Properties_Layout->addWidget(Properties_ExternalData_Button);
	Properties_Layout->addWidget(Properties_ExternalData_Widget);
	Properties_Layout->addWidget(Properties_Callbacks_Button);
	Properties_Layout->addWidget(Properties_Callbacks_Widget);
	Properties_Layout->addStretch();
	Properties_Layout->setMargin(0);
	Properties_Layout->setSpacing(0);
	tabPage_Properties->setLayout(Properties_Layout);

	connect(Properties_General_Button, &LockerButton::clicked, [this](bool) {
		if (Properties_General_List % 2)
		{
			Properties_General_Button->SetImageLabel(QPixmap(":/images/images/shrinking.png"));
			Properties_General_Widget->setVisible(false);
		}
		else
		{
			Properties_General_Button->SetImageLabel(QPixmap(":/images/images/expanding.png"));
			Properties_General_Widget->setVisible(true);
		}
		Properties_General_List++; });

	connect(Properties_ExternalData_Button, &LockerButton::clicked, [this](bool) {
		if (Properties_ExternalData_List % 2)
		{
			Properties_ExternalData_Button->SetImageLabel(QPixmap(":/images/images/shrinking.png"));
			Properties_ExternalData_Widget->setVisible(false);
		}
		else
		{
			Properties_ExternalData_Button->SetImageLabel(QPixmap(":/images/images/expanding.png"));
			Properties_ExternalData_Widget->setVisible(true);
		}
		Properties_ExternalData_List++; });

	connect(Properties_Callbacks_Button, &LockerButton::clicked, [this](bool) {
		if (Properties_Callbacks_List % 2)
		{
			Properties_Callbacks_Button->SetImageLabel(QPixmap(":/images/images/shrinking.png"));
			Properties_Callbacks_Widget->setVisible(false);
		}
		else
		{
			Properties_Callbacks_Button->SetImageLabel(QPixmap(":/images/images/expanding.png"));
			Properties_Callbacks_Widget->setVisible(true);
		}
		Properties_Callbacks_List++; });
}
