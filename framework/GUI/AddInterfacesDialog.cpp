#include "AddInterfacesDialog.h"
#include <QDebug>
#include <QErrorMessage>
#include <QMessageBox>
AddInterfacesDialog::AddInterfacesDialog(QWidget* parent) :
	QDialog(parent),
	ui(new Ui::UI4addInterfacesDialog)
{
	ui->setupUi(this);
	this->resize(680,510);
	this->setWindowTitle("AUTOSAR Component Builder:Add Inerfaces");
	//this->ui->label_3->setText("Sender Receiver Interfaces:");
	Util4ConfigXML util4ConfigXML;
	this->ui->lineEdit->setText(QString::fromStdString(util4ConfigXML.getXMLOptions()->getPackagePaths()->getINTERFACE_PACKAGE()));
	
	connect(ui->addButton, &QPushButton::clicked, this, &AddInterfacesDialog::slotOnAddButtonClicked);
}

void AddInterfacesDialog::slotOnAddButtonClicked() {
	qDebug() << "slotOnAddButtonClicked";
	Utils utils;
	QString firstColumnData;
	QString secondColumnData;
	QString thirdColumnData;

	if (ui->tableWidget->rowCount() > 0) {
		QTableWidgetItem *firstItem = ui->tableWidget->item(0, 0);
		QTableWidgetItem *secondItem = ui->tableWidget->item(0, 1);
		QComboBox *thirdComboBox = qobject_cast<QComboBox *>(ui->tableWidget->cellWidget(0, 2));

		firstColumnData = firstItem ? firstItem->text() : QString();
		secondColumnData = secondItem ? secondItem->text() : QString();
		thirdColumnData = thirdComboBox ? thirdComboBox->currentText() : QString();	
	}

	if (!utils.isInteger(secondColumnData.toStdString())) {
		QErrorMessage *errorDialog = new QErrorMessage();
		errorDialog->setWindowTitle("Error");
		QString message = QString("The number of Data Elements must be integer");
		errorDialog->showMessage(message);
		return ;
	}
	if (!ui->lineEdit->text().startsWith("/") || ui->lineEdit->text().endsWith("/")) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}

	emit firstRowDataObtained(firstColumnData, secondColumnData, thirdColumnData,ui->lineEdit->text());
	this->close();
}

void AddInterfacesDialog::addComplexTableRow(const TableDataRow & dataRow,QString contentTitile,QStringList heads)
{
	int newRow = ui->tableWidget->rowCount();
	this->ui->label_3->setText(contentTitile);
	this->ui->tableWidget->setHorizontalHeaderLabels(heads);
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
	ui->tableWidget->setColumnWidth(1,240);
}
