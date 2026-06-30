#include "QuickStart.h"
#include "ui_QuickStart.h"
#include<QInputDialog>
#include<QToolButton>
#include<QMenu>

QuickStart::QuickStart(QWidget *parent)
	: QDialog(parent),
	ui(new Ui::Welcome)
{
	ui->setupUi(this);

	//把默认的"?"改为“最小化”、“最大化”
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

	stackedWidget = ui->stackedWidget;
	ui->stackedWidget->setCurrentIndex(0);
	ui->backButton->setVisible(false);

	//消除gruopbox的边框
	ui->groupBox->setStyleSheet("QGroupBox { border: none; }");
	ui->groupBox_2->setStyleSheet("QGroupBox { border: none; }");
	ui->groupBox_3->setStyleSheet("QGroupBox { border: none; }");
	ui->groupBox_4->setStyleSheet("QGroupBox { border: none; }");
	ui->groupBox_5->setStyleSheet("QGroupBox { border: none; }");

	//默认初始选择一个选项
	ui->radioButton->setChecked(true);
	ui->radioButton_3->setChecked(true);
	ui->radioButton_4->setChecked(true);
	ui->radioButton_5->setChecked(false);
	ui->radioButton_6->setChecked(false);
	ui->radioButton_7->setChecked(true);
	ui->radioButton_9->setChecked(true);

	//C/C++页面选项控制可视化
	ui->groupBox_4->setVisible(true);
	connect(ui->radioButton_3, &QRadioButton::toggled, this, &QuickStart::onRadioButtonToggled);
	connect(ui->radioButton_4, &QRadioButton::toggled, this, &QuickStart::onRadioButtonToggled);
	connect(ui->radioButton_5, &QRadioButton::toggled, this, &QuickStart::onRadioButtonToggled);
	connect(ui->radioButton_6, &QRadioButton::toggled, this, &QuickStart::onRadioButtonToggled);
}

QuickStart::~QuickStart()
{}

//next按钮：最后一页退出welcome.ui
void QuickStart::on_nextButton_clicked()
{
	int currentIndex = ui->stackedWidget->currentIndex();

	int nextIndex = currentIndex + 1;
	if (nextIndex >= ui->stackedWidget->count()) {
		reject();
		return;
	}

	ui->stackedWidget->setCurrentIndex(nextIndex);
	ui->backButton->setVisible(true);
}

//back按钮：第0页不显示
void QuickStart::on_backButton_clicked()
{
	int currentIndex = ui->stackedWidget->currentIndex();

	int previousIndex = currentIndex - 1;
	if (previousIndex < 0) {
		previousIndex = 0;
	}

	ui->stackedWidget->setCurrentIndex(previousIndex);
	if (previousIndex == 0)  ui->backButton->setVisible(false);
}

//C/C++页面选项控制可视化
void QuickStart::onRadioButtonToggled(bool checked)
{
	bool showGroupBox = ui->radioButton_5->isChecked() || ui->radioButton_6->isChecked();
	ui->groupBox_4->setVisible(!showGroupBox);
}