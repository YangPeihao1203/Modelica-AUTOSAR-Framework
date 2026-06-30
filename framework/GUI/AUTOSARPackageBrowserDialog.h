#pragma once
#include "ui_AUTOSARPacakgeBrowser.h"
#include "AUTOSARDictionaryModel.h"
#include "AUTOSARDictionaryDelegate.h"
#include <QDebug>
#include <QMessageBox>

class AUTOSARPackageBrowserDialog :public QDialog {
	Q_OBJECT
public:
	AUTOSARPackageBrowserDialog(QDialog* parent = nullptr);
	void transerPackagePath(string oldPath,string newPath,PathConfiguration* pathConfiguration);

private slots:
	void slotOnAddButtonClicked();
	void slotOnDeleteButtonClicked();
	void slotOnApplyButtonClicked();


private:
	Ui::AUTOSARPacakgeBrowser* ui;
	AUTOSARPackageModel* dataModel;

signals:
	void packagePathApplyed(const QString path);
};