#include "AUTOSARDictionaryModel.h"
#include "MapRecordSingleton.h"
#include <QErrorMessage>

ReceiverPortsModel::ReceiverPortsModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	receiverPorts = util4ConfigXML.getReceiverPorts();
	
}

int ReceiverPortsModel::columnCount(const QModelIndex & parent) const
{
	return 2;
}

Qt::ItemFlags ReceiverPortsModel::flags(const QModelIndex & index) const
{
	
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	
	return QAbstractItemModel::flags(index)|Qt::ItemIsEditable;
	//return QAbstractItemModel::flags(index);
}

QVariant ReceiverPortsModel::data(const QModelIndex & index, int role) const 
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= receiverPorts->getReceiverPortPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		ReceiverPortPrototype* receiverPortPrototype = receiverPorts->getReceiverPortPrototypes().at(index.row());
			if (index.column() == 0) {
				return QString::fromStdString(receiverPortPrototype->getNAME());
			}
			if (index.column() == 1) {
				return QString::fromStdString(MapRecordSingleton::getInstance().getID2NameMap()[receiverPortPrototype->getINTERFACE_REF_ID()]);
			}
	}
	
	return QVariant();
}

bool ReceiverPortsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	
	if (index.isValid() && role == Qt::EditRole) {
		ReceiverPortPrototype* receiverPortPrototype = receiverPorts->getReceiverPortPrototypes().at(index.row());
		if (index.column() == 0) {
			
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString()!= QString::fromStdString(receiverPortPrototype->getNAME())&&name2IDMap.find(value.toString().toStdString() + "_port") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The port name '%1'is a duplicate. Port names must be unique.").arg(value.toString());
				errorDialog->showMessage(message);
				return false;
			}
			
			receiverPortPrototype->setNAME(value.toString().toStdString());
		}
		if (index.column() == 1) {
			//string temp = MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_interface"];
			string temp = MapRecordSingleton::getInstance().getID2NameMap()[receiverPortPrototype->getINTERFACE_REF_ID()];
			if (MapRecordSingleton::getInstance().getID2NameMap()[receiverPortPrototype->getINTERFACE_REF_ID()] != value.toString().toStdString()) {
			//	ReceiverPortSpecs* receiverPortSpecs = new ReceiverPortSpecs();
				ReceiverPortSpecs* receiverPortSpecs = new ReceiverPortSpecs();
				receiverPortPrototype->setReceiverPortSpecs(receiverPortSpecs); //当更新了interface，就是更新了元素
			}
			receiverPortPrototype->setINTERFACE_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString()+"_interface"]);

			
		}

		emit dataChanged(index, index);
		return true;
	}
	
	return false;

	
}

int ReceiverPortsModel::rowCount(const QModelIndex & parent) const 
{
	return this->receiverPorts->getReceiverPortPrototypes().size();
}

bool ReceiverPortsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool ReceiverPortsModel::removeRows(int row, int count, const QModelIndex & parent)
{
	
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<ReceiverPortPrototype*>receiverPortPrototypes = receiverPorts->getReceiverPortPrototypes();
	for (int i = 0; i < count; ++i) {
	//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		receiverPortPrototypes.erase(receiverPortPrototypes.begin() + +row+i);
	}
	receiverPorts->setReceiverPortPrototypes(receiverPortPrototypes);
	endRemoveRows();
	
	return true;
	
}


bool ReceiverPortsModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(),row,row+count-1);
	vector<ReceiverPortPrototype*>receiverPortPrototypes = receiverPorts->getReceiverPortPrototypes();
	for (int i = 0; i < count; ++i) {
		ReceiverPortPrototype* newReceiverPortPrototype = new ReceiverPortPrototype();

		//Period* period = new Period();
		//period->setValue("0");
		//newReceiverPortPrototype->setPeriod(period);

		newReceiverPortPrototype->setID(util4ConfigXML.getUUID4());
		ReceiverPortSpecs* receiverPortSpecs = new ReceiverPortSpecs();
		newReceiverPortPrototype->setReceiverPortSpecs(receiverPortSpecs);
		receiverPortPrototypes.insert(receiverPortPrototypes.begin()+row,newReceiverPortPrototype);
	}
	receiverPorts->setReceiverPortPrototypes(receiverPortPrototypes);
	endInsertRows();
	return true;
}

QVariant ReceiverPortsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "Interface";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex ReceiverPortsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex ReceiverPortsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}



//Client


ClientPortsModel::ClientPortsModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	clientPorts = util4ConfigXML.getClientPorts();

}

int ClientPortsModel::columnCount(const QModelIndex & parent) const
{
	return 2;
}

Qt::ItemFlags ClientPortsModel::flags(const QModelIndex & index) const
{

	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}

	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
	//return QAbstractItemModel::flags(index);
}

QVariant ClientPortsModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= clientPorts->getClientPortPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		ClientPortPrototype* clientPortPrototype = clientPorts->getClientPortPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(clientPortPrototype->getNAME());
		}
		if (index.column() == 1) {
			return QString::fromStdString(MapRecordSingleton::getInstance().getID2NameMap()[clientPortPrototype->getINTERFACE_REF_ID()]);
		}
	}

	return QVariant();
}


//todo
bool ClientPortsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{

	if (index.isValid() && role == Qt::EditRole) {
		ClientPortPrototype* clientPortPrototype =clientPorts->getClientPortPrototypes().at(index.row());
		if (index.column() == 0) {
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(clientPortPrototype->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_port") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The port name '%1'is a duplicate. Port names must be unique.").arg(value.toString());
				errorDialog->showMessage(message);
				return false;
			}

			clientPortPrototype->setNAME(value.toString().toStdString());
		}
		if (index.column() == 1) {
			//string temp = MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_interface"];
			string temp = MapRecordSingleton::getInstance().getID2NameMap()[clientPortPrototype->getINTERFACE_REF_ID()];
			if (MapRecordSingleton::getInstance().getID2NameMap()[clientPortPrototype->getINTERFACE_REF_ID()] != value.toString().toStdString()) {
				//	ReceiverPortSpecs* receiverPortSpecs = new ReceiverPortSpecs();
				//todo 20240706
				//receiverPortPrototype->setReceiverPortSpecs(nullptr); //当更新了interface，就是更新了元素
			}
			clientPortPrototype->setINTERFACE_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_interface"]);


		}

		emit dataChanged(index, index);
		return true;
	}

	return false;


}

int ClientPortsModel::rowCount(const QModelIndex & parent) const
{
	return this->clientPorts->getClientPortPrototypes().size();
}

bool ClientPortsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool ClientPortsModel::removeRows(int row, int count, const QModelIndex & parent)
{

	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<ClientPortPrototype*> clientPortPrototypes = clientPorts->getClientPortPrototypes();
	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		clientPortPrototypes.erase(clientPortPrototypes.begin() + +row + i);
	}
	clientPorts->setClientPortPrototypes(clientPortPrototypes);
	endRemoveRows();

	return true;

}


bool ClientPortsModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<ClientPortPrototype*> clientPortPrototypes = clientPorts->getClientPortPrototypes();
	for (int i = 0; i < count; ++i) {
		//ReceiverPortPrototype* newReceiverPortPrototype = new ReceiverPortPrototype();
		ClientPortPrototype* newClientPortPrototype = new ClientPortPrototype();
		//Period* period = new Period();
		//period->setValue("0");
		//newReceiverPortPrototype->setPeriod(period);

		newClientPortPrototype->setID(util4ConfigXML.getUUID4());
		clientPortPrototypes.insert(clientPortPrototypes.begin() + row, newClientPortPrototype);
	}
	clientPorts->setClientPortPrototypes(clientPortPrototypes);
	//receiverPorts->setReceiverPortPrototypes(receiverPortPrototypes);
	endInsertRows();
	return true;
}

QVariant ClientPortsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "Interface";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex ClientPortsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex ClientPortsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}




/*
void ReceiverPortsModel::removeLastRow() {

	int rowLast= receiverPorts->getReceiverPortPrototypes().size()-1;
	removeRows(rowLast,1);
}
*/

SenderPortsModel::SenderPortsModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	senderPorts = util4ConfigXML.getSenderPorts();

}

int SenderPortsModel::columnCount(const QModelIndex & parent) const
{
	return 2;
}

Qt::ItemFlags SenderPortsModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}

	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant SenderPortsModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= senderPorts->getSenderPortPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		SenderPortPrototype* senderPortPrototype = senderPorts->getSenderPortPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(senderPortPrototype->getNAME());
		}
		if (index.column() == 1) {
			return QString::fromStdString(MapRecordSingleton::getInstance().getID2NameMap()[senderPortPrototype->getINTERFACE_REF_ID()]);
		}
	}

	return QVariant();
}

bool SenderPortsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		SenderPortPrototype* senderPortPrototype = senderPorts->getSenderPortPrototypes().at(index.row());
		if (index.column() == 0) {

			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(senderPortPrototype->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_port") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The port name '%1'is a duplicate. Port names must be unique.").arg(value.toString());
				errorDialog->showMessage(message);
				return false;
			}

			senderPortPrototype->setNAME(value.toString().toStdString());
		}
		if (index.column() == 1) {
			//string temp = MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_interface"];
			string temp = MapRecordSingleton::getInstance().getID2NameMap()[senderPortPrototype->getINTERFACE_REF_ID()];
			if (MapRecordSingleton::getInstance().getID2NameMap()[senderPortPrototype->getINTERFACE_REF_ID()] != value.toString().toStdString()) {
				SenderPortSpecs* senderPortSpecs = new SenderPortSpecs();
				senderPortPrototype->setSenderPortSpecs(senderPortSpecs); //当更新了interface，就是更新了元素
			}
			senderPortPrototype->setINTERFACE_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_interface"]);
		}

		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int SenderPortsModel::rowCount(const QModelIndex & parent) const
{
	return this->senderPorts->getSenderPortPrototypes().size();
}

QVariant SenderPortsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "Interface";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex SenderPortsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex SenderPortsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool SenderPortsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool SenderPortsModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<SenderPortPrototype*>senderPortPrototypes = senderPorts->getSenderPortPrototypes();

	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		senderPortPrototypes.erase(senderPortPrototypes.begin() + +row + i);
	}
	senderPorts->setSenderPortPrototypes(senderPortPrototypes);
	endRemoveRows();

	return true;
}

bool SenderPortsModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<SenderPortPrototype*>senderPortPrototypes = senderPorts->getSenderPortPrototypes();
	for (int i = 0; i < count; ++i) {
		SenderPortPrototype* newSenderPortPrototype = new SenderPortPrototype();
		SenderPortSpecs* senderPortSpecs = new SenderPortSpecs();
		newSenderPortPrototype->setSenderPortSpecs(senderPortSpecs);
		newSenderPortPrototype->setID(util4ConfigXML.getUUID4());
		senderPortPrototypes.insert(senderPortPrototypes.begin() + row, newSenderPortPrototype);
	}


	senderPorts->setSenderPortPrototypes(senderPortPrototypes);
	endInsertRows();
	return true;
}



RunnableEntityModel::RunnableEntityModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	runnables = util4ConfigXML.getRunnables();

}


int RunnableEntityModel::columnCount(const QModelIndex & parent) const
{
	return 3;
}

Qt::ItemFlags RunnableEntityModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}

	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant RunnableEntityModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= runnables->getRunnableEntities().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		RunnableEntity* runnableEntity = runnables->getRunnableEntities().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(runnableEntity->getNAME());
		}
		if (index.column() == 1) {
			Symbol* symbol = runnableEntity->getSymbol();
			return QString::fromStdString(symbol->getValue());
		}
		if (index.column() == 2) {
			CanBeInvokedConcurrently* canBeInvokedConcurrently = runnableEntity->getCanBeInvokedConcurrently();
			return QString::fromStdString(canBeInvokedConcurrently->getValue());
		}
	}

	return QVariant();
}

bool RunnableEntityModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		RunnableEntity* runnableEntity = runnables->getRunnableEntities().at(index.row());
		if (index.column() == 0) {

			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(runnableEntity->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_runnable") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The RunnableEntity name '%1'is a duplicate. RunnableEntity names must be unique.").arg(value.toString());
				errorDialog->showMessage(message);
				return true;
			}

			runnableEntity->setNAME(value.toString().toStdString());
		}
		else if (index.column() == 1) {

			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(runnableEntity->getSymbol()->getValue()) && name2IDMap.find(value.toString().toStdString() + "_runnable_symbol") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The AUTOSAR runnable symbol name '%1'is a duplicate. AUTOSAR runnable symbol names must be unique.").arg(value.toString());
				errorDialog->showMessage(message);
				return false;
			}
			Symbol* symbol = new Symbol();
			symbol->setValue(value.toString().toStdString());
			runnableEntity->setSymbol(symbol);
		}

		else if (index.column() == 2) {
			//string temp = MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_interface"];
			
			if (runnableEntity->getCanBeInvokedConcurrently()->getValue()!= value.toString().toStdString()) {
				runnableEntity->getCanBeInvokedConcurrently()->setValue(value.toString().toStdString());
			}
			
		}

		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int RunnableEntityModel::rowCount(const QModelIndex & parent) const
{
	return this->runnables->getRunnableEntities().size();
}

QVariant RunnableEntityModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "symbol";
		}
		else if (section == 2) {
			return "canBeInvokeConcurrently";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex RunnableEntityModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex RunnableEntityModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool RunnableEntityModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool RunnableEntityModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<RunnableEntity*>runnableEntities = runnables->getRunnableEntities();
	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		runnableEntities.erase(runnableEntities.begin() + +row + i);
	}
	runnables->setRunnableEntities(runnableEntities);
	endRemoveRows();

	return true;
}

bool RunnableEntityModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<RunnableEntity*>runnableEntities = runnables->getRunnableEntities();
	for (int i = 0; i < count; ++i) {
		RunnableEntity* runnableEntity = new RunnableEntity();
		runnableEntity->setID(util4ConfigXML.getUUID4());
		runnableEntity->setNAME("new"+std::to_string(row));
		CanBeInvokedConcurrently* canBeInvokedConcurrently = new CanBeInvokedConcurrently();
		canBeInvokedConcurrently->setValue("false");
		Symbol* symbol = new Symbol();
		symbol->setValue("new"+ std::to_string(row));
		runnableEntity->setCanBeInvokedConcurrently(canBeInvokedConcurrently);
		runnableEntity->setSymbol(symbol);
		Events* events = new Events();
		runnableEntity->setEvents(events);
		
		runnableEntities.insert(runnableEntities.begin()+row, runnableEntity);
		map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
		if (name2IDMap.find(runnableEntity->getNAME() + "_runnable") != name2IDMap.end()) {
			QErrorMessage *errorDialog = new QErrorMessage();
			errorDialog->setWindowTitle("Error");
			QString message = QString("The AUTOSAR runnable  name '%1'is a duplicate. AUTOSAR runnable symbol names must be unique.").arg(QString::fromStdString(runnableEntity->getNAME()));
			errorDialog->showMessage(message);
			return false;
		}

		if (name2IDMap.find(runnableEntity->getSymbol()->getValue() + "_runnable_symbol") != name2IDMap.end()) {
			QErrorMessage *errorDialog = new QErrorMessage();
			errorDialog->setWindowTitle("Error");
			QString message = QString("The AUTOSAR runnable symbol name '%1'is a duplicate. AUTOSAR runnable symbol names must be unique.").arg(QString::fromStdString(runnableEntity->getSymbol()->getValue()));
			errorDialog->showMessage(message);
			return false;
		}
	}

	runnables->setRunnableEntities(runnableEntities);
	endInsertRows();
	return true;
}


IRVModel::IRVModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	irvs = util4ConfigXML.getIRVS();
}


int IRVModel::columnCount(const QModelIndex & parent) const
{
	return 4;
}

Qt::ItemFlags IRVModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}

	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant IRVModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= irvs->getVariableDataPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		VariableDataPrototype* variableDataPrototype = irvs->getVariableDataPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(variableDataPrototype->getNAME());
		}
		else if (index.column() == 1) {

			return QString::fromStdString(variableDataPrototype->getSwCalibrationAccess()->getValue());
		}
		else if (index.column() == 2) {
		
			return QString::fromStdString(variableDataPrototype->getDISPLAYFORMAT());
		}
		else if (index.column() == 3) {
			return QString::fromStdString(variableDataPrototype->getSwAddrMethod()->getValue());
		}
	}

	return QVariant();
}

bool IRVModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		VariableDataPrototype* variableDataPrototype = irvs->getVariableDataPrototypes().at(index.row());
		if (index.column() == 0) {
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(variableDataPrototype->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_element") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The IRV name '%1'is a duplicate. IRV names must be unique and different from any element.").arg(value.toString());
				errorDialog->showMessage(message);
				return true;
			}

			variableDataPrototype->setNAME(value.toString().toStdString());
		}
		else if (index.column() == 1) {

			if (value.toString() == QString::fromStdString(variableDataPrototype->getSwCalibrationAccess()->getValue())) {
				return false;
			}
			SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
			swCalibrationAccess->setValue(value.toString().toStdString());
			variableDataPrototype->setSwCalibrationAccess(swCalibrationAccess);
		}
		else if (index.column() == 2) {

			if (value.toString() == QString::fromStdString(variableDataPrototype->getDISPLAYFORMAT())) {
				return false;
			}

			variableDataPrototype->setDISPLAYFORMAT(value.toString().toStdString());
		}

		else if (index.column() == 3) {
			
			if (value.toString() == QString::fromStdString(variableDataPrototype->getSwAddrMethod()->getValue())) {
				return false;
			}
			SwAddrMethod* swAddrMethod = new SwAddrMethod();
			swAddrMethod->setValue(value.toString().toStdString());
			variableDataPrototype->setSwAddrMethod(swAddrMethod);


		}

		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int IRVModel::rowCount(const QModelIndex & parent) const
{
	return this->irvs->getVariableDataPrototypes().size();
}

QVariant IRVModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "SwCalibrationAccess";
		}
		else if (section == 2) {
			return "DisplayFormat";
		}
		else if (section == 3) {
			return "SwAddrMethod";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex IRVModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex IRVModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool IRVModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool IRVModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<VariableDataPrototype*> variableDataPrototypes = irvs->getVariableDataPrototypes();
	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		variableDataPrototypes.erase(variableDataPrototypes.begin() + +row + i);
	}
	irvs->setVariableDataPrototypes(variableDataPrototypes);
	endRemoveRows();

	return true;
}

bool IRVModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<VariableDataPrototype*>variableDataPrototypes = irvs->getVariableDataPrototypes();
	for (int i = 0; i < count; ++i) {
		VariableDataPrototype* variableDataPrototype = new VariableDataPrototype();
		variableDataPrototype->setID(util4ConfigXML.getUUID4());
		variableDataPrototype->setNAME("new" + std::to_string(row));
		SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
		swCalibrationAccess->setValue("ReadOnly");
		SwAddrMethod* swAddrMethond = new SwAddrMethod();
		swAddrMethond->setValue("None");

		//Variable-Data-Prototype标签下添加<Init-Value>标签
		InitValue* initValue = new InitValue();
		ConstantReference* constantReference = new ConstantReference();
		constantReference->setCONSTANT_SPECIFICATION_REF_ID("");
		NUMERICALVALUESPECIFICATION* nUMERICALVALUESPECIFICATION = new NUMERICALVALUESPECIFICATION();
		SHORTLABEL* sHORTLABEL = new SHORTLABEL();
		sHORTLABEL->setValue("DefaultInitValue_Double");
		VALUE* vALUE = new VALUE();
		vALUE->setValue("0");
		nUMERICALVALUESPECIFICATION->setSHORTLABEL(sHORTLABEL);
		nUMERICALVALUESPECIFICATION->setVALUE(vALUE);
		initValue->setConstantReference(constantReference);
		initValue->setNUMERICALVALUESPECIFICATION(nUMERICALVALUESPECIFICATION);
		variableDataPrototype->setInitValue(initValue);
		//在Variable-Data-Prototype-Type标签中添加标签<Type-Tref>
		TypeTref* typeTref = new TypeTref();
		typeTref->setDEST("IMPLEMENTATION-DATA-TYPE");
		typeTref->setValue(util4ConfigXML.getTypeTrefValue());
		variableDataPrototype->setTypeTref(typeTref);

		variableDataPrototype->setSwCalibrationAccess(swCalibrationAccess);
		variableDataPrototype->setSwAddrMethod(swAddrMethond);
		variableDataPrototypes.insert(variableDataPrototypes.begin()+row,variableDataPrototype);
		map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
		if (name2IDMap.find(variableDataPrototype->getNAME() + "_element") != name2IDMap.end()) {
			QErrorMessage *errorDialog = new QErrorMessage();
			errorDialog->setWindowTitle("Error");
			QString message = QString("The AUTOSAR IRV name '%1'is a duplicate. AUTOSAR IRV  names must be unique and different from element.").arg(QString::fromStdString(variableDataPrototype->getNAME()));
			errorDialog->showMessage(message);
			return false;
		}

	}

	irvs->setVariableDataPrototypes(variableDataPrototypes);
	endInsertRows();
	return true;
}


SRInterfacesModel::SRInterfacesModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	srInterfaces = util4ConfigXML.getSRInterfaces();
}

int SRInterfacesModel::columnCount(const QModelIndex & parent) const
{
	return 3;
}

Qt::ItemFlags SRInterfacesModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 2) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant SRInterfacesModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= srInterfaces->getSenderReceiverInterfaces().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		SenderReceiverInterface* senderReceiverInterface = srInterfaces->getSenderReceiverInterfaces().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(senderReceiverInterface->getNAME());
		}
		else if (index.column() == 1) {

			return QString::fromStdString(senderReceiverInterface->getIS_SERVICE());
		}
		else if (index.column() == 2) {

			return QString::fromStdString("$ModelName_interface.arxml");
		}

	}

	return QVariant();
}

bool SRInterfacesModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		SenderReceiverInterface* senderReceiverInterface = srInterfaces->getSenderReceiverInterfaces().at(index.row());
		if (index.column() == 0) {
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(senderReceiverInterface->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_interface") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The Interface name '%1'is a duplicate. Inerfaces names must be unique and different from any element.").arg(value.toString());
				errorDialog->showMessage(message);
				return true;
			}

			senderReceiverInterface->setNAME(value.toString().toStdString());
		}
		else if (index.column() == 1) {

			if (value.toString() == QString::fromStdString(senderReceiverInterface->getIS_SERVICE())) {
				return false;
			}
			senderReceiverInterface->setIS_SERVICE(value.toString().toStdString());
		}


		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int SRInterfacesModel::rowCount(const QModelIndex & parent) const
{
	return this->srInterfaces->getSenderReceiverInterfaces().size();
}

QVariant SRInterfacesModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "IsService";
		}
		else if (section == 2) {
			return "Exported XML File";
		}

	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex SRInterfacesModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex SRInterfacesModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool SRInterfacesModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool SRInterfacesModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<SenderReceiverInterface*> senderReceiverInterfaces = srInterfaces->getSenderReceiverInterfaces();
	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		senderReceiverInterfaces.erase(senderReceiverInterfaces.begin() + +row + i);
	}
	srInterfaces->setSenderReceiverInterfaces(senderReceiverInterfaces);
	endRemoveRows();

	return true;
}

bool SRInterfacesModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<SenderReceiverInterface*>senderReceiverInterfaces = srInterfaces->getSenderReceiverInterfaces();
	
	for (int i = 0; i < count; ++i) {
		SenderReceiverInterface* newSenderReceiverInterface = new SenderReceiverInterface();

		newSenderReceiverInterface->setID(util4ConfigXML.getUUID4());
		newSenderReceiverInterface->setIS_SERVICE("false");
		newSenderReceiverInterface->setPACKAGE("/Interfaces");
		DataElements* dataElements = new DataElements();
		newSenderReceiverInterface->setDataElements(dataElements);
		senderReceiverInterfaces.insert(senderReceiverInterfaces.begin() + row, newSenderReceiverInterface);
	}
	srInterfaces->setSenderReceiverInterfaces(senderReceiverInterfaces);
	endInsertRows();
	return true;
}









CSInterfacesModel::CSInterfacesModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	csInterfaces = util4ConfigXML.getCSInterfaces();
	//if (csInterfaces->getClientServerInterfaces()) {

//	}
}

int CSInterfacesModel::columnCount(const QModelIndex & parent) const
{
	return 3;
}

Qt::ItemFlags CSInterfacesModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 2) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant CSInterfacesModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= csInterfaces->getClientServerInterfaces().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		ClientServerInterface* clientServerInterface = csInterfaces->getClientServerInterfaces().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(clientServerInterface->getNAME());
		}
		else if (index.column() == 1) {

			return QString::fromStdString(clientServerInterface->getIS_SERVICE());
		}
		else if (index.column() == 2) {
			return QString::fromStdString("stub/$ModelName_referenced_elements.arxml");
		}

	}

	return QVariant();
}

bool CSInterfacesModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		ClientServerInterface* clientServerInterface = csInterfaces->getClientServerInterfaces().at(index.row());
		if (index.column() == 0) {
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(clientServerInterface->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_interface") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The Interface name '%1'is a duplicate. Inerfaces names must be unique and different from any element.").arg(value.toString());
				errorDialog->showMessage(message);
				return true;
			}

			clientServerInterface->setNAME(value.toString().toStdString());
		}
		else if (index.column() == 1) {

			if (value.toString() == QString::fromStdString(clientServerInterface->getIS_SERVICE())) {
				return false;
			}
			clientServerInterface->setIS_SERVICE(value.toString().toStdString());
		}


		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int CSInterfacesModel::rowCount(const QModelIndex & parent) const
{
	return this->csInterfaces->getClientServerInterfaces().size();
}

QVariant CSInterfacesModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "IsService";
		}
		else if (section == 2) {
			return "Exported XML File";
		}

	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex CSInterfacesModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex CSInterfacesModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool CSInterfacesModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool CSInterfacesModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<ClientServerInterface*> clientServerInterfaces = csInterfaces->getClientServerInterfaces();
	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		clientServerInterfaces.erase(clientServerInterfaces.begin() + +row + i);
	}
	csInterfaces->setClientServerInterfaces(clientServerInterfaces);
	endRemoveRows();

	return true;
}

bool CSInterfacesModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<ClientServerInterface*>clientServerInterfaces = csInterfaces->getClientServerInterfaces();

	for (int i = 0; i < count; ++i) {
		ClientServerInterface* newClientServerInterface = new ClientServerInterface();

		newClientServerInterface->setID(util4ConfigXML.getUUID4());
		newClientServerInterface->setIS_SERVICE("false");
		newClientServerInterface->setPACKAGE("/Interfaces");
		newClientServerInterface->setEXPORTED_XML_FILE("stub/$ModelName_referenced_elements.arxml");
		Operations* operations = new Operations();
		//DataElements* dataElements = new DataElements();
		newClientServerInterface->setOperations(operations);
		//newSenderReceiverInterface->setDataElements(dataElements);
		clientServerInterfaces.insert(clientServerInterfaces.begin() + row, newClientServerInterface);
	}
	csInterfaces->setClientServerInterfaces(clientServerInterfaces);
	endInsertRows();
	return true;
}















DataElementsModel::DataElementsModel(DataElements* dataElements,QObject* parent) :
	dataElements(dataElements),
	//srInterface(srInterface),
	QAbstractTableModel(parent) {
}

int DataElementsModel::columnCount(const QModelIndex & parent) const
{
	return 4;
}

Qt::ItemFlags DataElementsModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}

	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant DataElementsModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= dataElements->getVariableDataPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		VariableDataPrototype* variableDataPrototype = dataElements->getVariableDataPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(variableDataPrototype->getNAME());
		}
		else if (index.column() == 1) {

			return QString::fromStdString(variableDataPrototype->getSwCalibrationAccess()->getValue());
		}
		else if (index.column() == 2) {

			return QString::fromStdString(variableDataPrototype->getDISPLAYFORMAT());
		}
		else if (index.column() == 3) {
			return QString::fromStdString(variableDataPrototype->getSwAddrMethod()->getValue());
		}
	}

	return QVariant();
}

bool DataElementsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		VariableDataPrototype* variableDataPrototype = dataElements->getVariableDataPrototypes().at(index.row());
		if (index.column() == 0) {
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(variableDataPrototype->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_element"+dataElements->getInterfaceNameSpace()) != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The DataElement name '%1'is a duplicate. DataElement names must be unique and different from any element.").arg(value.toString());
				errorDialog->showMessage(message);
				return true;
			}

			variableDataPrototype->setNAME(value.toString().toStdString());
		}
		else if (index.column() == 1) {

			if (value.toString() == QString::fromStdString(variableDataPrototype->getSwCalibrationAccess()->getValue())) {
				return false;
			}
			SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
			swCalibrationAccess->setValue(value.toString().toStdString());
			variableDataPrototype->setSwCalibrationAccess(swCalibrationAccess);
		}
		else if (index.column() == 2) {

			if (value.toString() == QString::fromStdString(variableDataPrototype->getDISPLAYFORMAT())) {
				return false;
			}
			variableDataPrototype->setDISPLAYFORMAT(value.toString().toStdString());
		}

		else if (index.column() == 3) {

			if (value.toString() == QString::fromStdString(variableDataPrototype->getSwAddrMethod()->getValue())) {
				return false;
			}
			SwAddrMethod* swAddrMethod = new SwAddrMethod();
			swAddrMethod->setValue(value.toString().toStdString());
			variableDataPrototype->setSwAddrMethod(swAddrMethod);


		}

		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int DataElementsModel::rowCount(const QModelIndex & parent) const
{
	return dataElements->getVariableDataPrototypes().size();
}

QVariant DataElementsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "SwCalibrationAccess";
		}
		else if (section == 2) {
			return "DisplayFormat";
		}
		else if (section == 3) {
			return "SwAddrMethod";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex DataElementsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex DataElementsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool DataElementsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool DataElementsModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<VariableDataPrototype*> variableDataPrototypes = dataElements->getVariableDataPrototypes();
	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		variableDataPrototypes.erase(variableDataPrototypes.begin() + +row + i);
	}
	dataElements->setVariableDataPrototypes(variableDataPrototypes);
	endRemoveRows();

	return true;
}

bool DataElementsModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<VariableDataPrototype*>variableDataPrototypes = dataElements->getVariableDataPrototypes();
	for (int i = 0; i < count; ++i) {
		VariableDataPrototype* variableDataPrototype = new VariableDataPrototype();
		variableDataPrototype->setID(util4ConfigXML.getUUID4());
		variableDataPrototype->setNAME("new" + std::to_string(row));
		SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
		swCalibrationAccess->setValue("ReadOnly");
		SwAddrMethod* swAddrMethond = new SwAddrMethod();
		swAddrMethond->setValue("None");
		variableDataPrototype->setSwCalibrationAccess(swCalibrationAccess);
		variableDataPrototype->setSwAddrMethod(swAddrMethond);
		variableDataPrototype->setDISPLAYFORMAT("");

		map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
		if (name2IDMap.find(variableDataPrototype->getNAME() + "_element"+dataElements->getInterfaceNameSpace()) != name2IDMap.end()) {
			QErrorMessage *errorDialog = new QErrorMessage();
			errorDialog->setWindowTitle("Error");
			QString message = QString("The AUTOSAR DataElement name '%1'is a duplicate. AUTOSAR DataElement  names must be unique and different from element.").arg(QString::fromStdString(variableDataPrototype->getNAME()));
			errorDialog->showMessage(message);
			return false;
		}
		TypeTref* typeTref = new TypeTref();
		typeTref->setDEST("IMPLEMENTATION-DATA-TYPE");
		typeTref->setValue(util4ConfigXML.getTypeTrefValue());
		variableDataPrototype->setTypeTref(typeTref);


		variableDataPrototypes.insert(variableDataPrototypes.begin() + row, variableDataPrototype);


	}

	dataElements->setVariableDataPrototypes(variableDataPrototypes);
	endInsertRows();
	return true;
}





ArgumentsModel::ArgumentsModel(Arguments* arguments, QObject* parent) :
	arguments(arguments),
	//srInterface(srInterface),
	QAbstractTableModel(parent) {
}

int ArgumentsModel::columnCount(const QModelIndex & parent) const
{
	return 5;
}

Qt::ItemFlags ArgumentsModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}

	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant ArgumentsModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= arguments->getArgumentPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		ArgumentPrototype* argumentPrototype = arguments->getArgumentPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(argumentPrototype->getNAME());
		}
		else if (index.column() == 1) {
			return QString::fromStdString(argumentPrototype->getDirection()->getValue());
		}
		else if (index.column() == 2) {
			return QString::fromStdString(argumentPrototype->getSwCalibrationAccess()->getValue());
		}
		else if (index.column() == 3) {

			return QString::fromStdString(argumentPrototype->getDISPLAYFORMAT());
		}
		else if (index.column() == 4) {
			return QString::fromStdString(argumentPrototype->getSwAddrMethod()->getValue());
		}
	}

	return QVariant();
}

bool ArgumentsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		ArgumentPrototype* argumentPrototype = arguments->getArgumentPrototypes().at(index.row());
		if (index.column() == 0) {
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(argumentPrototype->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_argument" + argumentPrototype->getOperationNameSpace()) != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The Argument name '%1'is a duplicate.Argument names must be unique and different from any element.").arg(value.toString());
				errorDialog->showMessage(message);
				return true;
			}

			argumentPrototype->setNAME(value.toString().toStdString());
		}
		else if (index.column() == 1) {

			if (value.toString() == QString::fromStdString(argumentPrototype->getDirection()->getValue())) {
				return false;
			}
			Direction* direction = new Direction();
			direction->setValue(value.toString().toStdString());
			argumentPrototype->setDirection(direction);
			//SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
			//swCalibrationAccess->setValue(value.toString().toStdString());
			//variableDataPrototype->setSwCalibrationAccess(swCalibrationAccess);
		}
		else if (index.column() == 2) {

			if (value.toString() == QString::fromStdString(argumentPrototype->getSwCalibrationAccess()->getValue())) {
				return false;
			}
			SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
			swCalibrationAccess->setValue(value.toString().toStdString());
			argumentPrototype->setSwCalibrationAccess(swCalibrationAccess);
		}
		else if (index.column() == 3) {

			if (value.toString() == QString::fromStdString(argumentPrototype->getDISPLAYFORMAT())) {
				return false;
			}
			argumentPrototype->setDISPLAYFORMAT(value.toString().toStdString());
		}

		else if (index.column() == 4) {

			if (value.toString() == QString::fromStdString(argumentPrototype->getSwAddrMethod()->getValue())) {
				return false;
			}
			SwAddrMethod* swAddrMethod = new SwAddrMethod();
			swAddrMethod->setValue(value.toString().toStdString());
			argumentPrototype->setSwAddrMethod(swAddrMethod);
		}

		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int ArgumentsModel::rowCount(const QModelIndex & parent) const
{
	return arguments->getArgumentPrototypes().size();
}

QVariant ArgumentsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "Direction";
		}
		else if (section == 2) {
			return "SwCalibrationAccess";
		}
		else if (section == 3) {
			return "DisplayFormat";
		}
		else if (section == 4) {
			return "SwAddrMethod";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex ArgumentsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex ArgumentsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool ArgumentsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool ArgumentsModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	//vector<VariableDataPrototype*> variableDataPrototypes = dataElements->getVariableDataPrototypes();
	vector<ArgumentPrototype*> argumentPrototypes = arguments->getArgumentPrototypes();

	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		argumentPrototypes.erase(argumentPrototypes.begin() + +row + i);
	}
	arguments->setArgumentPrototypes(argumentPrototypes);
	//dataElements->setVariableDataPrototypes(variableDataPrototypes);
	endRemoveRows();

	return true;
}

bool ArgumentsModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<ArgumentPrototype*> argumentPrototypes = arguments->getArgumentPrototypes();
	//vector<VariableDataPrototype*>variableDataPrototypes = dataElements->getVariableDataPrototypes();
	
	for (int i = 0; i < count; ++i) {
		ArgumentPrototype* argumentPrototype = new ArgumentPrototype();
		//VariableDataPrototype* variableDataPrototype = new VariableDataPrototype();
		argumentPrototype->setID(util4ConfigXML.getUUID4());
		argumentPrototype->setNAME("new" + std::to_string(row));
		SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
		swCalibrationAccess->setValue("ReadOnly");
		SwAddrMethod* swAddrMethond = new SwAddrMethod();
		swAddrMethond->setValue("None");
		Direction* direction = new Direction();
		direction->setValue("In");
		argumentPrototype->setSwCalibrationAccess(swCalibrationAccess);
		argumentPrototype->setSwAddrMethod(swAddrMethond);
		argumentPrototype->setDISPLAYFORMAT("");
		argumentPrototype->setDirection(direction);

		map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
		if (name2IDMap.find(argumentPrototype->getNAME() + "_argument" + argumentPrototype->getOperationNameSpace()) != name2IDMap.end()) {
			QErrorMessage *errorDialog = new QErrorMessage();
			errorDialog->setWindowTitle("Error");
			QString message = QString("The AUTOSAR Argument name '%1'is a duplicate. AUTOSAR Argument names must be unique and different from element.").arg(QString::fromStdString(argumentPrototype->getNAME()));
			errorDialog->showMessage(message);
			return false;
		}


		argumentPrototypes.insert(argumentPrototypes.begin() + row, argumentPrototype);


	}

	//dataElements->setVariableDataPrototypes(variableDataPrototypes);
	arguments->setArgumentPrototypes(argumentPrototypes);
	endInsertRows();
	return true;
}
















OperationsModel::OperationsModel(Operations* operations, QObject* parent):
	operations(operations),
	//srInterface(srInterface),
	QAbstractTableModel(parent) {
}

int OperationsModel::columnCount(const QModelIndex & parent) const
{
	return 1;
}

Qt::ItemFlags OperationsModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}

	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant OperationsModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= operations->getOperationPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		OperationPrototype* operationPrototype = operations->getOperationPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(operationPrototype->getNAME());
		}
	}
	return QVariant();
}

bool OperationsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		OperationPrototype* operationPrototype = operations->getOperationPrototypes().at(index.row());
		if (index.column() == 0) {
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(operationPrototype->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_operation" + operations->getInterfaceNameSpace()) != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The Operation name '%1'is a duplicate. Operation names must be unique and different from any element.").arg(value.toString());
				errorDialog->showMessage(message);
				return true;
			}
			operationPrototype->setNAME(value.toString().toStdString());
		}
		emit dataChanged(index, index);
		return true;
	}
	return false;
}

int OperationsModel::rowCount(const QModelIndex & parent) const
{
	return operations->getOperationPrototypes().size();
}

QVariant OperationsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex OperationsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex OperationsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool OperationsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool OperationsModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<OperationPrototype*> operationPrototypes = operations->getOperationPrototypes();
	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		operationPrototypes.erase(operationPrototypes.begin() + +row + i);
	}
	operations->setOperationPrototypes(operationPrototypes);

	endRemoveRows();

	return true;
}

bool OperationsModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<OperationPrototype*> operationPrototypes = operations->getOperationPrototypes();
	for (int i = 0; i < count; ++i) {
		OperationPrototype* operationPrototype = new OperationPrototype();
		operationPrototype->setID(util4ConfigXML.getUUID4());
		operationPrototype->setNAME("new" + std::to_string(row));
		Arguments* arguments = new Arguments();
		operationPrototype->setArguments(arguments);

		map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
		if (name2IDMap.find(operationPrototype->getNAME() + "_operation" + operations->getInterfaceNameSpace()) != name2IDMap.end()) {
			QErrorMessage *errorDialog = new QErrorMessage();
			errorDialog->setWindowTitle("Error");
			QString message = QString("The AUTOSAR Operation name '%1'is a duplicate. AUTOSAR Operation  names must be unique and different from element.").arg(QString::fromStdString(operationPrototype->getNAME()));
			errorDialog->showMessage(message);
			return false;
		}


		operationPrototypes.insert(operationPrototypes.begin() + row, operationPrototype);


	}

	operations->setOperationPrototypes(operationPrototypes);
	endInsertRows();
	return true;
}




SwAddrMethodsModel::SwAddrMethodsModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	swAddrMethods = util4ConfigXML.getSwAddrMethods();
}


int SwAddrMethodsModel::columnCount(const QModelIndex & parent) const
{
	return 3;
}

Qt::ItemFlags SwAddrMethodsModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 2) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant SwAddrMethodsModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= swAddrMethods->getSwAddrMethodPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		SwAddrMethodPrototype* swAddrMethodPrototype = swAddrMethods->getSwAddrMethodPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(swAddrMethodPrototype->getNAME());
		}
		else if (index.column() == 1) {

			return QString::fromStdString(swAddrMethodPrototype->getSECTION_TYPE());
		}
		else if (index.column() == 2) {

			return QString::fromStdString(swAddrMethodPrototype->getEXPORT_XML_FILE());
		}

	}

	return QVariant();
}

bool SwAddrMethodsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		SwAddrMethodPrototype* swAddrMethodPrototype = swAddrMethods->getSwAddrMethodPrototypes().at(index.row());
		if (index.column() == 0) {
			/*
			map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
			if (value.toString() != QString::fromStdString(variableDataPrototype->getNAME()) && name2IDMap.find(value.toString().toStdString() + "_element") != name2IDMap.end()) {
				QErrorMessage *errorDialog = new QErrorMessage();
				errorDialog->setWindowTitle("Error");
				QString message = QString("The DataElement name '%1'is a duplicate. DataElement names must be unique and different from any element.").arg(value.toString());
				errorDialog->showMessage(message);
				return true;
			}
			*/
			swAddrMethodPrototype->setNAME(value.toString().toStdString());
		}
		else if (index.column() == 1) {

			/*
			if (value.toString() == QString::fromStdString(variableDataPrototype->getSwCalibrationAccess()->getValue())) {
				return false;
			}
			SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
			swCalibrationAccess->setValue(value.toString().toStdString());
			variableDataPrototype->setSwCalibrationAccess(swCalibrationAccess);
			*/
			swAddrMethodPrototype->setSECTION_TYPE(value.toString().toStdString());
		}

		else if (index.column() == 3) {

			/*
			if (value.toString() == QString::fromStdString(variableDataPrototype->getSwAddrMethod()->getValue())) {
				return false;
			}
			SwAddrMethod* swAddrMethod = new SwAddrMethod();
			swAddrMethod->setValue(value.toString().toStdString());
			variableDataPrototype->setSwAddrMethod(swAddrMethod);
			*/
			swAddrMethodPrototype->setEXPORT_XML_FILE(value.toString().toStdString());

		}

		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int SwAddrMethodsModel::rowCount(const QModelIndex & parent) const
{
	return swAddrMethods->getSwAddrMethodPrototypes().size();
}

QVariant SwAddrMethodsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "SectionType";
		}
		else if (section == 2) {
			return "Exported XML File";
		}

	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex SwAddrMethodsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex SwAddrMethodsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool SwAddrMethodsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool SwAddrMethodsModel::removeRows(int row, int count, const QModelIndex & parent)
{
	beginRemoveRows(QModelIndex(), row, row + count - 1);
	vector<SwAddrMethodPrototype*> swAddrMethodPrototypes = swAddrMethods->getSwAddrMethodPrototypes();
	for (int i = 0; i < count; ++i) {
		//	receiverPorts->getReceiverPortPrototypes().erase(receiverPorts->getReceiverPortPrototypes().begin() + i);
		swAddrMethodPrototypes.erase(swAddrMethodPrototypes.begin() + +row + i);
	}
	swAddrMethods->setSwAddrMethodPrototypes(swAddrMethodPrototypes);
	endRemoveRows();

	return true;
}

bool SwAddrMethodsModel::insertRows(int row, int count, const QModelIndex & parent)
{

	Util4ConfigXML util4ConfigXML;
	beginInsertRows(QModelIndex(), row, row + count - 1);
	vector<SwAddrMethodPrototype*> swAddrMethodPrototypes = swAddrMethods->getSwAddrMethodPrototypes();
	for (int i = 0; i < count; ++i) {
		SwAddrMethodPrototype* swAddrMethodPrototype = new SwAddrMethodPrototype();
		swAddrMethodPrototype->setID(util4ConfigXML.getUUID4());
		swAddrMethodPrototype->setNAME("new" + std::to_string(row));
		swAddrMethodPrototype->setSECTION_TYPE("Var");
		swAddrMethodPrototype->setEXPORT_XML_FILE("$ModelName_datatype.arxml");
		swAddrMethodPrototype->setPACKAGE("/DataTypes/SwAddrMethonds");

		swAddrMethodPrototypes.insert(swAddrMethodPrototypes.begin() + row, swAddrMethodPrototype);



	}

	swAddrMethods->setSwAddrMethodPrototypes(swAddrMethodPrototypes);
	endInsertRows();
	return true;
}





AtomicComponentsModel::AtomicComponentsModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	swcComponent = util4ConfigXML.getSwcComponent();
}
int AtomicComponentsModel::columnCount(const QModelIndex & parent) const
{
	return 3;
}

Qt::ItemFlags AtomicComponentsModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 2) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);

		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant AtomicComponentsModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		if (index.column() == 0) {
			return QString::fromStdString(swcComponent->getNAME());
		}
		if (index.column() == 1) {
			return QString::fromStdString(swcComponent->getKIND());
		}
		if (index.column() == 2) {
			return QString::fromStdString("Exported XML File");
		}
	}
	return QVariant();
}

bool AtomicComponentsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		if (index.column() == 0) {
			swcComponent->setNAME(value.toString().toStdString());
			
		}
		else if (index.column() == 1) {
			swcComponent->setKIND(value.toString().toStdString());
			
		}
		emit dataChanged(index,index);
		return true;
	}



	return false;
}

int AtomicComponentsModel::rowCount(const QModelIndex & parent) const
{
	return 1;
}

QVariant AtomicComponentsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Name";
		}
		else if (section == 1) {
			return "Kind";
		}
		else if (section == 2) {
			return "Exported XML File";
		}

	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex AtomicComponentsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex AtomicComponentsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool AtomicComponentsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool AtomicComponentsModel::removeRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

bool AtomicComponentsModel::insertRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

AUTOSARPackageModel *AUTOSARPackageModel::instance = nullptr;
AUTOSARPackageModel::AUTOSARPackageModel( QObject *parent)
	: QAbstractItemModel(parent) {
	/*
	QVector<QVariant> rootData;

	for (const QString &header : headers) {
		rootData << QVariant(header);
	}

	rootItem = new TreeItem(rootData);

	rootItem->setItemType(ItemType::RootType);
	*/
	QVector<QVariant> rootData;
	rootData << QString::fromStdString("Root");
	rootItem= new PathTreeItem(rootData);
	name2PathTreeItemMap["Root"] = rootItem;
	setupModelData();

	Util4ConfigXML util4ConfigXML;
	util4ConfigXML.getSwcComponent()->getComponentXMLOptions()->addObserver(this);
	util4ConfigXML.getSRInterfaces()->addObserver(this);
	for (auto srInterface : util4ConfigXML.getSRInterfaces()->getSenderReceiverInterfaces()) {
		srInterface->addObserver(this);
	}
	util4ConfigXML.getSwAddrMethods()->addObserver(this);
	for (auto swAddrMethodPrototype : util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes()) {
		swAddrMethodPrototype->addObserver(this);
	}
	util4ConfigXML.getXMLOptions()->getPackagePaths()->addObserver(this);
	util4ConfigXML.getXMLOptions()->getAdditionalPackages()->addObserver(this);

}

AUTOSARPackageModel::~AUTOSARPackageModel()
{
	delete rootItem;
}



AUTOSARPackageModel *AUTOSARPackageModel::getInstance(QObject *parent) {
	// If the instance has not been created, create a new one
	if (!instance) {
		instance = new AUTOSARPackageModel(parent);
	}
	return instance;
}

QVariant AUTOSARPackageModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid())
		return QVariant();

	TreeItem *item = getItem(index);
	if (!item)
		return QVariant();

	if (role == Qt::DisplayRole || role == Qt::EditRole)
		return item->data(index.column());
	else if (role == Qt::DecorationRole)
		return item->icon();
	return QVariant();
}

QVariant AUTOSARPackageModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	return QVariant();
}

Qt::ItemFlags AUTOSARPackageModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}

	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
	
}

QModelIndex AUTOSARPackageModel::index(int row, int column, const QModelIndex & parent) const
{
	if (!hasIndex(row, column, parent))
		return QModelIndex();

	TreeItem *parentItem = getItem(parent);
	if (!parentItem)
		return QModelIndex();

	TreeItem *childItem = parentItem->child(row);
	if (childItem)
		return createIndex(row, column, childItem);
	else
		return QModelIndex();
}

QModelIndex AUTOSARPackageModel::parent(const QModelIndex & index) const
{
	if (!index.isValid())
		return QModelIndex();

	TreeItem *childItem = getItem(index);
	TreeItem *parentItem = childItem->parentItem();

	if (parentItem == rootItem || !parentItem)
		return QModelIndex();

	return createIndex(parentItem->row(), 0, parentItem);
}

bool AUTOSARPackageModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
	if (!index.isValid())
		return false;

	PathTreeItem *item = static_cast<PathTreeItem*>(index.internalPointer());
	if (!item ||item->getAbsolutePath()=="Root/Packages")
		return false;
	string oldPath = item->getAbsolutePath().toStdString();
	auto it = name2PathTreeItemMap.find(oldPath);
	if (it != name2PathTreeItemMap.end()) {

		item->setData(0, value);
		name2PathTreeItemMap[item->getAbsolutePath().toStdString()] = name2PathTreeItemMap[oldPath];
		// 找到了要删除的记录
	//	name2PathTreeItemMap.erase(it);
		std::cout << "Record with key '" << oldPath << "' removed." << std::endl;

		for (auto pathConfiguratin:item->getPathConfigurationSet()) {
			pathConfiguratin->updatePath(oldPath,item->getAbsolutePath().toStdString());
		}
	}
	else {
		return false;
	}

	// 设置图标路径
	//item->setIcon(value);

	// 发送数据变更的信号通知视图更新
	emit dataChanged(index, index);

	return true;
}
int AUTOSARPackageModel::rowCount(const QModelIndex & parent) const
{
	TreeItem *parentItem = getItem(parent);
	return parentItem ? parentItem->childCount() : 0;
}

int AUTOSARPackageModel::columnCount(const QModelIndex & parent) const
{
	Q_UNUSED(parent);
	return 1;
}

void AUTOSARPackageModel::setupModelData()
{
	//rootItem->removeChild(name2PathTreeItemMap["Roots/Packages"]);
	//for (const auto& pair : name2PathTreeItemMap) {
	//	delete pair.second;
	//	}
	name2PathTreeItemMap.clear();
	Util4ConfigXML util4ConfigXML;
	ComponentXMLOptions* componentXMLOptions=util4ConfigXML.getSwcComponent()->getComponentXMLOptions();
	PathTreeItem *packagesItem = new PathTreeItem({ "Packages" }, rootItem);
	//packagesItem->setIcon(":/images/images/FileFolder.png");
	rootItem->appendChild(packagesItem);
	name2PathTreeItemMap["Root/Packages"] = packagesItem;
	handleConfigurationPaths(packagesItem, componentXMLOptions);
	SRInterfaces* srInterfaces= util4ConfigXML.getSRInterfaces();
	for (auto srInterface : srInterfaces->getSenderReceiverInterfaces()) {
		handleConfigurationPaths(packagesItem, srInterface);
	}
	SwAddrMethods* swAddrMethods=util4ConfigXML.getSwAddrMethods();
	for (auto swAddrMethod : swAddrMethods->getSwAddrMethodPrototypes()) {
		handleConfigurationPaths(packagesItem, swAddrMethod);
	}
	PackagePaths* packagePaths = util4ConfigXML.getXMLOptions()->getPackagePaths();
	handleConfigurationPaths(packagesItem,packagePaths);

	AdditionalPackages* additionalPacakges = util4ConfigXML.getXMLOptions()->getAdditionalPackages();
	handleConfigurationPaths(packagesItem, additionalPacakges);

	
}

PathTreeItem * AUTOSARPackageModel::getItem(const QModelIndex & index) const
{
	if (index.isValid()) {
		PathTreeItem *item = static_cast<PathTreeItem*>(index.internalPointer());
		if (item)
			return item;
	}
	return rootItem;
}

bool AUTOSARPackageModel::insertRows(int row, int count, const QModelIndex & parent)
{
	Util4ConfigXML util4ConfigXML;
	beginInsertRows(parent, row, row + count - 1);
	PathTreeItem *item = getItem(parent);
	PathTreeItem* itemChild = new PathTreeItem({ QString::fromStdString("new") + QString::number(item->childCount()) }, item);
	string temp = itemChild->getAbsolutePath().toStdString();
	name2PathTreeItemMap[itemChild->getAbsolutePath().toStdString()] = itemChild;
	item->appendChild(itemChild);

	endInsertRows();
	return true;
}

bool AUTOSARPackageModel::removeRows(int row, int count, const QModelIndex & parent)
{
	
	PathTreeItem *item = getItem(parent);
	
	
	
	if (item->getPathConfigurationSet().size() == 0 && item->childCount() == 0) {
		if (item->parentItem()) {
			beginRemoveRows(this->parent(parent), row, row + count - 1);
			TreeItem* itemParent = item->parentItem();
			auto it = name2PathTreeItemMap.find(item->getAbsolutePath().toStdString());
			if (it != name2PathTreeItemMap.end()) {
				// 找到了要删除的记录
				name2PathTreeItemMap.erase(it);
				std::cout << "Record with key '" << item->getAbsolutePath().toStdString() << "' removed." << std::endl;
			}
			itemParent->removeChild(item);
			endRemoveRows();
		}
	}
	else {
		return false;
	}
	
	return true;
}

void AUTOSARPackageModel::transferPackagePath(string oldPath, string newPath,PathConfiguration* pathConfiguration)
{
	PathTreeItem *itemOld = name2PathTreeItemMap[oldPath];
	PathTreeItem *itemNew = name2PathTreeItemMap[newPath];
	itemOld->getPathConfigurationSet().erase(pathConfiguration);
	itemNew->getPathConfigurationSet().insert(pathConfiguration);

}

void AUTOSARPackageModel::update(const NotificationData & data)
{
	//setupModelData();
	
	if (data.eventEnum == EventEnum::PackagePathChangeEvent) {
		if (data.label == Label::InterfacePackagePathsLabel) {

			string oldPath = "Root/Packages" + data.oldPath;
			string newPath = "Root/Packages" + data.newPath;

			set<PathConfiguration*> pathConfigurationSet= name2PathTreeItemMap[oldPath]->getPathConfigurationSet();
			Util4ConfigXML util4ConfigXML;
			vector<string> partsSplitOld = util4ConfigXML.getSplitTokens(data.oldPath, '/');
			vector<string> partsSplitNew = util4ConfigXML.getSplitTokens(data.newPath, '/');
			/*
			while (!partsSplitOld.empty()) {
				std::string path = "/";
				for (const auto &part : partsSplitOld) {
					path += part + "/";
				}

				PathTreeItem *itemTemp;
				auto it = name2PathTreeItemMap.find("Root/Packages"+path);
				if (it != name2PathTreeItemMap.end()) {
					itemTemp = name2PathTreeItemMap["Root/Packages" + path];
					name2PathTreeItemMap.erase(it);
				}
				delete itemTemp;

				partsSplitOld.pop_back();
			}
			*/
			removePathConfigurationFromTreeItemRecursive(name2PathTreeItemMap[oldPath]);


			PathTreeItem *itemParent= name2PathTreeItemMap["Root/Packages"];
			for (auto pathConfiguration : pathConfigurationSet) {
				if (pathConfiguration->getNamePathConfiguration() != "PackagePaths") {
					pathConfiguration->updatePath(oldPath, newPath);
				}
				handleRecursivePaths(itemParent, pathConfiguration, partsSplitNew);
			}

			/*

			PathTreeItem *item = name2PathTreeItemMap[oldPath];
			//PathTreeItem *itemParent = static_cast<PathTreeItem*>(item->parentItem());

			//1. map的记录					√
			//2. 子节点和父节点之间的关系
			//3. Configuration之间的关系	√

			
			removeItemFromMapRecursive(item);



			Util4ConfigXML util4ConfigXML;
			vector<string> parts_split_new = util4ConfigXML.getSplitTokens(data.newPath, '/');
			vector<string> parts_split_old = util4ConfigXML.getSplitTokens(data.oldPath, '/');

			string newPathItem = util4ConfigXML.getSplitTokens(data.newPath, '/').front();
			while (!parts_split_new.empty() && !parts_split_new.empty() && parts_split_new.front() == parts_split_old.front()) {
				parts_split_new.erase(parts_split_new.begin());
				newPathItem = parts_split_old.front();
				parts_split_old.erase(parts_split_old.begin());
			}

			
			for (auto pathConfiguration : item->getPathConfigurationSet()) {
				if (pathConfiguration->getNamePathConfiguration() != "PackagePaths") {
					pathConfiguration->updatePath(oldPath, newPath);
				}
				handleRecursivePaths(item, pathConfiguration, parts_split_new);
			}

			
			item->setData(0, QString::fromStdString(newPathItem));

			addItem2MapRecursive(item);

		*/
		}
		else {
			string oldPath = "Root/Packages" + data.oldPath;
			string newPath = "Root/Packages" + data.newPath;
			PathConfiguration* pathConfiguration = data.pathConfiguration;
			Util4ConfigXML util4ConfigXML;
			if (name2PathTreeItemMap.count(oldPath) > 0) {
				removePathConfigurationFromTreeItemRecursive(name2PathTreeItemMap[oldPath], pathConfiguration);
			}
			
			PathTreeItem *itemParent = name2PathTreeItemMap["Root/Packages"];
			vector<string> partsSplitNew = util4ConfigXML.getSplitTokens(data.newPath, '/');
			handleRecursivePaths(itemParent, pathConfiguration,partsSplitNew);

		}

		
	}
	else if (data.eventEnum == EventEnum::VectorChangeEvent) {
		if (data.label == Label::SRInterfacesLabel) {
			Util4ConfigXML util4ConfigXML;
			for (auto srInterface : util4ConfigXML.getSRInterfaces()->getSenderReceiverInterfaces()) {
				srInterface->addObserver(this);
			}
		}
		else if (data.label == Label::SwAddrMethodsLabel) {
			Util4ConfigXML util4ConfigXML;
			for (auto swAddrMethodPrototype : util4ConfigXML.getSwAddrMethods()->getSwAddrMethodPrototypes()) {
				swAddrMethodPrototype->addObserver(this);
			}
		}
	}
	
}

void AUTOSARPackageModel::handleConfigurationPaths(PathTreeItem* treeItem, PathConfiguration* pathConfiguration)
{
	Util4ConfigXML util4ConfigXML;
	vector<string>paths= pathConfiguration->getPaths();
	for (auto path : paths) {
		vector<string> parts_split = util4ConfigXML.getSplitTokens(path,'/');
		handleRecursivePaths(treeItem, pathConfiguration, parts_split);
	}
}

void AUTOSARPackageModel::handleRecursivePaths(PathTreeItem * treeItem, PathConfiguration * pathConfiguration, vector<string> parts)
{
	if (parts.size() > 0) {
		string part = parts.front();
		string currentPath= treeItem->getAbsolutePath().toStdString()+"/"+part;
		PathTreeItem *item;
		if (name2PathTreeItemMap.count(currentPath)>0) {
			item = name2PathTreeItemMap[currentPath];
			item->addPathConfigurationElement(pathConfiguration);
		}
		else {
			item = new PathTreeItem({ QString::fromStdString(part) }, treeItem);
			item->addPathConfigurationElement(pathConfiguration);
			name2PathTreeItemMap[currentPath] = item;
			treeItem->appendChild(item);
		}

		parts.erase(parts.begin());
		handleRecursivePaths(item, pathConfiguration, parts);
	}
}


void AUTOSARPackageModel::removePathConfigurationFromTreeItemRecursive(PathTreeItem * item,PathConfiguration* pathConfiguration) {
	set<PathConfiguration*> pathConfigurationSet = item->getPathConfigurationSet();
	if (!pathConfiguration) {
		pathConfigurationSet.clear();
	}
	else {
		auto it = pathConfigurationSet.find(pathConfiguration);
		if (it != pathConfigurationSet.end()) {
			pathConfigurationSet.erase(it);
		}
	}
	
	item->setPathConfigurationSet(pathConfigurationSet);
	PathTreeItem* itemParent = item;
	for (int i = 0; i < itemParent->childCount(); i++) {
		item = static_cast<PathTreeItem*>(itemParent->child(i));
		removePathConfigurationFromTreeItemRecursive(item, pathConfiguration);
	}
}

void AUTOSARPackageModel::removeItemFromMapRecursive(PathTreeItem * item)
{

	
	
		auto it = name2PathTreeItemMap.find(item->getAbsolutePath().toStdString());
		if (it != name2PathTreeItemMap.end()) {
			name2PathTreeItemMap.erase(it);
		}
		PathTreeItem* itemParent = item;
		for (int i = 0; i < itemParent->childCount(); i++) {
			item = static_cast<PathTreeItem*>(itemParent->child(i));
			removeItemFromMapRecursive(item);
			delete item;
		}
		
}

void AUTOSARPackageModel::addItem2MapRecursive(PathTreeItem * item)
{
		name2PathTreeItemMap[item->getAbsolutePath().toStdString()] = item;
		PathTreeItem* itemParent = item;
		for (int i = 0; i < itemParent->childCount(); i++) {
			item = static_cast<PathTreeItem*>(itemParent->child(i));
			addItem2MapRecursive(item);
		}
	
}

void AUTOSARPackageModel::setIcons(const QVariant &value,TreeItem* item)
{
	if (!item) {
		item = this->rootItem;
	}
	if (item)
	{
		// 设置当前项的图标 
		item->setIcon(value);

		// 遍历子项，递归设置图标
		for (int i = 0; i < item->childCount(); ++i)
		{
			setIcons(value, item->child(i));
		}

		// 延迟一段时间后触发视图刷新
		QTimer::singleShot(0, this, [this, item]() {
			QModelIndex index = createIndex(item->row(), 0, item);
			emit dataChanged(index, index, { Qt::DecorationRole });
		});
	}
}


PathTreeItem::PathTreeItem(const QVector<QVariant>& data, PathTreeItem * parent):
TreeItem(data, parent)
{
	setIcon(":/images/images/FileFolder.png");
}

void PathTreeItem::addPathConfigurationElement(PathConfiguration * pathConfiguration)
{
	this->pathConfigurationSet.insert(pathConfiguration);
}

set<PathConfiguration*> PathTreeItem::getPathConfigurationSet()
{
	return this->pathConfigurationSet;
}

QString PathTreeItem::getAbsolutePath()
{
	QString absolutePath;
	TreeItem* item = this->parentItem();
	while (item) {
	//	qDebug() << "hello";
		absolutePath = item->data(0).toString() +"/"+ absolutePath;
		item = item->parentItem();
	}
	absolutePath = absolutePath + this->data(0).toString();
	return absolutePath;
}

