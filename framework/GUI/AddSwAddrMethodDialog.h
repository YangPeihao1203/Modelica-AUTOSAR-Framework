#pragma once
#include "TableDataRow.h"
#include "ui_AddSwAddrMethodDialog.h"
#include <QDialog>
#include <QComboBox>


class AddSwAddrMethodDialog :public QDialog {
	Q_OBJECT
public:
	AddSwAddrMethodDialog(QWidget* parent = nullptr);
	void addComplexTableCol(const TableDataRow &dataCol);

public slots:
	void slotOnOKButtonClicked();

private:
	Ui::UI4SwAddrMethodAddDialog* ui;
signals:
	void firstColDataObtained(const QString &firstRow, const QString &secondRow, const QString &thirdRow);
};