#pragma once
#include "ui_ComponentPage.h"
#include "Util4ConfigXML.h"
#include "AUTOSARPackageBrowserDialog.h"

class ComponentPage:public QWidget,public Observer {
	Q_OBJECT
public:
	
	ComponentPage(QWidget* parent = nullptr);
	void update(const NotificationData& data);

private slots:
	void slotOnInternalBehaviorQualifiedNameChanged();
	void slotOnImplementationQualifiedNameChange();
	void slotOnPackageChanged();
	void slotOnPackageButtonClicked();
	void slotOnApplyPackagePath(const QString path);
	

private:
	Ui::UI4ComponentPage* ui;
	SwcComponent* swcComponent;
	AUTOSARPackageBrowserDialog* autosarPackageBrowserDialog;


};