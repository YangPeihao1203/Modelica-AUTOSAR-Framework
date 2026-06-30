#pragma once
#include "ui_AddPortsDialog.h"
#include "TableDataRow.h"
#include <QComboBox>


class AddPortsDialog :public QDialog {
	Q_OBJECT
public:
	AddPortsDialog(QWidget* parent=nullptr);
	void addComplexTableRow(const TableDataRow &dataRow);
	void setAUTitle(QString auTitile);

public slots:
	void slotOnAddButtonClicked();

private:
	Ui::UI4addPortsDialog* ui;
signals:
	void firstRowDataObtained(const QString &firstColumn, const QString &secondColumn, const QString &thirdColumn);
};