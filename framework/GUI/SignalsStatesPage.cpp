#include "SignalsStatesPage.h"

SignalStatesPage::SignalStatesPage(QWidget* parent) 
{
	//this->ui->lineEdit->setText("SignalStatesPage");
	
	QVector<QString> headers;
	headers << "Source"<<"Mapped To"<<"Path";
	dataModel = new SignalsStatesTreeModel(headers);
	//TreeModel *model = new TreeModel(headers,this);
	//ui->verticalLayout->removeWidget(ui->tableView);
	ui->tableView->setHidden(true);
	//QTreeView* treeView = new QTreeView();
	//ui->verticalLayout->addWidget(treeView);
	ui->treeView->setHidden(false);
	ui->treeView->setModel(dataModel);
	ui->treeView->header()->resizeSection(0, 500);
	SignalsStatesMappingsPageComboBoxDelegate* delegate = new SignalsStatesMappingsPageComboBoxDelegate(ui->tableView);
	ui->treeView->setItemDelegateForColumn(1, delegate);

	Util4ConfigXML util4ConfigXML;
	for (auto statePrototype : util4ConfigXML.getSignalsStates()->getStates()->getStatePrototypes()) {
		statePrototype->addObserver(this);
	}
	for (auto signalPrototype : util4ConfigXML.getSignalsStates()->getSignals()->getSignalPrototypes()) {
		signalPrototype->addObserver(this);
	}



	connect(ui->treeView, SIGNAL(expanded(QModelIndex)), dataModel, SLOT(expanded(QModelIndex)));
	connect(ui->treeView, SIGNAL(collapsed(QModelIndex)), dataModel, SLOT(collapsed(QModelIndex)));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AUTOSARMappingWidget::slotOnEditLIneChanged2TreeView);
}                                                                                     