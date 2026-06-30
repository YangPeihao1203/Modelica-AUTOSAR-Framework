#include "OperationsPage.h"


OperationsPage::OperationsPage(Operations* operations, QWidget * parent) :
	DetailPage(parent),
	operations(operations)
	//srInterface(srInterface)
{

	//this->ui->lineEdit->setText(QString("DataElementsPage"));
	dataModel = new OperationsModel(operations);
	ui->tableView->setModel(dataModel);
	DataElementsPageComboBoxDelegate* delegate = new DataElementsPageComboBoxDelegate(ui->tableView);
	//ui->tableView->setItemDelegateForColumn(1, delegate);
	//ui->tableView->setItemDelegateForColumn(2, delegate);
	//ui->tableView->setItemDelegateForColumn(3, delegate);
	//ui->tableView->horizontalHeader()->resizeSection(1, 250);
	//ui->tableView->horizontalHeader()->resizeSection(2, 200);
	//ui->tableView->horizontalHeader()->resizeSection(3, 200);
	connect(this->addButton, SIGNAL(clicked()), this, SLOT(slotOnAddButtonClicked()));
	connect(this->deleteButton, SIGNAL(clicked()), this, SLOT(slotOnDeleteButtonClicked()));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &OperationsPage::slotOnLineEditChanged);
}



void OperationsPage::slotOnAddButtonClicked() {
	this->addOperationDialog = new AddOperationsDialog();
	this->addOperationDialog->show();
	connect(this->addOperationDialog,&AddOperationsDialog::operationNameObtained,this,&OperationsPage::slotHandleAddRowData);
	//dataModel->insertRows(dataElements->getVariableDataPrototypes().size(), 1);
}


void OperationsPage::slotHandleAddRowData(const QString &text) {
	qDebug() << "slotHandleAddROwData" << text << endl;
	
	map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
	if (name2IDMap.find(text.toStdString() + "_operation") != name2IDMap.end()) {
		QErrorMessage *errorDialog = new QErrorMessage(this);
		errorDialog->setWindowTitle("Error");
		QString message = QString("The Operation name '%1'is a duplicate. Inerface names must be unique.").arg(text);
		errorDialog->showMessage(message);
		return;
	}
	//string id4Interface = MapRecordSingleton::getInstance().getName2IDMap()[secondColumn.toStdString() + "_interface"];
	Util4ConfigXML util4ConfigXML;


	dataModel->insertRows(operations->getOperationPrototypes().size(), 1);


	QModelIndex index = ui->tableView->model()->index(operations->getOperationPrototypes().size() - 1, 0, QModelIndex());
	bool resName = dataModel->setData(index, QVariant(text), Qt::EditRole);
	if (resName == false) {
		ui->tableView->model()->removeRows(operations->getOperationPrototypes().size() - 1, 1);
		return;
	}
}

/*
void SRInterfacesPage::slotOnAddButtonClicked() {
	initAddDialog(); //省内存
	this->addDialog->show();
	connect(this->addDialog, &AddInterfacesDialog::firstRowDataObtained, this, &SRInterfacesPage::slotHandleAddRowData);
}
void SRInterfacesPage::initAddDialog()
{
	this->addDialog = new AddInterfacesDialog();
	TableDataRow row;
	TableCellData cell1;
	cell1.type = TextType;
	cell1.value = "new";
	row.cells.append(cell1);

	TableCellData cell2;
	cell2.type = TextType;
	cell2.value = "0";
	row.cells.append(cell2);


	// 第二列是选择框，可选值为"Input_if"和"Output_if"
	TableCellData cell3;
	cell3.type = ComboBoxType;
	cell3.comboBoxOptions << QString::fromStdString("false") << QString::fromStdString("true");
	row.cells.append(cell3);

	this->addDialog->addComplexTableRow(row);
}*/

void OperationsPage::slotOnDeleteButtonClicked()
{
	QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();

	QSet<int> selectedRowsSet;
	for (const QModelIndex &index : selectedIndexes) {
		selectedRowsSet.insert(index.row());
	}

	QList<int> selectedRowsList = selectedRowsSet.values();
	std::sort(selectedRowsList.begin(), selectedRowsList.end(), std::less<int>());
	if (selectedRowsList.isEmpty()) {
		return;
	}

	//从最后一行开始删除，防止索引变化影响前面的行
	while (!selectedRowsList.isEmpty()) {
		int row = selectedRowsList.last();
		ui->tableView->model()->removeRows(row, 1);
		selectedRowsList.removeLast();
	}
}

void OperationsPage::slotOnLineEditChanged(const QString & text)
{
	if (text != "") {
		proxy = new HighLightProxyModel(QColor(Qt::yellow), ui->tableView);
		proxy->setSourceModel(dataModel);
		ui->tableView->setModel(proxy);

		qDebug() << "text:" << text;
		QRegExp regExp(text, Qt::CaseInsensitive);
		proxy->setFilterRegExp(regExp);
	}
	else {
		proxy = new HighLightProxyModel(QColor(Qt::black), ui->tableView);
		proxy->setSourceModel(dataModel);
		ui->tableView->setModel(proxy);
		QRegExp regExp(text, Qt::CaseInsensitive);
		proxy->setFilterRegExp(regExp);
	}
}
