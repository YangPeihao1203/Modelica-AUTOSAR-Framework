#include "OutportsPage.h"

OutportsPage::OutportsPage(QWidget* parent)
{
	//this->ui->lineEdit->setText("OutportsPage");
	dataModel = new OutportsMappingModel();
	ui->tableView->setModel(dataModel);
	OutportsMappingsPageComboBoxDelegate* delegate = new OutportsMappingsPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->setItemDelegateForColumn(2, delegate);
	ui->tableView->setItemDelegateForColumn(3, delegate);
	ui->tableView->horizontalHeader()->resizeSection(1, 210);
	ui->tableView->horizontalHeader()->resizeSection(2, 200);
	ui->tableView->horizontalHeader()->resizeSection(3, 200);

	Util4ConfigXML util4ConfigXML;
	for (auto outportPrototype : util4ConfigXML.getOutports()->getOutportPrototypes()) {
		outportPrototype->addObserver(this);
	}

	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AUTOSARMappingWidget::slotOnEditLineChanged);
}