#include"InportsPage.h"

InportsPage::InportsPage(QWidget* parent)
{
//	this->ui->lineEdit->setText("InportsPage");
	dataModel = new InportsMappingModel();
	ui->tableView->setModel(dataModel);

	InportsMappingsPageComboBoxDelegate* delegate = new InportsMappingsPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->setItemDelegateForColumn(2, delegate);
	ui->tableView->setItemDelegateForColumn(3, delegate);
	ui->tableView->horizontalHeader()->resizeSection(1, 210);
	ui->tableView->horizontalHeader()->resizeSection(2, 200);
	ui->tableView->horizontalHeader()->resizeSection(3, 200);

	Util4ConfigXML util4ConfigXML;
	for (auto inportPrototype : util4ConfigXML.getInports()->getInportPrototypes()) {
		inportPrototype->addObserver(this);
	}

	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AUTOSARMappingWidget::slotOnEditLineChanged);
}