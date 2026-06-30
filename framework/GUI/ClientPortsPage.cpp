#include"ClientPortsPage.h"


#include <QDebug>
#include <QSplitter>

ClientPortsPage::ClientPortsPage(QWidget * parent) :
	DetailPage(parent)
{
	//this->ui->lineEdit->setText(QString("ReceiverPorts"));
	/*
	this->ui->tableView = new CustomTableView(this);
	this->ui->tableView->setObjectName(QString::fromUtf8("tableView"));
	// 假设 verticalLayout 是你的 QVBoxLayout
	QLayoutItem *itemToRemove = this->ui->verticalLayout->itemAt(2);
	QWidget *widgetToRemove = itemToRemove->widget();
	// 删除原始的组件
	this->ui->verticalLayout->removeItem(itemToRemove);
	delete widgetToRemove;

	this->ui->verticalLayout->insertWidget(2, this->ui->tableView);
	*/


	//ui->tableWidget->setColumnCount(4);
	//QStringList heard;
	//heard << "Name" << "Interface";
	//this->ui->tableWidget->setHorizontalHeaderLabels(heard);
	//this->ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
	//ui->tableWidget->insertRow(0);
	//ui->tableWidget->horizontalHeader()->setDefaultSectionSize(200);
	//	QHBoxLayout *layout = new QHBoxLayout(this);


	//Util4ConfigXML util4ConfigXML;
	dataModel = new ClientPortsModel();
	ui->tableView->setModel(dataModel);
	ClientPortPageComboBoxDelegate* delegate = new ClientPortPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	connect(this->addButton, SIGNAL(clicked()), this, SLOT(slotOnAddButtonClicked()));
	connect(this->deleteButton, SIGNAL(clicked()), this, SLOT(slotOnDeleteButtonClicked()));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &ClientPortsPage::slotOnLineEditChanged);
}




void ClientPortsPage::slotOnDeleteButtonClicked()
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



void ClientPortsPage::slotOnAddButtonClicked() {
	initAddDialog(); //省内存
	this->addDialog->show();
	connect(this->addDialog, &AddPortsDialog::firstRowDataObtained, this, &ClientPortsPage::slotHandleAddRowData);
}

void ClientPortsPage::initAddDialog()
{
	this->addDialog = new AddPortsDialog();
	this->addDialog->setAUTitle("Client Ports");
	TableDataRow row;

	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	CSInterfaces* csInterfaces = util4ConfigXML->getCSInterfaces();

	// 第一列是文本类型，默认值是"New"
	TableCellData cell1;
	cell1.type = TextType;
	cell1.value = "New";
	/*
	for (auto variableData : srInterfaces->getSenderReceiverInterfaces().front()->getdataElements()->getVariableDataPrototypes()) {
		cell1.comboBoxOptions << QString::fromStdString(variableData->getNAME());
	}
	cell1.value = cell1.comboBoxOptions.first();
	*/
	row.cells.append(cell1);


	// 第二列是选择框，可选值为"Input_if"和"Output_if"
	TableCellData cell2;
	cell2.type = ComboBoxType;

	for (auto csInterface : csInterfaces->getClientServerInterfaces()) {
		cell2.comboBoxOptions << QString::fromStdString(csInterface->getNAME());
	}
	cell2.value = cell2.comboBoxOptions.first(); // 可以设置默认值，如果需要的话

	row.cells.append(cell2);



	// 第三列是选择框，默认值是"Receiver"，但不可编辑
	TableCellData cell3;
	cell3.type = NotEditableTextType;
	cell3.value = "Client";
	row.cells.append(cell3);
	this->addDialog->addComplexTableRow(row);

}




void ClientPortsPage::slotHandleAddRowData(const QString & firstColumn, const QString & secondColumn, const QString & thirdColumn)
{
	// 这里你可以处理第一行的数据
	qDebug() << "First column:" << firstColumn;
	qDebug() << "Second column:" << secondColumn;
	qDebug() << "Third column:" << thirdColumn;
	map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
	if (name2IDMap.find(firstColumn.toStdString() + "_port") != name2IDMap.end()) {
		QErrorMessage *errorDialog = new QErrorMessage(this);
		errorDialog->setWindowTitle("Error");
		QString message = QString("The port name '%1'is a duplicate. Port names must be unique.").arg(firstColumn);
		errorDialog->showMessage(message);
		return;
	}
	string id4Interface = MapRecordSingleton::getInstance().getName2IDMap()[secondColumn.toStdString() + "_interface"];
	Util4ConfigXML util4ConfigXML;


	dataModel->insertRows(util4ConfigXML.getClientPorts()->getClientPortPrototypes().size(), 1);
	/**/
	QModelIndex index = ui->tableView->model()->index(util4ConfigXML.getClientPorts()->getClientPortPrototypes().size() - 1, 0, QModelIndex());
	bool resName = dataModel->setData(index, QVariant(firstColumn), Qt::EditRole);
	if (resName == false) {
		ui->tableView->model()->removeRows(util4ConfigXML.getClientPorts()->getClientPortPrototypes().size() - 1, 1);
		return;
	}
	index = ui->tableView->model()->index(util4ConfigXML.getClientPorts()->getClientPortPrototypes().size() - 1, 1, QModelIndex());
	bool resInterface = dataModel->setData(index, QVariant(secondColumn), Qt::EditRole);
}

void ClientPortsPage::slotOnLineEditChanged(const QString& text)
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



