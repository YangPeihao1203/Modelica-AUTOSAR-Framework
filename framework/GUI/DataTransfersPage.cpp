#include "DataTransfersPage.h"

DataTransfersPage::DataTransfersPage(QWidget* parent)
{
	//this->ui->lineEdit->setText("DataTransfersPage");
	dataModel = new DataTransfersMappingModel();
	ui->tableView->setModel(dataModel);
	DataTranfersMappingsPageComboBoxDelegate* delegate = new DataTranfersMappingsPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->setItemDelegateForColumn(2, delegate);

	Util4ConfigXML util4ConfigXML;
	for (auto dataTransferPrototype : util4ConfigXML.getDataTransfers()->getDataTransferPrototypes()) {
		dataTransferPrototype->addObserver(this);
	}
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AUTOSARMappingWidget::slotOnEditLineChanged);
}