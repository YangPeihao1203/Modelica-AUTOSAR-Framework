#pragma once
#include<QWidget>
#include "autosar.h"
#include "ui_InterfacePage.h"
#include "AUTOSARPackageBrowserDialog.h"






class InterfacePage :public QWidget,public Observer {
	Q_OBJECT
public:

	InterfacePage(SenderReceiverInterface* srInterface,QWidget* parent = nullptr);
	InterfacePage(ClientServerInterface* csInterface = nullptr, QWidget* parent = nullptr);
	InterfacePage(OperationPrototype* operationPrototype=nullptr,QWidget* parent=nullptr);
	~InterfacePage();
	void update(const NotificationData& data);
private:
	SenderReceiverInterface* srInterface;
	ClientServerInterface* csInterface;
	OperationPrototype* operationPrototype;
	AUTOSARPackageBrowserDialog* autosarPackageBrowserDialog;
	Ui::UI4Interface* ui;
private slots:
	void slotOnEditLineChanged();
	void slotOnPackageButtonClicked();
	void slotOnApplyPackagePath(const QString path);
};