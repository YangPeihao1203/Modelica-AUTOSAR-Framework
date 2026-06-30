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
class ReceiverPortsPage :public DetailPage {
	Q_OBJECT
public:
	ReceiverPortsPage(QWidget* parent=nullptr);

private:
	void initAddDialog();
	
private slots:
	void slotOnAddButtonClicked();
	void slotOnDeleteButtonClicked();
	void slotHandleAddRowData(const QString &firstColumn, const QString &secondColumn, const QString &thirdColumn);
	void slotOnLineEditChanged(const QString &text);
	void slotOnPortElementClicked(const QModelIndex &index);
	void slotOnDataElmentTableCellChanged(int row,int column);
	void slotOnTableViewClickEmptyArea();
	void slotOnHandleNerverReceivedStateChanged(int state,int col,int index_spec);
	
private:
	AddPortsDialog* addDialog;

	//QStandardItemModel *modelReceiverPorts;

	//ReceiverPortsModel* modelReceiverPorts;
	//HighLightProxyModel* proxy;




};