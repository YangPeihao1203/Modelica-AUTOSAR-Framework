#pragma once
#include "Page.h"
#include "AddSwAddrMethodDialog.h"
#include "AUTOSARDictionaryModel.h"
#include <QStandardItemModel>
#include <QComboBox>
#include "MapRecordSingleton.h"
#include "AUTOSARDictionaryDelegate.h"
#include "ProxyModel.h"
#include "CustomTableView.h"
#include <QErrorMessage>
#include <QCheckBox>
#include "ui_RunnableEntityEventWidget.h"
#include "AUTOSARPackageBrowserDialog.h"
class SwAddrMethodsPage :public DetailPage {
	Q_OBJECT
public:
	SwAddrMethodsPage(QWidget* parent = nullptr);

private:
	void initPacakgeWidget();
	void initAddDialog();
	AUTOSARPackageBrowserDialog* autosarPackageBrowserDialog;

private slots:
	void slotOnAddButtonClicked();
	void slotOnDeleteButtonClicked();

	

	void slotOnTableViewClickEmptyArea();

	void slotOnSwAddrMethodClicked(const QModelIndex & index);
	void slotOnPackageLineEditTextChanged();
	void slotOnFilterLineEditTextChanged(const QString &text);
	void slotOnPackageButtonClicked();
	void slotHandleAddColData(const QString &firstRow, const QString &secondRow, const QString &thirdRow);
	void slotOnApplyPackagePath(const QString path);


private:
	//Ui::EventWidget* uiEventWidget;

	QLineEdit* packageLineEdit;
	QPushButton* packageButton;
	AddSwAddrMethodDialog* addDialog;




};