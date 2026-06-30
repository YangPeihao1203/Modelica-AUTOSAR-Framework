#include"IRVPage.h"

IRVPage::IRVPage(QWidget * parent):
	DetailPage(parent)
{
	//this->ui->lineEdit->setText(QString("IRV"));

	//Util4ConfigXML util4ConfigXML;
	dataModel = new IRVModel();
	ui->tableView->setModel(dataModel);
	IRVPageComboBoxDelegate* delegate = new IRVPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->setItemDelegateForColumn(2, delegate);
	ui->tableView->setItemDelegateForColumn(3, delegate);
	ui->tableView->horizontalHeader()->resizeSection(1, 250);
	ui->tableView->horizontalHeader()->resizeSection(2, 200);
	ui->tableView->horizontalHeader()->resizeSection(3, 200);
	connect(this->addButton, SIGNAL(clicked()), this, SLOT(slotOnAddButtonClicked()));
	connect(this->deleteButton, SIGNAL(clicked()), this, SLOT(slotOnDeleteButtonClicked()));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &IRVPage::slotOnLineEditChanged);

}



void IRVPage::slotOnAddButtonClicked() {
	Util4ConfigXML util4ConfigXML;
	dataModel->insertRows(util4ConfigXML.getIRVS()->getVariableDataPrototypes().size(), 1);
}

void IRVPage::slotOnDeleteButtonClicked()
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

void IRVPage::slotOnLineEditChanged(const QString & text)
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


