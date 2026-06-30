#pragma once

#include <QDialog>
#include "ui_AUTOSARDialog.h"
#include <QStackedWidget>
//AUTOSADialogµÄ½çÃæ
class AUTOSARDialog : public QDialog
{
	Q_OBJECT

public:
	AUTOSARDialog(QWidget* parent = nullptr);
	~AUTOSARDialog();

private:
	Ui::AUTOSARDialog1 ui;
	QStackedWidget* stackedWidget; 

private slots:
	void onNextButtonClicked();
	void onBackButtonClicked();
	void onFinishButtonClicked();
	void onHelpButtonClicked();
};
