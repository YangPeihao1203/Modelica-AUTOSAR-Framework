#include"AUTOSARMappingsDelegate.h"
#include "ProxyModel.h"

QWidget * FunctionsMappingsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	Util4ConfigXML util4ConfigXML;
	Runnables* runnable = util4ConfigXML.getRunnables();
	for (auto runnableEntity : runnable->getRunnableEntities()) {
		editor->addItem(QString::fromStdString(runnableEntity->getNAME()));
	}
	return editor;
}

void FunctionsMappingsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void FunctionsMappingsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}

QWidget * InportsMappingsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	Util4ConfigXML util4ConfigXML;

	if (index.column() == 1) {
		QStringList dataAccessModeList;
		dataAccessModeList << "ImplicitReceiver" << "ExplicitReceiver" << "QueueExplicitReceive" << "ErrorStatus" << "ModeReceiver" << "IsUpdated" << "EndToEndRead" << "ExplicitReceiveByVal";
		editor->addItems(dataAccessModeList);
	}
	else if (index.column() == 2) {
		ReceiverPorts* receiverPorts=util4ConfigXML.getReceiverPorts();
		for (auto receiverPort : receiverPorts->getReceiverPortPrototypes()) {
			editor->addItem(QString::fromStdString(receiverPort->getNAME()));
		}
	}
	else if (index.column() == 3) {
		InportPrototype* inportPrototype = util4ConfigXML.getInports()->getInportPrototypes().at(index.row());
		for (auto receiverPortPrototype : util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes()) {
			if (receiverPortPrototype->getID() == inportPrototype->getRECEIVED_PORT_REF_ID()) {
				for (auto srInterface :util4ConfigXML.getSRInterfaces()->getSenderReceiverInterfaces()) {
					if (srInterface->getID() == receiverPortPrototype->getINTERFACE_REF_ID()) {
						for (auto dataElement : srInterface->getdataElements()->getVariableDataPrototypes()) {
							editor->addItem(QString::fromStdString(dataElement->getNAME()));
						}
					}
				}
			}
		}
	}

	return editor;

}

void InportsMappingsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void InportsMappingsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}

QWidget * OutportsMappingsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	Util4ConfigXML util4ConfigXML;

	if (index.column() == 1) {
		QStringList dataAccessModeList;
		dataAccessModeList << "ImplicitSend" <<"ImplicitSendByRef"<< "ExplicitSend" << "EndToEndWrite" << "ModeSend"<<"QueuedExplicitSend";
		editor->addItems(dataAccessModeList);
	}
	else if (index.column() == 2) {
		SenderPorts* senderPorts = util4ConfigXML.getSenderPorts();
		for (auto senderPort : senderPorts->getSenderPortPrototypes()) {
			editor->addItem(QString::fromStdString(senderPort->getNAME()));
		}
	}
	else if (index.column() == 3) {
		OutportPrototype* outportPrototype = util4ConfigXML.getOutports()->getOutportPrototypes().at(index.row());
		for (auto senderPortPrototype : util4ConfigXML.getSenderPorts()->getSenderPortPrototypes()) {
			if (senderPortPrototype->getID() == outportPrototype->getSENDER_PORT_REF_ID()) {
				for (auto srInterface : util4ConfigXML.getSRInterfaces()->getSenderReceiverInterfaces()) {
					if (srInterface->getID() == senderPortPrototype->getINTERFACE_REF_ID()) {
						for (auto dataElement : srInterface->getdataElements()->getVariableDataPrototypes()) {
							editor->addItem(QString::fromStdString(dataElement->getNAME()));
						}
					}
				}
			}
		}
	}

	return editor;
}

void OutportsMappingsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void OutportsMappingsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}





QWidget * FunctionCallersMappingsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	Util4ConfigXML util4ConfigXML;


	if (index.column() == 1) {
		ClientPorts* clientPorts = util4ConfigXML.getClientPorts();
		for (auto clientPort : clientPorts->getClientPortPrototypes()) {
			editor->addItem(QString::fromStdString(clientPort->getNAME()));
		}
	}
	else if (index.column() == 2) {
		FunctionCallerPrototype* functionCallerPrototype = util4ConfigXML.getFunctionCallers()->getFunctionCallerPrototypes().at(index.row());
		for (auto clientPortPrototype : util4ConfigXML.getClientPorts()->getClientPortPrototypes()) {
			if (clientPortPrototype->getID() == functionCallerPrototype->getCLIENT_PORT_REF_ID()) {
				for (auto csInterface : util4ConfigXML.getCSInterfaces()->getClientServerInterfaces()) {
					if (csInterface->getID() == clientPortPrototype->getINTERFACE_REF_ID()) {
						for (auto operationPrototype : csInterface->getOperations()->getOperationPrototypes()) {
							editor->addItem(QString::fromStdString(operationPrototype->getNAME()));
						}
					}
				}
			}
		}
	}

	return editor;
}

void FunctionCallersMappingsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void FunctionCallersMappingsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}






QWidget * SignalsStatesMappingsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{

	QComboBox *editor = new QComboBox(parent);
	if (!editor)
		return nullptr;

	
	//const QSortFilterProxyModel *proxyModel = qobject_cast<const QSortFilterProxyModel*>(index.model());
	if (const HighLightProxyTreeModel *proxyModel = qobject_cast<const HighLightProxyTreeModel*>(index.model())) {
		// 获取源模型索引
		QModelIndex sourceIndex = proxyModel->mapToSource(index);
		TreeItem *item = static_cast<TreeItem*>(sourceIndex.internalPointer());

		if (item && item->getItemType() == ItemType::SignalPrototypeType && sourceIndex.column() == 1) {
			// 处理 Signals 类型的数据
			// 你可以根据 item->getData() 设置多选框的状态
			QStringList mapToList;
			mapToList << "Auto" << "ArTypePerInstanceMemory" << "StaticMemory";
			editor->addItems(mapToList);
		}
		else if (item && item->getItemType() == ItemType::StatePrototypeType && sourceIndex.column() == 1) {
			// 处理 States 类型的数据
			// 你可以根据 item->getData() 设置多选框的状态
			QStringList mapToList;
			mapToList << "Auto" << "ArTypePerInstanceMemory" << "StaticMemory";
			editor->addItems(mapToList);
		}
	}
	
	else {
		TreeItem *item = static_cast<TreeItem*>(index.internalPointer());

		if (item && item->getItemType() == ItemType::SignalPrototypeType && index.column() == 1) {
			// 处理 Signals 类型的数据
			// 例如，你可以根据 item->getData() 来设置多选框的状态
			QStringList mapToList;
			mapToList << "Auto" << "ArTypePerInstanceMemory" << "StaticMemory";
			editor->addItems(mapToList);
		}
		else if (item && item->getItemType() == ItemType::StatePrototypeType && index.column() == 1) {
			// 处理 States 类型的数据
			// 例如，你可以根据 item->getData() 来设置多选框的状态
			QStringList mapToList;
			mapToList << "Auto" << "ArTypePerInstanceMemory" << "StaticMemory";
			editor->addItems(mapToList);
		}
	}

	
	return editor;
}

void SignalsStatesMappingsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);

}

void SignalsStatesMappingsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);

}





QWidget * DataTranfersMappingsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	Util4ConfigXML util4ConfigXML;

	if (index.column() == 1) {
		QStringList dataAccessModeList;
		dataAccessModeList << "Implicit" <<  "Explicit" ;
		editor->addItems(dataAccessModeList);
	}
	else if (index.column() == 2) {
		IRVS* irvs = util4ConfigXML.getIRVS();
		for (auto variableDataPrototype : irvs->getVariableDataPrototypes()) {
			editor->addItem(QString::fromStdString(variableDataPrototype->getNAME()));
		}
	}
	return editor;
}

void DataTranfersMappingsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void DataTranfersMappingsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}


QWidget * ParametersMappingsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{

	QComboBox *editor = new QComboBox(parent);
	if (!editor)
		return nullptr;


	//const QSortFilterProxyModel *proxyModel = qobject_cast<const QSortFilterProxyModel*>(index.model());
	if (const HighLightProxyTreeModel *proxyModel = qobject_cast<const HighLightProxyTreeModel*>(index.model())) {
		// 获取源模型索引
		QModelIndex sourceIndex = proxyModel->mapToSource(index);
		TreeItem *item = static_cast<TreeItem*>(sourceIndex.internalPointer());

		if (item && item->getItemType() == ItemType::ModelParameterArgumentPrototpeType && sourceIndex.column() == 1) {
			// 处理 ModelParameterArgumentPrototpeType 类型的数据
			// 你可以根据 item->getData() 设置多选框的状态
		}
		else if (item && item->getItemType() == ItemType::ModelParameterPrototypeType && sourceIndex.column() == 1) {
			// 处理 ModelParameterPrototypeType 类型的数据
			// 你可以根据 item->getData() 设置多选框的状态
			QStringList mapToList;
			mapToList << "Auto" << "SharedParameter" << "ConstantMemory";
			editor->addItems(mapToList);
		}
	}

	else {
		TreeItem *item = static_cast<TreeItem*>(index.internalPointer());

		if (item && item->getItemType() == ItemType::ModelParameterArgumentPrototpeType && index.column() == 1) {
			// 处理 ModelParameterArgumentPrototpeType 类型的数据
			// 例如，你可以根据 item->getData() 来设置多选框的状态

		}
		else if (item && item->getItemType() == ItemType::ModelParameterPrototypeType && index.column() == 1) {
			// 处理 ModelParameterPrototypeType 类型的数据
			// 例如，你可以根据 item->getData() 来设置多选框的状态
			QStringList mapToList;
			mapToList << "Auto" << "SharedParameter" << "ConstantMemory";
			editor->addItems(mapToList);
		}
	}

	return editor;
}

void ParametersMappingsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void ParametersMappingsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}




QWidget * DataStoresMappingsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{

	QComboBox *editor = new QComboBox(parent);
	if (!editor)
		return nullptr;


	//const QSortFilterProxyModel *proxyModel = qobject_cast<const QSortFilterProxyModel*>(index.model());
	if (const HighLightProxyTreeModel *proxyModel = qobject_cast<const HighLightProxyTreeModel*>(index.model())) {
		// 获取源模型索引
		QModelIndex sourceIndex = proxyModel->mapToSource(index);
		TreeItem *item = static_cast<TreeItem*>(sourceIndex.internalPointer());

		if (item && item->getItemType() == ItemType::DataStorePrototypeItem && sourceIndex.column() == 1) {
			// 处理 ModelParameterPrototypeType 类型的数据
			// 你可以根据 item->getData() 设置多选框的状态
			QStringList mapToList;
			mapToList << "Auto" << "ArTypedPerInstanceMemory" << "StaticMemory";
			editor->addItems(mapToList);
		}
	}

	else {
		TreeItem *item = static_cast<TreeItem*>(index.internalPointer());


		if (item && item->getItemType() == ItemType::DataStorePrototypeItem && index.column() == 1) {
			// 处理 ModelParameterPrototypeType 类型的数据
			// 例如，你可以根据 item->getData() 来设置多选框的状态
			QStringList mapToList;
			mapToList << "Auto" << "ArTypedPerInstanceMemory" << "StaticMemory";
			editor->addItems(mapToList);
		}
	}

	return editor;
}

void DataStoresMappingsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void DataStoresMappingsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}



//新加ConnectionsPageComboBoxDelegate
QWidget * ConnectionsPageComboBoxDelegate::createEditor(QWidget * parent, const QStyleOptionViewItem & option, const QModelIndex & index) const
{
	QComboBox *editor = new QComboBox(parent);
	if (index.column() == 2) {
		editor->addItem(QString("false"));
		editor->addItem(QString("true"));
		return editor;
	}
	return nullptr;
}

void ConnectionsPageComboBoxDelegate::setEditorData(QWidget * editor, const QModelIndex & index) const
{
	QString value = index.model()->data(index, Qt::EditRole).toString();
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	comboBox->setCurrentText(value);
}

void ConnectionsPageComboBoxDelegate::setModelData(QWidget * editor, QAbstractItemModel * model, const QModelIndex & index) const
{
	QComboBox *comboBox = static_cast<QComboBox*>(editor);
	model->setData(index, comboBox->currentText(), Qt::EditRole);
}