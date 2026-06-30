#include "ConnectionsPage.h"

ConnectionsPage::ConnectionsPage(QWidget* parent)
{
	dataModel = new ConnectionsModel();
	ui->tableView->setModel(dataModel);
	ConnectionsPageComboBoxDelegate* delegate = new ConnectionsPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->setItemDelegateForColumn(2, delegate);
	ui->tableView->horizontalHeader()->resizeSection(0, 300);
	ui->tableView->horizontalHeader()->resizeSection(1, 400);
	
	Util4SignalsXML util4SignalsXML;
	for (auto connectionPrototype : util4SignalsXML.getConnections()->getConnectionPrototypes()) {
		connectionPrototype->addObserver(this);
	}
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AUTOSARMappingWidget::slotOnEditLineChanged);
}
