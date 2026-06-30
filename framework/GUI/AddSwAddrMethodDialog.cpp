#include "AddSwAddrMethodDialog.h"
#include <QDebug>


AddSwAddrMethodDialog::AddSwAddrMethodDialog(QWidget* parent):
	QDialog(parent),
	ui(new Ui::UI4SwAddrMethodAddDialog) {
	ui->setupUi(this);
	this->setWindowTitle("AUTOSAR Component Builder:Add SwAddrMethod");
	connect(ui->okButton, &QPushButton::clicked, this, &AddSwAddrMethodDialog::slotOnOKButtonClicked);
}

void AddSwAddrMethodDialog::addComplexTableCol(const TableDataRow & dataCol)
{
	const TableCellData &cellData1 =dataCol.cells.at(0);
	ui->nameLineEdit->setText(cellData1.value.toString());

	const TableCellData &cellData2 = dataCol.cells.at(1);
	QStringList sectionTypes = cellData2.comboBoxOptions;
	ui->sectionTypeBox->addItems(sectionTypes);
	ui->sectionTypeBox->setCurrentText(cellData2.value.toString());
	const TableCellData &cellData3 = dataCol.cells.at(2);
	ui->sectionTypeBox->setCurrentText(cellData3.value.toString());
	ui->packageLineEdit->setText(cellData3.value.toString());
}

void AddSwAddrMethodDialog::slotOnOKButtonClicked() {
	qDebug() << "slotOnOKButtonClicked";
	QString firstRowData=this->ui->nameLineEdit->text();
	QString secondRowData = this->ui->sectionTypeBox->currentText();
	QString thirdRowData = this->ui->packageLineEdit->text();

	emit firstColDataObtained(firstRowData, secondRowData, thirdRowData);
	this->close();
}
