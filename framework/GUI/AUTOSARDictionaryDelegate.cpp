#include "AUTOSARDictionaryDelegate.h"
#include <QLineEdit>
QWidget * ReceiverPortPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{

	QComboBox *editor = new QComboBox(parent);
	Util4ConfigXML util4ConfigXML;
	SRInterfaces* sRInterfaces = util4ConfigXML.getSRInterfaces();
	for (auto sRInterface : sRInterfaces->getSenderReceiverInterfaces()) {
		editor->addItem(QString::fromStdString(sRInterface->getNAME()));
	}
	return editor;
}



void ReceiverPortPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{

	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);

}

void ReceiverPortPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{

	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);

}

QWidget * SenderPortPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	Util4ConfigXML util4ConfigXML;
	SRInterfaces* sRInterfaces = util4ConfigXML.getSRInterfaces();
	for (auto sRInterface : sRInterfaces->getSenderReceiverInterfaces()) {
		editor->addItem(QString::fromStdString(sRInterface->getNAME()));
	}
	return editor;
}

void SenderPortPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void SenderPortPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}

//ClientPortPageComboBoxDelegate
QWidget * ClientPortPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	Util4ConfigXML util4ConfigXML;
	CSInterfaces* cSInterfaces = util4ConfigXML.getCSInterfaces();
	//SRInterfaces* sRInterfaces = util4ConfigXML.getSRInterfaces();
	for (auto cSInterface : cSInterfaces->getClientServerInterfaces()) {
		editor->addItem(QString::fromStdString(cSInterface->getNAME()));
	}
	return editor;
}

void ClientPortPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void ClientPortPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}


QWidget * RunnablePageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	editor->addItem(QString("false"));
	editor->addItem(QString("true"));

	return editor;
}

void RunnablePageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void RunnablePageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}

QWidget * IRVPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	if (index.column() == 1) {
		editor->addItem(QString("ReadOnly"));
		editor->addItem(QString("ReadWrite"));
		editor->addItem(QString("NotAccessible"));
		return editor;
	}
	if (index.column() == 2) {
		QLineEdit* lineEdit = new QLineEdit(parent);
		return lineEdit;
	}
	else if (index.column() == 3) {
		editor->addItem(QString("<None>"));
		editor->addItem(QString("CONST"));
		editor->addItem(QString("VAR"));
		return editor;
	}

	return nullptr;

	
}

void IRVPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	if (index.column() == 1) {
		QString value = index.model()->data(index, Qt::EditRole).toString();
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		comboBox->setCurrentText(value);
	}
	else if (index.column() == 2) {
		QLineEdit *lineEdit = static_cast<QLineEdit*>(editor);
		lineEdit->setText("<Edit>");
	}
	else if (index.column() == 3) {
		QString value = index.model()->data(index, Qt::EditRole).toString();
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		comboBox->setCurrentText(value);
	}
}

void IRVPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	if (index.column() == 1) {
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		model->setData(index, comboBox->currentText(), Qt::EditRole);
	}
	else if (index.column() == 2) {
		QLineEdit *lineEdit = qobject_cast<QLineEdit*>(editor);
		model->setData(index, lineEdit->text(), Qt::EditRole);
	}
	else if (index.column() == 3) {
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		model->setData(index, comboBox->currentText(), Qt::EditRole);
	}

}

QWidget * SRInterfacesPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	
		editor->addItem(QString("false"));
		editor->addItem(QString("true"));
		return editor;
	
}

void SRInterfacesPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);

}

void SRInterfacesPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);

}


QWidget * CSInterfacesPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);

	editor->addItem(QString("false"));
	editor->addItem(QString("true"));
	return editor;

}

void CSInterfacesPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);

}

void CSInterfacesPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);

}

QWidget * DataElementsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	if (index.column() == 1) {
		editor->addItem(QString("ReadOnly"));
		editor->addItem(QString("ReadWrite"));
		editor->addItem(QString("NotAccessible"));
		return editor;
	}
	if (index.column() == 2) {
		QLineEdit* lineEdit = new QLineEdit(parent);
		return lineEdit;
	}
	else if (index.column() == 3) {
		editor->addItem(QString("<None>"));
		editor->addItem(QString("CONST"));
		editor->addItem(QString("VAR"));
		return editor;
	}

	return nullptr;
}

void DataElementsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	if (index.column() == 1) {
		QString value = index.model()->data(index, Qt::EditRole).toString();
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		comboBox->setCurrentText(value);
	}
	else if (index.column() == 2) {
		QLineEdit *lineEdit = static_cast<QLineEdit*>(editor);
		lineEdit->setText("<Edit>");
	}
	else if (index.column() == 3) {
		QString value = index.model()->data(index, Qt::EditRole).toString();
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		comboBox->setCurrentText(value);
	}

}

void DataElementsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	if (index.column() == 1) {
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		model->setData(index, comboBox->currentText(), Qt::EditRole);
	}
	else if (index.column() == 2) {
		QLineEdit *lineEdit = qobject_cast<QLineEdit*>(editor);
		model->setData(index, lineEdit->text(), Qt::EditRole);
	}
	else if (index.column() == 3) {
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		model->setData(index, comboBox->currentText(), Qt::EditRole);
	}
}







QWidget * ArgumentsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	if (index.column() == 1) {
		editor->addItem(QString("In"));
		editor->addItem(QString("Out"));
		//editor->addItem(QString("NotAccessible"));
		return editor;
	}

	if (index.column() == 2) {
		editor->addItem(QString("ReadOnly"));
		editor->addItem(QString("ReadWrite"));
		editor->addItem(QString("NotAccessible"));
		return editor;
	}
	if (index.column() == 3) {
		QLineEdit* lineEdit = new QLineEdit(parent);
		return lineEdit;
	}
	else if (index.column() == 4) {
		editor->addItem(QString("<None>"));
		editor->addItem(QString("CONST"));
		editor->addItem(QString("VAR"));
		return editor;
	}

	return nullptr;
}

void ArgumentsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	if (index.column() == 1) {
		QString value = index.model()->data(index, Qt::EditRole).toString();
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		comboBox->setCurrentText(value);
	}
	else if (index.column() == 2) {
		QString value = index.model()->data(index, Qt::EditRole).toString();
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		comboBox->setCurrentText(value);
	}
	else if (index.column() == 3) {
		QLineEdit *lineEdit = static_cast<QLineEdit*>(editor);
		lineEdit->setText("<Edit>");
	}
	else if (index.column() == 4) {
		QString value = index.model()->data(index, Qt::EditRole).toString();
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		comboBox->setCurrentText(value);
	}

}

void ArgumentsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	if (index.column() == 1) {
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		model->setData(index, comboBox->currentText(), Qt::EditRole);
	}
	else if (index.column() == 2) {
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		model->setData(index, comboBox->currentText(), Qt::EditRole);
	}
	else if (index.column() == 3) {
		QLineEdit *lineEdit = qobject_cast<QLineEdit*>(editor);
		model->setData(index, lineEdit->text(), Qt::EditRole);
	}
	else if (index.column() == 4) {
		QComboBox *comboBox = static_cast<QComboBox*>(editor);
		model->setData(index, comboBox->currentText(), Qt::EditRole);
	}
}







QWidget * SwAddrMethodsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	QStringList sectionTypeList;
	sectionTypeList << "Code" << "CalibrationVariables" << "Calprm" << "Code" << "ConfigData" << "Const" << "ExcludeFromFlash" << "Var";
	editor->addItems(sectionTypeList);
	return editor;
}

void SwAddrMethodsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void SwAddrMethodsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}

QWidget * AtomicComponentsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	QStringList sectionTypeList;
	sectionTypeList << "Application" << "ComplexDeviceDriver" << "EcuAbstraction" << "SenderActuator" << "ServiceProxy";
	editor->addItems(sectionTypeList);
	return editor;
}

void AtomicComponentsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void AtomicComponentsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}

void AUTOSARPacakgeDelegate::paint(QPainter * painter, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QStyledItemDelegate::paint(painter, option, index);

	// Get the icon size
	int iconSize = QApplication::style()->pixelMetric(QStyle::PM_SmallIconSize);

	// Adjust the rect to move the icon to the left side
	QRect adjustedRect = option.rect.adjusted(0, 0, -iconSize*3, 0);



	// Draw a yellow folder icon on the left side
	QIcon yellowFolderIcon(":/images/images/FileFolder.png");
	yellowFolderIcon.paint(painter, adjustedRect, Qt::AlignCenter);

}

