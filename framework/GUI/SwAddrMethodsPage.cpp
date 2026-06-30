#include"SwAddrMethodsPage.h"

SwAddrMethodsPage::SwAddrMethodsPage(QWidget * parent):
DetailPage(parent)
{
	//this->ui->lineEdit->setText(QString("SwAddrMethodsPage"));
	ui->verticalLayout_2->removeWidget(this->ui->widget_4);
	ui->verticalLayout_2->removeWidget(this->ui->tableWidget);
	this->ui->widget_4->setHidden(true);
	this->ui->tableWidget->setHidden(true);

	initPacakgeWidget();

	//Util4ConfigXML util4ConfigXML;
	dataModel = new SwAddrMethodsModel();
	ui->tableView->setModel(dataModel);
	//ReceiverPortPageComboBoxDelegate* delegate = new ReceiverPortPageComboBoxDelegate(ui->tableView);
	//ui->tableView->setItemDelegateForColumn(1, delegate);

	SwAddrMethodsPageComboBoxDelegate* delegate = new SwAddrMethodsPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->horizontalHeader()->resizeSection(2,200);

	connect(this->addButton, SIGNAL(clicked()), this, SLOT(slotOnAddButtonClicked()));
	connect(this->deleteButton, SIGNAL(clicked()), this, SLOT(slotOnDeleteButtonClicked()));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &SwAddrMethodsPage::slotOnFilterLineEditTextChanged);
	connect(this->ui->tableView, &QAbstractItemView::clicked, this, &SwAddrMethodsPage::slotOnSwAddrMethodClicked);
	connect(this->ui->tableView, &CustomTableView::clickEmptyArea, this, &SwAddrMethodsPage::slotOnTableViewClickEmptyArea);

}


void SwAddrMethodsPage::initPacakgeWidget()
{
	this->ui->verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout"));
	QWidget* widget = new QWidget(this->ui->widget_3);
	widget->setObjectName(QString::fromUtf8("widget"));
	widget->setMinimumSize(QSize(0, 30));
	widget->setMaximumSize(QSize(16777215, 30));
	QHBoxLayout* horizontalLayout = new QHBoxLayout(widget);
	horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
	horizontalLayout->setContentsMargins(-1, 0, 9, 0);
	QLabel* label = new QLabel(widget);
	label->setObjectName(QString::fromUtf8("label"));

	horizontalLayout->addWidget(label);

	packageLineEdit = new QLineEdit(widget);
	packageLineEdit->setObjectName(QString::fromUtf8("lineEdit"));
	packageLineEdit->setText("/DataTypes/SwAddrMethods");
	horizontalLayout->addWidget(packageLineEdit);

	packageButton = new QPushButton(widget);
	packageButton->setObjectName(QString::fromUtf8("pushButton"));

	horizontalLayout->addWidget(packageButton);


	this->ui->verticalLayout_2->addWidget(widget);

	QSpacerItem* verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

	this->ui->verticalLayout_2->addItem(verticalSpacer);
	label->setText(QCoreApplication::translate("Form", "Package:", nullptr));
	packageButton->setText(QCoreApplication::translate("Form", "...", nullptr));
	connect(packageLineEdit, &QLineEdit::editingFinished, this, &SwAddrMethodsPage::slotOnPackageLineEditTextChanged);
	connect(packageButton, &QPushButton::clicked, this, &SwAddrMethodsPage::slotOnPackageButtonClicked);
}



void SwAddrMethodsPage::slotOnAddButtonClicked()
{
	initAddDialog(); //省内存
	this->addDialog->show();
	connect(this->addDialog, &AddSwAddrMethodDialog::firstColDataObtained, this, &SwAddrMethodsPage::slotHandleAddColData);

}

void SwAddrMethodsPage::initAddDialog()
{
	this->addDialog = new AddSwAddrMethodDialog();
	TableDataRow col;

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
	col.cells.append(cell1);




	// 第二列是选择框，可选值为"SectionType"
	TableCellData cell2;
	cell2.type = ComboBoxType;
	QStringList sectionTypes;
	cell2.comboBoxOptions << "Code" << "CalibrationVariables" << "Calprm" << "ConfigData" << "Const" << "ExcludeFromFlash" << "Var";
	
	
	cell2.value = cell2.comboBoxOptions.first(); // 可以设置默认值，如果需要的话

	col.cells.append(cell2);




	// 第三列是文本类型，默认值是"Package"
	TableCellData cell3;
	cell3.type = TextType;
	cell3.value = "/DataTypes/SwAddrMethods";

	col.cells.append(cell3);

	this->addDialog->addComplexTableCol(col);
}
void SwAddrMethodsPage::slotOnDeleteButtonClicked()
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



void SwAddrMethodsPage::slotOnPackageButtonClicked()
{
	qDebug() << "slotOnPackageButtonClicked";
	autosarPackageBrowserDialog = new AUTOSARPackageBrowserDialog();
	autosarPackageBrowserDialog->show();
	connect(autosarPackageBrowserDialog,&AUTOSARPackageBrowserDialog::packagePathApplyed,this,&SwAddrMethodsPage::slotOnApplyPackagePath);

}

void SwAddrMethodsPage::slotHandleAddColData(const QString & firstRow, const QString & secondRow, const QString & thirdRow)
{
	// 这里你可以处理第一行的数据
	qDebug() << "First row:" << firstRow;
	qDebug() << "Second row:" << secondRow;
	qDebug() << "Third row:" << thirdRow;

	/*
	map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
	if (name2IDMap.find(firstColumn.toStdString() + "_port") != name2IDMap.end()) {
		QErrorMessage *errorDialog = new QErrorMessage(this);
		errorDialog->setWindowTitle("Error");
		QString message = QString("The port name '%1'is a duplicate. Port names must be unique.").arg(firstColumn);
		errorDialog->showMessage(message);
		return;
	}
	string id4Interface = MapRecordSingleton::getInstance().getName2IDMap()[secondColumn.toStdString() + "_interface"];
	*/

	Util4ConfigXML util4ConfigXML;
	dataModel->insertRows(util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes().size(), 1);
	/**/
	QModelIndex index = ui->tableView->model()->index(util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes().size() - 1, 0, QModelIndex());
	bool resName = dataModel->setData(index, QVariant(firstRow), Qt::EditRole);
	if (resName == false) {
		ui->tableView->model()->removeRows(util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes().size() - 1, 1);
		return;
	}
	index = ui->tableView->model()->index(util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes().size() - 1, 1, QModelIndex());
	dataModel->setData(index, QVariant(secondRow), Qt::EditRole);
	
	SwAddrMethodPrototype* swAddrMethodPorotype= util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes().back();
	swAddrMethodPorotype->setPACKAGE(thirdRow.toStdString());
}

void SwAddrMethodsPage::slotOnApplyPackagePath(const QString  path)
{
	qDebug() << "slotOnApplyPackagePath: "<<path;
	Util4ConfigXML util4ConfigXML;
	QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	QModelIndex index = selectedIndexes.first();
	int row = index.row();
	vector<SwAddrMethodPrototype*>swAddrMethodPrototypes = util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes();
	SwAddrMethodPrototype* swAddrMethodPrototype = swAddrMethodPrototypes.at(row);

	string oldPath = "Root/Packages" + swAddrMethodPrototype->getPACKAGE();
	swAddrMethodPrototype->setPACKAGE(path.toStdString());
	string newPath = "Root/Packages" + swAddrMethodPrototype->getPACKAGE();
	autosarPackageBrowserDialog->transerPackagePath(oldPath, newPath, swAddrMethodPrototype);

	
	packageLineEdit->setText(QString::fromStdString(swAddrMethodPrototype->getPACKAGE()));
}



void SwAddrMethodsPage::slotOnTableViewClickEmptyArea()
{
	qDebug() << "点击了空白区域";
	this->ui->widget_3->hide();
}

void SwAddrMethodsPage::slotOnSwAddrMethodClicked(const QModelIndex & index)
{
	if (!index.isValid()) {
		this->ui->widget_3->hide();
		return;
	}

	Util4ConfigXML util4ConfigXML;
	vector<SwAddrMethodPrototype*>swAddrMethodPrototypes= util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes();
	SwAddrMethodPrototype* swAddrMethodPrototype=swAddrMethodPrototypes.at(index.row());
	packageLineEdit->setText(QString::fromStdString(swAddrMethodPrototype->getPACKAGE()));
	this->ui->widget_3->show();

}

void SwAddrMethodsPage::slotOnPackageLineEditTextChanged()
{
	const QString & text = packageLineEdit->text();
	qDebug() << "slotOnPackageLineEditTextChanged: " << text;
	if (!text.startsWith("/") || text.endsWith("/")) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	Util4ConfigXML util4ConfigXML;
	QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	QModelIndex index = selectedIndexes.first();
	int row = index.row();
	vector<SwAddrMethodPrototype*>swAddrMethodPrototypes = util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes();
	SwAddrMethodPrototype* swAddrMethodPrototype = swAddrMethodPrototypes.at(row);
	swAddrMethodPrototype->setPACKAGE(text.toStdString());

}

void SwAddrMethodsPage::slotOnFilterLineEditTextChanged(const QString & text)
{
	qDebug() << "slotOnFilterLineEditTextChanged: " << text;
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


