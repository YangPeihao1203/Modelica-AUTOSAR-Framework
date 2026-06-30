#include "AddPortsDialog.h"
#include<QDebug>
AddPortsDialog::AddPortsDialog(QWidget* parent) :
	QDialog(parent),
	ui(new Ui::UI4addPortsDialog)
{
	ui->setupUi(this);
	this->resize(600,375);
	this->setWindowTitle("AUTOSAR Component Builder:Add Ports");
	connect(ui->addButton, &QPushButton::clicked, this, &AddPortsDialog::slotOnAddButtonClicked);
}

void AddPortsDialog::addComplexTableRow(const TableDataRow & dataRow)
{
	int newRow = ui->tableWidget->rowCount();
	ui->tableWidget->insertRow(newRow);

	for (int i = 0; i < dataRow.cells.size(); ++i) {
		const TableCellData &cellData = dataRow.cells.at(i);
		switch (cellData.type) {
		case TextType: {
			QTableWidgetItem *newItem = new QTableWidgetItem(cellData.value.toString());
			ui->tableWidget->setItem(newRow, i, newItem);
			break;
		}
		case ComboBoxType: {
			QComboBox *comboBox = new QComboBox();
			comboBox->addItems(cellData.comboBoxOptions);
			comboBox->setCurrentText(cellData.value.toString());
			ui->tableWidget->setCellWidget(newRow, i, comboBox);
			break;
		}
		case NotEditableTextType: {
			QTableWidgetItem *newItem = new QTableWidgetItem(cellData.value.toString());
			newItem->setFlags(newItem->flags() ^ Qt::ItemIsEditable);
			ui->tableWidget->setItem(newRow, i, newItem);
			break;
		}
		}
	}
	//QComboBox *comboBox = qobject_cast<QComboBox *>(ui->tableWidget->cellWidget(0, 1));
	//connect(comboBox, &QComboBox::currentTextChanged, this, &AddPortsDialog::slotOnInterfaceItemChanged);



}

void AddPortsDialog::setAUTitle(QString auTitile)
{
	this->ui->label_2->setText(auTitile);
}

/*
void AddPortsDialog::slotOnInterfaceItemChanged(const QString & text)
{
	qDebug() << "text:" << text;

}
*/

void AddPortsDialog::slotOnAddButtonClicked() {
	qDebug() << "slotOnAddButtonClicked";
	QString firstColumnData;
	QString secondColumnData;
	QString thirdColumnData;

	if (ui->tableWidget->rowCount() > 0) {
		QTableWidgetItem *firstItem = ui->tableWidget->item(0, 0);
		QComboBox *secondComboBox = qobject_cast<QComboBox *>(ui->tableWidget->cellWidget(0, 1));
		QTableWidgetItem *thirdItem = ui->tableWidget->item(0, 2);

		firstColumnData = firstItem ? firstItem->text() : QString();
		secondColumnData = secondComboBox ? secondComboBox->currentText() : QString();
		thirdColumnData = thirdItem ? thirdItem->text() : QString();
	}
	emit firstRowDataObtained(firstColumnData, secondColumnData, thirdColumnData);
	this->close();
}