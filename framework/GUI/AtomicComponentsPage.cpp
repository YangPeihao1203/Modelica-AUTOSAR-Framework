#include "AtomicComponentsPage.h"

AtomicComponentsPage::AtomicComponentsPage(QWidget * parent):
	SimplePage(parent)
{
	this->ui->widget_3->setHidden(true);
	//this->ui->lineEdit->setText("AtomicComponents");

	dataModel = new AtomicComponentsModel();
	ui->tableView->setModel(dataModel);
	AtomicComponentsPageComboBoxDelegate* delegate = new AtomicComponentsPageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(1, delegate);
	ui->tableView->horizontalHeader()->resizeSection(2, 200);
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AtomicComponentsPage::slotOnLineEditChanged);
}


void AtomicComponentsPage::slotOnLineEditChanged(const QString &text) {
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