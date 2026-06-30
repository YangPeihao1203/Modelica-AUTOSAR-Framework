#pragma once
#include "ui_AddInterfacesDialog.h"
#include "TableDataRow.h"
#include <QComboBox>
#include "Util4ConfigXML.h"
#include "utils.h"

class AddInterfacesDialog :public QDialog {
	Q_OBJECT
public:
	AddInterfacesDialog(QWidget* parent = nullptr);
	void addComplexTableRow(const TableDataRow &dataRow, QString contentTitile = "Sender Receiver Interface", QStringList heads = {"Name","Number of Elements","IsService"});

public slots:
	void slotOnAddButtonClicked();

private:
	Ui::UI4addInterfacesDialog* ui;
signals:
	void firstRowDataObtained(const QString &firstColumn, const QString &secondColumn, const QString &thirdColumn,const QString &interfacePackage);
};