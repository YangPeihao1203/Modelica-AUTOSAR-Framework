#pragma once
#include "Page.h"
#include "AddInterfacesDialog.h"
#include "AUTOSARDictionaryModel.h"
#include <QStandardItemModel>
#include <QComboBox>
#include "MapRecordSingleton.h"
#include "AUTOSARDictionaryDelegate.h"
#include "ProxyModel.h"
#include "CustomTableView.h"
#include <QErrorMessage>
#include <QCheckBox>
class CSInterfacesPage :public DetailPage {
	Q_OBJECT
public:
	CSInterfacesPage(QWidget* parent = nullptr);
	~CSInterfacesPage();
private:
	void initAddDialog();

private slots:
	void slotOnAddButtonClicked();
	void slotOnDeleteButtonClicked();
	void slotHandleAddRowData(const QString &firstColumn, const QString &secondColumn, const QString &thirdColumn, const QString &interfacePackage);
	void slotOnLineEditChanged(const QString &text);


private:
	AddInterfacesDialog* addDialog;
};