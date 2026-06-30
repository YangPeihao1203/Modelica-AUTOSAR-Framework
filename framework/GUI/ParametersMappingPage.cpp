#include "ParametersMappingPage.h"

ParametersMappingPage::ParametersMappingPage(QWidget* parent) 
{
	//this->ui->lineEdit->setText("ParametersPage");
	QVector<QString> headers;
	headers << "Source" << "Mapped To";
	dataModel = new ParametersTreeModel(headers);
	//TreeModel *model = new TreeModel(headers,this);
	//ui->verticalLayout->removeWidget(ui->tableView);
	ui->tableView->setHidden(true);
	//QTreeView* treeView = new QTreeView();
	//ui->verticalLayout->addWidget(treeView);
	ui->treeView->setHidden(false);
	ui->treeView->setModel(dataModel);

	ui->treeView->header()->resizeSection(0, 500);
	Util4ConfigXML util4ConfigXML;
	for (auto modelParameterPrototype : util4ConfigXML.getParametersMappings()->getModelParameters()->getModelParameterPrototypes()) {
		modelParameterPrototype->addObserver(this);
	}


	ParametersMappingsPageComboBoxDelegate* delegate = new ParametersMappingsPageComboBoxDelegate(ui->tableView);
	ui->treeView->setItemDelegateForColumn(1, delegate);

	connect(ui->treeView, SIGNAL(expanded(QModelIndex)), dataModel, SLOT(expanded(QModelIndex)));
	connect(ui->treeView, SIGNAL(collapsed(QModelIndex)), dataModel, SLOT(collapsed(QModelIndex)));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AUTOSARMappingWidget::slotOnEditLIneChanged2TreeView);
}