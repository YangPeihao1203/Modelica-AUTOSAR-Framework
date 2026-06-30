#pragma once
#include "Page.h"
#include "AddPortsDialog.h"
#include "AUTOSARDictionaryModel.h"
#include <QStandardItemModel>
#include <QComboBox>
#include "MapRecordSingleton.h"
#include "AUTOSARDictionaryDelegate.h"
#include "ProxyModel.h"
#include "CustomTableView.h"
#include <QErrorMessage>
#include <QCheckBox>

class DataElementsPage :public DetailPage {
	Q_OBJECT
public:
	DataElementsPage(DataElements* dataElements, QWidget* parent = nullptr);

private slots:
	void slotOnAddButtonClicked();
	void slotOnDeleteButtonClicked();

	void slotOnLineEditChanged(const QString &text);




private:
	DataElements* dataElements;
//	SenderReceiverInterface* srInterface;




};