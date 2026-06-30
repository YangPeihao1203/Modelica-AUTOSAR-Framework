#include "AddOperationsDialog.h"
#include <QDebug>
#include <QErrorMessage>
#include <QMessageBox>
AddOperationsDialog::AddOperationsDialog(QWidget* parent) :
	QDialog(parent),
	ui(new Ui::UI4AddOperationsDialog)
{
	ui->setupUi(this);
	this->resize(680, 510);
	this->setWindowTitle("AUTOSAR Component Builder:Add Operation");
	//this->ui->label_3->setText("Sender Receiver Interfaces:");
	//Util4ConfigXML util4ConfigXML;
	//this->ui->lineEdit->setText(QString::fromStdString(util4ConfigXML.getXMLOptions()->getPackagePaths()->getINTERFACE_PACKAGE()));
	this->ui->comboBox->addItem("None");
	connect(ui->okButton, &QPushButton::clicked, this, &AddOperationsDialog::slotOnOkButtonClicked);
	connect(ui->cancelButton, &QPushButton::clicked, this, &AddOperationsDialog::slotOnCancelButtonClicked);

}

void AddOperationsDialog::slotOnOkButtonClicked() {
	qDebug() << "slotOnOkButtonClicked";
	if (ui->lineEdit->text().isEmpty()) {
		return;
	}
	emit operationNameObtained(ui->lineEdit->text());
	this->close();
}

void AddOperationsDialog::slotOnCancelButtonClicked() {
	this->close();
}