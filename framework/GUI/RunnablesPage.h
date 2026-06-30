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
#include "ui_RunnableEntityEventWidget.h"
class RunnablePage :public DetailPage {
	Q_OBJECT
public:
	RunnablePage(QWidget* parent = nullptr);

private:
	void initEventWidget();

private slots:
	void slotOnAddButtonClicked();
	void slotOnDeleteButtonClicked();
	
	void slotOnLineEditChanged(const QString &text);

	void slotOnEventTableCellChanged(int row, int column);
	void slotOnTableViewClickEmptyArea();
	void slotOnEventTypeChanged();  //TODO 参数值以及其类型
	void slotOnRunnableEntityClicked(const QModelIndex & index);

	void slotOnAddEventButtonClicked();
	void slotOnDeleteEventButtonClicked();
	void slotOnApplyEventButtonClicked();
	void slotOnEventItemChanged(QTableWidgetItem *item);

private:
	//Ui::EventWidget* uiEventWidget;
	
	QTableWidget* eventsTableWidget;
	QPushButton* addEventButton;
	QPushButton* deleteEventButton;
	QPushButton* applyEventButton;

	QMap<QTableWidgetItem *, QString> previousValues;  // 用于保存先前的值

};