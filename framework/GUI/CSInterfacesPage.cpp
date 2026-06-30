#include"CSInterfacesPage.h"



CSInterfacesPage::~CSInterfacesPage()
{
}

CSInterfacesPage::CSInterfacesPage(QWidget * parent) :
	DetailPage(parent)
{
	//this->ui->lineEdit->setText(QString("SRInterfacesPorts"));

	dataModel = new CSInterfacesModel();
	ui->tableView->setModel(dataModel);
	CSInterfacesPageComboBoxDelegate* delegate = new CSInterfacesPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->horizontalHeader()->resizeSection(2, 200);
	connect(this->addButton, SIGNAL(clicked()), this, SLOT(slotOnAddButtonClicked()));
	connect(this->deleteButton, SIGNAL(clicked()), this, SLOT(slotOnDeleteButtonClicked()));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &CSInterfacesPage::slotOnLineEditChanged);
	//connect(this->ui->tableView, &QAbstractItemView::clicked, this, &ReceiverPortsPage::slotOnPortElementClicked);
	//connect(this->ui->tableWidget, &QTableWidget::cellChanged, this, &ReceiverPortsPage::slotOnDataElmentTableCellChanged);
	//connect(this->ui->tableView, &CustomTableView::clickEmptyArea, this, &ReceiverPortsPage::slotOnTableViewClickEmptyArea);

}


void CSInterfacesPage::slotOnAddButtonClicked() {
	initAddDialog(); //省内存
	this->addDialog->show();
	connect(this->addDialog, &AddInterfacesDialog::firstRowDataObtained, this, &CSInterfacesPage::slotHandleAddRowData);
}

void CSInterfacesPage::initAddDialog()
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

	QString contentTitile = "Client Server Interfaces";
	QStringList heads = { "Name" ,"Number of Operations","IsService"};
	this->addDialog->addComplexTableRow(row,contentTitile,heads);
}
void CSInterfacesPage::slotOnDeleteButtonClicked()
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

void CSInterfacesPage::slotHandleAddRowData(const QString & firstColumn, const QString & secondColumn, const QString & thirdColumn, const QString &interfacePackage)
{
	// 这里你可以处理第一行的数据
	qDebug() << "First column:" << firstColumn;
	qDebug() << "Second column:" << secondColumn;
	qDebug() << "Third column:" << thirdColumn;
	map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
	if (name2IDMap.find(firstColumn.toStdString() + "_interface") != name2IDMap.end()) {
		QErrorMessage *errorDialog = new QErrorMessage(this);
		errorDialog->setWindowTitle("Error");
		QString message = QString("The interface name '%1'is a duplicate. Inerface names must be unique.").arg(firstColumn);
		errorDialog->showMessage(message);
		return;
	}
	//string id4Interface = MapRecordSingleton::getInstance().getName2IDMap()[secondColumn.toStdString() + "_interface"];
	Util4ConfigXML util4ConfigXML;


	dataModel->insertRows(util4ConfigXML.getCSInterfaces()->getClientServerInterfaces().size(), 1);


	QModelIndex index = ui->tableView->model()->index(util4ConfigXML.getCSInterfaces()->getClientServerInterfaces().size() - 1, 0, QModelIndex());
	bool resName = dataModel->setData(index, QVariant(firstColumn), Qt::EditRole);
	if (resName == false) {
		ui->tableView->model()->removeRows(util4ConfigXML.getCSInterfaces()->getClientServerInterfaces().size() - 1, 1);
		return;
	}

	int numberOfOperations = std::stoi(secondColumn.toStdString());
	vector<OperationPrototype* > operationPrototypes;
	for (int i = 0; i < numberOfOperations; i++) {
		OperationPrototype* operationPrototype = new OperationPrototype();
		operationPrototype->setID(util4ConfigXML.getUUID4());
		operationPrototype->setNAME("operation_" + util4ConfigXML.getCSInterfaces()->getClientServerInterfaces().back()->getNAME() + "_" + std::to_string(i));
		Arguments* arguemnts = new Arguments();
		operationPrototype->setArguments(arguemnts);

		//SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
		//swCalibrationAccess->setValue("ReadOnly");
		SwAddrMethod* swAddrMethod = new SwAddrMethod();
		swAddrMethod->setValue("None");

		//在Variable-Data-Prototype-Type标签中添加标签<Type-Tref>
		//TypeTref* typeTref = new TypeTref();
		//typeTref->setDEST("IMPLEMENTATION-DATA-TYPE");
		//variableDataPrototype->setTypeTref(typeTref);

		//variableDataPrototype->setSwCalibrationAccess(swCalibrationAccess);
		//variableDataPrototype->setSwAddrMethod(swAddrMethod);
		operationPrototypes.push_back(operationPrototype);
	}
	util4ConfigXML.getCSInterfaces()->getClientServerInterfaces().back()->getOperations()->setOperationPrototypes(operationPrototypes);


	index = ui->tableView->model()->index(util4ConfigXML.getCSInterfaces()->getClientServerInterfaces().size() - 1, 1, QModelIndex());
	bool resIsService = dataModel->setData(index, QVariant(thirdColumn), Qt::EditRole);

	util4ConfigXML.getCSInterfaces()->getClientServerInterfaces().back()->setPACKAGE(interfacePackage.toStdString());
}

void CSInterfacesPage::slotOnLineEditChanged(const QString & text)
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
