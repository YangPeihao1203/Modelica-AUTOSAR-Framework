#include "FunctionCallersPage.h"

FunctionCallersPage::FunctionCallersPage(QWidget* parent)
{

	
//	this->ui->lineEdit->setText("FunctionCallersModel");
	dataModel = new FunctionCallersModel();
	ui->tableView->setModel(dataModel);
	ui->tableView->horizontalHeader()->resizeSection(0,210);
	ui->tableView->horizontalHeader()->resizeSection(1, 210);
	FunctionCallersMappingsPageComboBoxDelegate* delegate = new FunctionCallersMappingsPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->setItemDelegateForColumn(2, delegate);
	ui->tableView->setItemDelegateForColumn(3, delegate);
	Util4ConfigXML util4ConfigXML;
	for (auto functionCallerPrototype : util4ConfigXML.getFunctionCallers()->getFunctionCallerPrototypes()) {
		functionCallerPrototype->addObserver(this);
	}
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AUTOSARMappingWidget::slotOnEditLineChanged);
}