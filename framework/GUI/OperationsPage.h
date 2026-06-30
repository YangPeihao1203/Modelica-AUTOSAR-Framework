#pragma once
#pragma once
#include "Page.h"
#include "AddOperationsDialog.h"
#include "AUTOSARDictionaryModel.h"
#include <QStandardItemModel>
#include <QComboBox>
#include "MapRecordSingleton.h"
#include "AUTOSARDictionaryDelegate.h"
#include "ProxyModel.h"
#include "CustomTableView.h"
#include <QErrorMessage>
#include <QCheckBox>


class OperationsPage :public DetailPage {
	Q_OBJECT
public:
	OperationsPage(Operations* operations, QWidget* parent = nullptr);

private slots:
	void slotOnAddButtonClicked();
	void slotOnDeleteButtonClicked();

	void slotOnLineEditChanged(const QString &text);
	void slotHandleAddRowData(const QString &text);




private:
	Operations* operations;
	//	SenderReceiverInterface* srInterface;
	AddOperationsDialog* addOperationDialog;




};