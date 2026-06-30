#include "AUTOSARDialog.h"
#include "ui_AUTOSARDialog.h"
#include <QDialog>

AUTOSARDialog::AUTOSARDialog(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);


	//把默认的"?"改为“最小化”、“最大化”
	setWindowFlags(Qt::Window | Qt::WindowStaysOnTopHint | windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

	ui.stackedWidget->setCurrentIndex(0);

	// 连接nextButton的clicked信号到槽函数
	connect(ui.nextButton, &QPushButton::clicked, this, &AUTOSARDialog::onNextButtonClicked);
	connect(ui.backButton, &QPushButton::clicked, this, &AUTOSARDialog::onBackButtonClicked);
	connect(ui.finishButton, &QPushButton::clicked, this, &AUTOSARDialog::onFinishButtonClicked);
	connect(ui.helpButton, &QPushButton::clicked, this, &AUTOSARDialog::onHelpButtonClicked);
}

AUTOSARDialog::~AUTOSARDialog()
{
}

void AUTOSARDialog::onNextButtonClicked()
{
	int nextIndex = ui.stackedWidget->currentIndex() + 1;
	if (nextIndex < ui.stackedWidget->count())
		ui.stackedWidget->setCurrentIndex(nextIndex);
}

void AUTOSARDialog::onBackButtonClicked()
{
	int nextIndex = ui.stackedWidget->currentIndex() - 1;
	if (nextIndex < ui.stackedWidget->count())
		ui.stackedWidget->setCurrentIndex(nextIndex);
}

void AUTOSARDialog::onFinishButtonClicked()
{
	close();
}

void AUTOSARDialog::onHelpButtonClicked()
{
	
}