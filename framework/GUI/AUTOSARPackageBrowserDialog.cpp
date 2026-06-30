#include "AUTOSARPackageBrowserDialog.h"

AUTOSARPackageBrowserDialog::AUTOSARPackageBrowserDialog(QDialog* parent) :
	QDialog(parent),
	ui(new Ui::AUTOSARPacakgeBrowser)
{
	ui->setupUi(this);
	this->setWindowTitle("AUTOSAR Pacakge Browser");
	//this->ui->treeView->setItemDelegate(new AUTOSARPacakgeDelegate(this));
	dataModel = AUTOSARPackageModel::getInstance();
	this->ui->treeView->setModel(dataModel);
	
	connect(this->ui->addButton,&QPushButton::clicked,this,&AUTOSARPackageBrowserDialog::slotOnAddButtonClicked);
	connect(this->ui->deleteButton, &QPushButton::clicked, this, &AUTOSARPackageBrowserDialog::slotOnDeleteButtonClicked);
	connect(this->ui->applyButton, &QPushButton::clicked, this, &AUTOSARPackageBrowserDialog::slotOnApplyButtonClicked);
	//QModelIndex index = dataModel->index(0, 0, QModelIndex());

	//QIcon icon(":/images/images/FileFolder.png");
	//dataModel->setIcons(icon, nullptr);
	//this->ui->treeView->model()->setData(index, icon, Qt::DecorationRole);
	//this->ui->treeView->expandAll();

//	this->ui->treeView->setRootIndex(dataModel->index(0, 0, QModelIndex()));  // 设置根节点
	//this->ui->treeView->setSelectionMode(QAbstractItemView::SingleSelection);
	//this->ui->treeView->setColumnHidden(1, true);  // 如果有多列，可能需要调整
	//this->ui->treeView->setColumnHidden(2, true);

	// 设置显示图标的方式
	//this->ui->treeView->setUniformRowHeights(true);
	//this->ui->treeView->setItemsExpandable(false);
	//this->ui->treeView->setExpandsOnDoubleClick(false);
	//this->ui->treeView->setIndentation(20);
	//this->ui->treeView->setAnimated(false);
	//this->ui->treeView->viewport()->update();

	
}

void AUTOSARPackageBrowserDialog::slotOnAddButtonClicked() {
	qDebug() << "slotOnAddButtonClicked";
	QItemSelectionModel *selectionModel = ui->treeView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	if (selectedIndexes.size() == 0) {
		return;
	}
	QModelIndex index = selectedIndexes.first();
	dataModel->insertRows(0,1, index);

}
void AUTOSARPackageBrowserDialog::transerPackagePath(string oldPath, string newPath, PathConfiguration * pathConfiguration)
{
	dataModel->transferPackagePath(oldPath,newPath,pathConfiguration);
}
void AUTOSARPackageBrowserDialog::slotOnDeleteButtonClicked()
{
	qDebug() << "slotOnDeleteButtonClicked";
	QItemSelectionModel *selectionModel = ui->treeView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	if (selectedIndexes.size() == 0) {
		return;
	}
	QModelIndex index = selectedIndexes.first();
	
	//int row = index.row();

	bool res=dataModel->removeRows(0,1,index);

	if (!res) {
		QMessageBox::warning(this, "Error", "delete failed, this folder has a child or been referenced by other package path.");
	}

}

void AUTOSARPackageBrowserDialog::slotOnApplyButtonClicked()
{
	qDebug() << "slotOnApplyButtonClicked";
	QItemSelectionModel *selectionModel = ui->treeView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	if (selectedIndexes.size() == 0) {
		this->close();
		return;
	}
	QModelIndex index = selectedIndexes.first();
	PathTreeItem *item = static_cast<PathTreeItem*>(index.internalPointer());
	QString pathAbsolute=item->getAbsolutePath();
	QString prefix = "Root/Packages";
	QString path = pathAbsolute.mid(prefix.length());
	emit packagePathApplyed(path);

	


}
