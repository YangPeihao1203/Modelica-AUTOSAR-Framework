#pragma once
#include "TableDataRow.h"
#include <QComboBox>
#include "Util4ConfigXML.h"
#include "utils.h"
//#include<qdialog.h>
#include "ui_AddOperationsDialog.h"

class AddOperationsDialog :public QDialog {
	Q_OBJECT
public:
	AddOperationsDialog(QWidget* parent = nullptr);
	//void addComplexTableRow(const TableDataRow &dataRow, QString contentTitile = "Sender Receiver Interface", QStringList heads = { "Name","Number of Elements","IsService" });

public slots:
	void slotOnOkButtonClicked();
	void slotOnCancelButtonClicked();
private:
	Ui::UI4AddOperationsDialog* ui;
	//Ui::UI4addInterfacesDialog* ui;
signals:
	void operationNameObtained(const QString &operationName);
};