#include"ReceiverPortsPage.h"
#include <QDebug>
#include <QSplitter>

ReceiverPortsPage::ReceiverPortsPage(QWidget * parent):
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


	ui->tableWidget->setColumnCount(4);
	QStringList heard;
	heard << "DataElement" << "AliveTimeout" << "HandleNeverReceived" << "InitValue";
	this->ui->tableWidget->setHorizontalHeaderLabels(heard);
	this->ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
	ui->tableWidget->insertRow(0);
	ui->tableWidget->horizontalHeader()->setDefaultSectionSize(200);
//	QHBoxLayout *layout = new QHBoxLayout(this);


	//Util4ConfigXML util4ConfigXML;
	dataModel = new ReceiverPortsModel();
	ui->tableView->setModel(dataModel);
	ReceiverPortPageComboBoxDelegate* delegate = new ReceiverPortPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1,delegate);
	connect(this->addButton, SIGNAL(clicked()), this, SLOT(slotOnAddButtonClicked()));
	connect(this->deleteButton, SIGNAL(clicked()),this,SLOT(slotOnDeleteButtonClicked()));
	connect(this->ui->lineEdit,&QLineEdit::textChanged,this,&ReceiverPortsPage::slotOnLineEditChanged);
	connect(this->ui->tableView,&QAbstractItemView::clicked,this, &ReceiverPortsPage::slotOnPortElementClicked);
	connect(this->ui->tableWidget, &QTableWidget::cellChanged, this, &ReceiverPortsPage::slotOnDataElmentTableCellChanged);
	connect(this->ui->tableView, &CustomTableView::clickEmptyArea,this,&ReceiverPortsPage::slotOnTableViewClickEmptyArea);
}




void ReceiverPortsPage::slotOnDeleteButtonClicked()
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
		ui->tableView->model()->removeRows(row,1);
		selectedRowsList.removeLast();
	}
}



void ReceiverPortsPage::slotOnAddButtonClicked() {
	initAddDialog(); //省内存
	this->addDialog->show();
	connect(this->addDialog, &AddPortsDialog::firstRowDataObtained, this, &ReceiverPortsPage::slotHandleAddRowData);
}

void ReceiverPortsPage::initAddDialog()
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
	cell3.value = "Receiver";
	row.cells.append(cell3);
	this->addDialog->addComplexTableRow(row);

}




void ReceiverPortsPage::slotHandleAddRowData(const QString & firstColumn, const QString & secondColumn, const QString & thirdColumn)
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
	string id4Interface = MapRecordSingleton::getInstance().getName2IDMap()[secondColumn.toStdString()+"_interface"];
	Util4ConfigXML util4ConfigXML;
	

	dataModel->insertRows(util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes().size(),1);
	/**/
	QModelIndex index = ui->tableView->model()->index(util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes().size() - 1, 0,QModelIndex());
	bool resName=dataModel->setData(index,QVariant(firstColumn), Qt::EditRole);
	if (resName == false) {
		ui->tableView->model()->removeRows(util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes().size()-1,1);
		return;
	}
	index= ui->tableView->model()->index(util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes().size() - 1, 1, QModelIndex());
	bool resInterface=dataModel->setData(index,QVariant(secondColumn), Qt::EditRole);
}

void ReceiverPortsPage::slotOnLineEditChanged(const QString& text)
{
	if (text!=""){
	proxy = new HighLightProxyModel(QColor(Qt::yellow), ui->tableView);
	proxy->setSourceModel(dataModel);
	ui->tableView->setModel(proxy);

	qDebug() << "text:" << text;
	QRegExp regExp(text,Qt::CaseInsensitive);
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

void ReceiverPortsPage::slotOnPortElementClicked(const QModelIndex & index)
{
	if (!index.isValid()) {
		this->ui->tableWidget->hide();
		this->ui->widget_4->show();
		return;
	}

	Util4ConfigXML util4ConfigXML;
	ui->widget_3->setHidden(false);
	int row = index.row();
	ReceiverPortPrototype* receiverPortPrototype = util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes().at(row);
	if (receiverPortPrototype->getReceiverPortSpecs() == nullptr || receiverPortPrototype->getReceiverPortSpecs()->getNonqueuedReceiverComSpecs().size()==0) {
		//this->ui->tableWidget->horizontalHeader()->setVisible(false);
		this->ui->tableWidget->hide();
		this->ui->widget_4->show();
	}
	else {
		//this->ui->tableWidget->horizontalHeader()->setVisible(true);
		this->ui->tableWidget->show();
		this->ui->widget_4->hide();
		vector<NonqueuedReceiverComSpec*> nonqueuedReceiverComSpecList = receiverPortPrototype->getReceiverPortSpecs()->getNonqueuedReceiverComSpecs();
		int index_spec = 0;
		for (auto nonqueuedReceiverComSpec : nonqueuedReceiverComSpecList) {
			//NonqueuedReceiverComSpec* nonqueuedReceiverComSpec = receiverPortPrototype->getReceiverPortSpecs()->getNonqueuedReceiverComSpecs().at(0);
			string NamedataElement = MapRecordSingleton::getInstance().getID2NameMap()[nonqueuedReceiverComSpec->getELEMENT_REF_ID()];
			QTableWidgetItem *itemDataElement = new QTableWidgetItem(QString::fromStdString(NamedataElement));
			QTableWidgetItem *itemAliveTimeout = new QTableWidgetItem(QString::fromStdString(nonqueuedReceiverComSpec->getAliveTimeout()->getValue()));
			//QTableWidgetItem *itemHandleNerverReceived = new QTableWidgetItem(QString::fromStdString(nonqueuedReceiverComSpec->getHandleNeverReceived()->getValue()));
			QCheckBox *checkBoxHandleNerverReceived = new QCheckBox();

			// 在第一行第三列添加一个居中显示的复选框
			QWidget *checkBoxContainer = new QWidget;

			QHBoxLayout *layout = new QHBoxLayout(checkBoxContainer);
			layout->addWidget(checkBoxHandleNerverReceived);
			layout->setAlignment(Qt::AlignCenter);


			if (nonqueuedReceiverComSpec->getHandleNeverReceived()->getValue() == "true") {
				checkBoxHandleNerverReceived->setChecked(true);
			}
			else {
				checkBoxHandleNerverReceived->setChecked(false);
			}
			QTableWidgetItem *itemInitValue;
			if (nonqueuedReceiverComSpec->getInitValue()->getNUMERICALVALUESPECIFICATION()) {
				itemInitValue = new QTableWidgetItem(QString::fromStdString(nonqueuedReceiverComSpec->getInitValue()->getNUMERICALVALUESPECIFICATION()->getVALUE()->getValue()));
			}
			else {
				itemInitValue = new QTableWidgetItem("0");
			}
			//QTableWidgetItem *itemInitValue = new QTableWidgetItem("e");
			itemDataElement->setFlags(itemDataElement->flags() ^ Qt::ItemIsEditable);
			ui->tableWidget->setItem(index_spec, 0, itemDataElement);
			ui->tableWidget->setItem(index_spec, 1, itemAliveTimeout);
			ui->tableWidget->setCellWidget(index_spec, 2, checkBoxContainer);
			ui->tableWidget->setItem(index_spec, 3, itemInitValue);

			connect(checkBoxHandleNerverReceived, &QCheckBox::stateChanged, this, [this, index_spec](int state) {
				slotOnHandleNerverReceivedStateChanged(state, 2, index_spec);  //2表示的是第三列
			});

			index_spec += 1;
		}

	}

	//AUTOSARBean& autosarBean = util4ConfigXML.getAUTOSARInstance();
	//cout << "hello" << endl;

	
	
}

void ReceiverPortsPage::slotOnDataElmentTableCellChanged(int row, int column)
{
	qDebug() << row << column;
	QString value=this->ui->tableWidget->item(row, column)->data(Qt::EditRole).toString();
	QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	QModelIndex index = selectedIndexes.first();

	Util4ConfigXML util4ConfigXML;
	ReceiverPortPrototype* receiverPortPrototype = util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes().at(index.row());
	vector<NonqueuedReceiverComSpec*> nonqueuedReceiverComSpecs = receiverPortPrototype->getReceiverPortSpecs()->getNonqueuedReceiverComSpecs();
	if (column == 1) {
		AliveTimeout* aliveTimeout = new AliveTimeout();
		aliveTimeout->setValue(value.toStdString());
		nonqueuedReceiverComSpecs.at(row)->setAliveTimeout(aliveTimeout);
	}
	/*
	else if (column == 2) {
		HandleNeverReceived* handleNerverReceived = new HandleNeverReceived();
		Qt::CheckState checkBoxState = this->ui->tableWidget->item(0, column)->checkState();
		if (checkBoxState == Qt::Checked) {
			handleNerverReceived->setValue("true");
		}
		else {
			handleNerverReceived->setValue("false");
		}
		
		nonqueuedReceiverComSpecs.at(0)->setHandleNeverReceived(handleNerverReceived);
	}
	*/
	else if (column == 3) {
		//InitValue* initValue = new InitValue();
		//initValue->setValue(value.toStdString());
		//VALUE* vALUE = new VALUE();
		//vALUE->setValue(value.toStdString());
		//NUMERICALVALUESPECIFICATION* nUMERICALVALUESPECIFICATION = new NUMERICALVALUESPECIFICATION();
		InitValue* initValue=nonqueuedReceiverComSpecs.at(row)->getInitValue();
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
		
		//nUMERICALVALUESPECIFICATION->setVALUE(vALUE);
		//initValue->setNUMERICALVALUESPECIFICATION(nUMERICALVALUESPECIFICATION);

		//nonqueuedReceiverComSpecs.at(row)->setInitValue(initValue);

	}
}

void ReceiverPortsPage::slotOnTableViewClickEmptyArea()
{
	qDebug() << "点击了空白区域" ;
	this->ui->widget_3->hide();
}

void ReceiverPortsPage::slotOnHandleNerverReceivedStateChanged(int state,int col,int index_spec)
{
	if (col==2){//为2，表示的是HandleNerverReceivedState

	QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	QModelIndex index = selectedIndexes.first();
	Util4ConfigXML util4ConfigXML;
	ReceiverPortPrototype* receiverPortPrototype = util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes().at(index.row());
	vector<NonqueuedReceiverComSpec*> nonqueuedReceiverComSpecs = receiverPortPrototype->getReceiverPortSpecs()->getNonqueuedReceiverComSpecs();
	HandleNeverReceived* handleNerverReceived = new HandleNeverReceived();


	if (state == Qt::Checked) {
		handleNerverReceived->setValue("true");
	}
	else {
		handleNerverReceived->setValue("false");
	}

	nonqueuedReceiverComSpecs.at(index_spec)->setHandleNeverReceived(handleNerverReceived);
	

	}
	qDebug() << state <<col<< endl;
}


