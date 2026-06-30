#include "FunctionsPage.h"

FunctionsPage::FunctionsPage(QWidget* parent) 

{
	//this->ui->lineEdit->setText("FunctionsPage");
	dataModel = new FunctionsMappingModel();
	ui->tableView->setModel(dataModel);
	FunctionsMappingsPageComboBoxDelegate* delegate = new FunctionsMappingsPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1,delegate);
	Util4ConfigXML util4ConfigXML;
	for (auto functionPrototype:util4ConfigXML.getFunctions()->getFunctionPrototypes()) {
		functionPrototype->addObserver(this);
	}
	connect(this->ui->lineEdit,&QLineEdit::textChanged,this,&AUTOSARMappingWidget::slotOnEditLineChanged);
}