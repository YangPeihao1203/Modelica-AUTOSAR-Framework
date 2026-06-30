#include "SenderPortsPage.h"

#include <QDebug>
#include <QSplitter>

SenderPortsPage::SenderPortsPage(QWidget * parent) :
	DetailPage(parent)
{
	//this->ui->lineEdit->setText(QString("SenderPorts"));





	ui->tableWidget->setColumnCount(2);
	QStringList heard;
	heard << "DataElement" <<  "InitValue";
	this->ui->tableWidget->setHorizontalHeaderLabels(heard);
	this->ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
	ui->tableWidget->insertRow(0);
	ui->tableWidget->horizontalHeader()->setDefaultSectionSize(200);



		
	dataModel = new SenderPortsModel();
	ui->tableView->setModel(dataModel);
	SenderPortPageComboBoxDelegate* delegate = new SenderPortPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);

	connect(this->addButton, SIGNAL(clicked()), this, SLOT(slotOnAddButtonClicked()));
	connect(this->deleteButton, SIGNAL(clicked()), this, SLOT(slotOnDeleteButtonClicked()));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &SenderPortsPage::slotOnLineEditChanged);
	connect(this->ui->tableView, &QAbstractItemView::clicked, this, &SenderPortsPage::slotOnPortElementClicked);
	connect(this->ui->tableWidget, &QTableWidget::cellChanged, this, &SenderPortsPage::slotOnDataElmentTableCellChanged);
	connect(this->ui->tableView, &CustomTableView::clickEmptyArea, this, &SenderPortsPage::slotOnTableViewClickEmptyArea);

}




void SenderPortsPage::slotOnDeleteButtonClicked()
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



void SenderPortsPage::slotOnAddButtonClicked() {
	initAddDialog(); //省内存
	this->addDialog->show();
	connect(this->addDialog, &AddPortsDialog::firstRowDataObtained, this, &SenderPortsPage::slotHandleAddRowData);
}

void SenderPortsPage::initAddDialog()
{
	this->addDialog = new AddPortsDialog();
	TableDataRow row;

	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	SRInterfaces* srInterfaces = util4ConfigXML->getSRInterfaces();

	// 第一列是文本类型，默认值是"New"
	TableCellData cell1;
	cell1.type = TextType;
	cell1.value = "new";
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

	for (auto srInterface : srInterfaces->getSenderReceiverInterfaces()) {
		cell2.comboBoxOptions << QString::fromStdString(srInterface->getNAME());
	}
	cell2.value = cell2.comboBoxOptions.first(); // 可以设置默认值，如果需要的话

	row.cells.append(cell2);



	// 第三列是选择框，默认值是"Receiver"，但不可编辑
	TableCellData cell3;
	cell3.type = NotEditableTextType;
	cell3.value = "Sender";
	row.cells.append(cell3);
	this->addDialog->addComplexTableRow(row);

}




void SenderPortsPage::slotHandleAddRowData(const QString & firstColumn, const QString & secondColumn, const QString & thirdColumn)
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


	dataModel->insertRows(util4ConfigXML.getSenderPorts()->getSenderPortPrototypes().size(), 1);
	/**/
	QModelIndex index = ui->tableView->model()->index(util4ConfigXML.getSenderPorts()->getSenderPortPrototypes().size() - 1, 0, QModelIndex());
	bool resName=dataModel->setData(index, QVariant(firstColumn), Qt::EditRole);
	index = ui->tableView->model()->index(util4ConfigXML.getSenderPorts()->getSenderPortPrototypes().size() - 1, 1, QModelIndex());
	if (resName == false) {
		ui->tableView->model()->removeRows(util4ConfigXML.getSenderPorts()->getSenderPortPrototypes().size() - 1, 1);
		return;
	}
	dataModel->setData(index, QVariant(secondColumn), Qt::EditRole);

}

void SenderPortsPage::slotOnLineEditChanged(const QString& text)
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

void SenderPortsPage::slotOnPortElementClicked(const QModelIndex & index)
{
	if (!index.isValid()) {
		this->ui->tableWidget->hide();
		this->ui->widget_4->show();
		return;
	}

	Util4ConfigXML util4ConfigXML;
	ui->widget_3->setHidden(false);
	int row = index.row();
	SenderPortPrototype* senderPortPrototype = util4ConfigXML.getSenderPorts()->getSenderPortPrototypes().at(row);
	if (senderPortPrototype->getSenderPortSpecs() == nullptr|| senderPortPrototype->getSenderPortSpecs()->getNonqueuedSenderComSpecs().size()==0) {
		//this->ui->tableWidget->horizontalHeader()->setVisible(false);
		this->ui->tableWidget->hide();
		this->ui->widget_4->show();
	}
	else {
		//this->ui->tableWidget->horizontalHeader()->setVisible(true);
		this->ui->tableWidget->show();
		this->ui->widget_4->hide();
		vector<NonqueuedSenderComSpec*> nonqueuedSenderComSpecList = senderPortPrototype->getSenderPortSpecs()->getNonqueuedSenderComSpecs();
		int index_senderComSpce = 0;
		for (auto nonqueuedSenderComSpec : nonqueuedSenderComSpecList) {
			string NamedataElement = MapRecordSingleton::getInstance().getID2NameMap()[nonqueuedSenderComSpec->getELEMENT_REF_ID()];
			QTableWidgetItem *itemDataElement = new QTableWidgetItem(QString::fromStdString(NamedataElement));
			QTableWidgetItem *itemInitValue;
			if (nonqueuedSenderComSpec->getInitValue()->getNUMERICALVALUESPECIFICATION()) {
				itemInitValue = new QTableWidgetItem(QString::fromStdString(nonqueuedSenderComSpec->getInitValue()->getNUMERICALVALUESPECIFICATION()->getVALUE()->getValue()));//
			}
			else {
				itemInitValue = new QTableWidgetItem("0");
			}
			itemDataElement->setFlags(itemDataElement->flags() ^ Qt::ItemIsEditable);
			ui->tableWidget->setItem(index_senderComSpce, 0, itemDataElement);
			ui->tableWidget->setItem(index_senderComSpce, 1, itemInitValue);
			index_senderComSpce += 1;
		}
		//NonqueuedSenderComSpec* nonqueuedSenderComSpec = senderPortPrototype->getSenderPortSpecs()->getNonqueuedSenderComSpecs().at(0);



	}



}

void SenderPortsPage::slotOnDataElmentTableCellChanged(int row, int column)
{
	qDebug() << row << column;
	QString value = this->ui->tableWidget->item(row, column)->data(Qt::EditRole).toString();
	QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	QModelIndex index = selectedIndexes.first();

	Util4ConfigXML util4ConfigXML;
	SenderPortPrototype* senderPortPrototype = util4ConfigXML.getSenderPorts()->getSenderPortPrototypes().at(index.row());
	vector<NonqueuedSenderComSpec*> nonqueuedSenderComSpecs = senderPortPrototype->getSenderPortSpecs()->getNonqueuedSenderComSpecs();

	if (column == 1) {
		//InitValue* initValue = new InitValue();
		//initValue->setValue(value.toStdString());
		//VALUE* vALUE = new VALUE();
		//vALUE->setValue(value.toStdString());
		//NUMERICALVALUESPECIFICATION* nUMERICALVALUESPECIFICATION = new NUMERICALVALUESPECIFICATION();
		//nUMERICALVALUESPECIFICATION->setVALUE(vALUE);
		//initValue->setNUMERICALVALUESPECIFICATION(nUMERICALVALUESPECIFICATION);

		//nonqueuedSenderComSpecs.at(row)->getInitValue()->getNUMERICALVALUESPECIFICATION()->getVALUE()->setValue(value.toStdString());
		//nonqueuedSenderComSpecs.at(row)->setInitValue(initValue);
		InitValue* initValue = nonqueuedSenderComSpecs.at(row)->getInitValue();
		if (initValue->getNUMERICALVALUESPECIFICATION()) {
			initValue->getNUMERICALVALUESPECIFICATION()->getVALUE()->setValue(value.toStdString());
		}
		else {
			NUMERICALVALUESPECIFICATION* nUM = new NUMERICALVALUESPECIFICATION();
			SHORTLABEL* shortLabel = new SHORTLABEL();
			shortLabel->setValue("DefaultInitValue_Double");
			VALUE* value = new VALUE();
			value->setValue("0");
			nUM->setSHORTLABEL(shortLabel);
			nUM->setVALUE(value);
			initValue->setNUMERICALVALUESPECIFICATION(nUM);
		}
	}
}

void SenderPortsPage::slotOnTableViewClickEmptyArea()
{
	qDebug() << "点击了空白区域";
	this->ui->widget_3->hide();
}




