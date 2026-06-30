#include "AUTOSARMappingModel.h"
#include "MapRecordSingleton.h"

FunctionsMappingModel::FunctionsMappingModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	functions=util4ConfigXML.getFunctions();
	vector<FunctionPrototype*> functionPrototypes=functions->getFunctionPrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (functionPrototypes.size() != modelicaInfo.getRunnableEntitiesVec().size()) {
		functionPrototypes = vector<FunctionPrototype*>();
		for (auto runnableEntityModelica : modelicaInfo.getRunnableEntitiesVec()) {
			FunctionPrototype* functionPrototype = new FunctionPrototype();
			functionPrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();
			if (runnableEntityModelica.getFullName() == "DataDictionary") {
				source->setValue("DataDictionary");
			}
			else {
				source->setValue(util4ConfigXML.getRelativePath(runnableEntityModelica.getFullName(), util4ConfigXML.getModelicaName()));
			}

			functionPrototype->setSource(source);
			FunctionSwAddrMethod* functionSwAddrMethod = new FunctionSwAddrMethod();
			functionSwAddrMethod->setValue("None");
			functionPrototype->setFunctionSwAddrMethod(functionSwAddrMethod);

			FunctionInternalDataSwAddrMethod* functionInternalDataSwAddrMethod = new FunctionInternalDataSwAddrMethod();
			functionInternalDataSwAddrMethod->setValue("None");
			functionPrototype->setFunctionInternalDataSwAddrMethod(functionInternalDataSwAddrMethod);
			functionPrototypes.push_back(functionPrototype);
		}
		functions->setFunctionProtoftypes(functionPrototypes);
	}

	
}

int FunctionsMappingModel::columnCount(const QModelIndex & parent) const
{
	return 2;
}

Qt::ItemFlags FunctionsMappingModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant FunctionsMappingModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= functions->getFunctionPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		FunctionPrototype* functionPrototype = functions->getFunctionPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(functionPrototype->getSource()->getValue());
		}
		if (index.column() == 1) {
			string nameRunnable = MapRecordSingleton::getInstance().getID2NameMap()[functionPrototype->getRUNNABLE_ENTITY_REF_ID()];
		//	nameRunnable = nameRunnable.substr(0, nameRunnable.length()-9);
			return QString::fromStdString(nameRunnable);
		}
	}

	return QVariant();
}

bool FunctionsMappingModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		FunctionPrototype* functionPrototype = functions->getFunctionPrototypes().at(index.row());
		
		

		if (index.column() == 1) {

			//string oldId4RunnableEntity = functionPrototype->getRUNNABLE_ENTITY_REF_ID();
			functionPrototype->setRUNNABLE_ENTITY_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_runnable"]);
			Util4ConfigXML util4ConfigXML;
			util4ConfigXML.constructAccess();


		}

		emit dataChanged(index, index);
		return true;
	}

	return false;
}


int FunctionsMappingModel::rowCount(const QModelIndex & parent) const
{
	return functions->getFunctionPrototypes().size();
}

QVariant FunctionsMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Source";
		}
		else if (section == 1) {
			return "Runnable";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex FunctionsMappingModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex FunctionsMappingModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool FunctionsMappingModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool FunctionsMappingModel::removeRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

bool FunctionsMappingModel::insertRows(int row, int count, const QModelIndex & parent)
{
	return false;
}




InportsMappingModel::InportsMappingModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	inports = util4ConfigXML.getInports();
	vector<InportPrototype*> inportPrototypes = inports->getInportPrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (inportPrototypes.size() != modelicaInfo.getRPortVec().size()) {
		vector<InportPrototype*> inportPrototypes = vector<InportPrototype*>();
		for (auto rPort : modelicaInfo.getRPortVec()) {
			InportPrototype* inportPrototype = new InportPrototype();

			inportPrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();

			source->setValue(util4ConfigXML.getRelativePath(rPort.getFullName(), util4ConfigXML.getModelicaName()));


			inportPrototype->setSource(source);
			DataAccessMode* dataAccessMode = new DataAccessMode();
			dataAccessMode->setValue("ImplicitReceive");
			inportPrototype->setDataAccessMode(dataAccessMode);
			inportPrototypes.push_back(inportPrototype);

		}
		inports->setInportPrototypes(inportPrototypes);
	}
}


int InportsMappingModel::columnCount(const QModelIndex & parent) const
{
	return 4;
}

Qt::ItemFlags InportsMappingModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant InportsMappingModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= inports->getInportPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		InportPrototype* inportPrototype = inports->getInportPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(inportPrototype->getSource()->getValue());
		}
		else if (index.column() == 1) {
			return QString::fromStdString(inportPrototype->getDataAccessMode()->getValue());
		}
		else if (index.column() == 2) {
			string namePort = MapRecordSingleton::getInstance().getID2NameMap()[inportPrototype->getRECEIVED_PORT_REF_ID()];
			//namePort = namePort.substr(0, namePort.length() - 5);

			return QString::fromStdString(namePort);
		}
		else if (index.column() == 3) {
			//map<string, string> idPort2IdDataElementMap = MapRecordSingleton::getInstance().getIdPort2idDataElementMap();
			//string idDataElement = idPort2IdDataElementMap[inportPrototype->getRECEIVED_PORT_REF_ID()];

			//<Inport-Prototype>添加ELEMENT-REF-ID属性
			string idDataElement = inportPrototype->getELEMENT_REF_ID();

			string nameElement = MapRecordSingleton::getInstance().getID2NameMap()[idDataElement];
		//	nameElement = nameElement.substr(0, nameElement.length() - 8);
			return QString::fromStdString(nameElement);
		
		}

	}

	return QVariant();
}

bool InportsMappingModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		InportPrototype* inportPrototype = inports->getInportPrototypes().at(index.row());
		Util4ConfigXML util4ConfigXML;
		if (index.column() == 1) {
			DataAccessMode* dataAccessMode = new DataAccessMode();
			dataAccessMode->setValue(value.toString().toStdString());
			inportPrototype->setDataAccessMode(dataAccessMode);
		}

		else if (index.column() == 2) {
			inportPrototype->setRECEIVED_PORT_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_port"]);
			//Util4ConfigXML util4ConfigXML;
			//ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
			//for (auto rPort:modelicaInfo.getRPortVec()) {
			//	if (inportPrototype->getSource()->getValue() == rPort.getName()) {
			//		Period* period = new Period();
			//		period->setValue(rPort.getPeriod());
			//		vector<ReceiverPortPrototype*> receiverPortPrototypes = util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes();
			//		for (auto receiverPortPrototype : receiverPortPrototypes) {
			//			if (receiverPortPrototype->getID() == inportPrototype->getRECEIVED_PORT_REF_ID()) {
			//				receiverPortPrototype->setPeriod(period);
			//			}
			//		}
			//		


			//	}

			//}

			//
			//util4ConfigXML.constructAccess();
		}
		else if (index.column() == 3) {
			//<Inport-Prototype>添加ELEMENT-REF-ID属性
			inportPrototype->setELEMENT_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_element"]);

			
			vector<ReceiverPortPrototype*> receiverPortPrototypes=util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes();

			for (auto receiverPortPrototype : receiverPortPrototypes) {
				if (receiverPortPrototype->getID() == inportPrototype->getRECEIVED_PORT_REF_ID()) {
					//ReceiverPortSpecs* receiverPortsSpecs = receiverPortPrototype->getReceiverPortSpecs();
					vector<NonqueuedReceiverComSpec*> nonqueuedReceiverComSpecs;
					vector<InportPrototype*> inportPrototypeList = util4ConfigXML.getInports()->getInportPrototypes();
					for (auto inportPrototype : inportPrototypeList) {
						if (receiverPortPrototype->getID() == inportPrototype->getRECEIVED_PORT_REF_ID()) {

							NonqueuedReceiverComSpec* nonqueuedReceiverComSpec = new NonqueuedReceiverComSpec();
							nonqueuedReceiverComSpec->setELEMENT_REF_ID(inportPrototype->getELEMENT_REF_ID());
							AliveTimeout* aliveTimeout = new AliveTimeout();
							aliveTimeout->setValue("0");
							nonqueuedReceiverComSpec->setAliveTimeout(aliveTimeout);
							HandleNeverReceived* handleNeverReceived = new HandleNeverReceived();
							handleNeverReceived->setValue("false");
							nonqueuedReceiverComSpec->setHandleNeverReceived(handleNeverReceived);
							InitValue* initValue = new InitValue();
							//initValue->setValue("0");
							ConstantReference*	constantReference = new ConstantReference();
							constantReference->setCONSTANT_SPECIFICATION_REF_ID("");
							initValue->setConstantReference(constantReference);

							SHORTLABEL* sHORTLABEL = new SHORTLABEL();
							sHORTLABEL->setValue("DefaultInitValue_Double");
							VALUE* vALUE = new VALUE();
							vALUE->setValue("0");
							NUMERICALVALUESPECIFICATION* nUMERICALVALUESPECIFICATION = new NUMERICALVALUESPECIFICATION();
							nUMERICALVALUESPECIFICATION->setSHORTLABEL(sHORTLABEL);
							nUMERICALVALUESPECIFICATION->setVALUE(vALUE);
							initValue->setNUMERICALVALUESPECIFICATION(nUMERICALVALUESPECIFICATION);//

							nonqueuedReceiverComSpec->setInitValue(initValue);
							//receiverPortsSpecs->getNonqueuedR
							nonqueuedReceiverComSpecs.push_back(nonqueuedReceiverComSpec);
						}
					}

					receiverPortPrototype->getReceiverPortSpecs()->setNonqueuedReceiverComSpecs(nonqueuedReceiverComSpecs);
					//receiverPortPrototype->setReceiverPortSpecs(receiverPortsSpecs);
				}
			}
			//ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
			
			
		}
		util4ConfigXML.constructAccess();
		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int InportsMappingModel::rowCount(const QModelIndex & parent) const
{
	return inports->getInportPrototypes().size();
}

QVariant InportsMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Source";
		}
		else if (section == 1) {
			return "DataAccessMode";
		}
		else if (section == 2) {
			return "Port";
		}
		else if (section == 3) {
			return "Element";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex InportsMappingModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex InportsMappingModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool InportsMappingModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool InportsMappingModel::removeRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

bool InportsMappingModel::insertRows(int row, int count, const QModelIndex & parent)
{
	return false;
}


OutportsMappingModel::OutportsMappingModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	outports = util4ConfigXML.getOutports();
	vector<OutportPrototype*> outportPrototypes = outports->getOutportPrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (outportPrototypes.size() != modelicaInfo.getPPortVec().size()) {
		vector<OutportPrototype*> outportPrototypes = vector<OutportPrototype*>();
		for (auto pPort : modelicaInfo.getPPortVec()) {
			OutportPrototype* outportPrototype = new OutportPrototype();

			outportPrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();

			source->setValue(util4ConfigXML.getRelativePath(pPort.getFullName(), util4ConfigXML.getModelicaName()));


			outportPrototype->setSource(source);
			DataAccessMode* dataAccessMode = new DataAccessMode();
			dataAccessMode->setValue("ImplicitSend");
			outportPrototype->setDataAccessMode(dataAccessMode);
			outportPrototypes.push_back(outportPrototype);

		}
		outports->setOutportPrototypes(outportPrototypes);
	}
}

int OutportsMappingModel::columnCount(const QModelIndex & parent) const
{
	return 4;
}

Qt::ItemFlags OutportsMappingModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant OutportsMappingModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= outports->getOutportPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		OutportPrototype* outportPrototype = outports->getOutportPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(outportPrototype->getSource()->getValue());
		}
		else if (index.column() == 1) {
			return QString::fromStdString(outportPrototype->getDataAccessMode()->getValue());
		}
		else if (index.column() == 2) {
			string namePort = MapRecordSingleton::getInstance().getID2NameMap()[outportPrototype->getSENDER_PORT_REF_ID()];
		//	namePort = namePort.substr(0, namePort.length() - 5);
			return QString::fromStdString(namePort);
		}
		else if (index.column() == 3) {
			//map<string, string> idPort2IdDataElementMap = MapRecordSingleton::getInstance().getIdPort2idDataElementMap();
			string idDataElement = outportPrototype->getELEMENT_REF_ID();

			string nameElement = MapRecordSingleton::getInstance().getID2NameMap()[idDataElement];
		//	nameElement = nameElement.substr(0, nameElement.length() - 8);

			return QString::fromStdString(nameElement);

		}

	}

	return QVariant();
}

bool OutportsMappingModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		Util4ConfigXML util4ConfigXML;
		OutportPrototype* outportPrototype = outports->getOutportPrototypes().at(index.row());

		if (index.column() == 1) {
			DataAccessMode* dataAccessMode = new DataAccessMode();
			dataAccessMode->setValue(value.toString().toStdString());
			outportPrototype->setDataAccessMode(dataAccessMode);
		}

		else if (index.column() == 2) {
			outportPrototype->setSENDER_PORT_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_port"]);
			Util4ConfigXML util4ConfigXML;
			util4ConfigXML.constructAccess();
		}
		else if (index.column() == 3) {
			outportPrototype->setELEMENT_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString()+"_element"]);
			
			vector<SenderPortPrototype*> senderPortPrototypes = util4ConfigXML.getSenderPorts()->getSenderPortPrototypes();

			for (auto senderPortPrototype : senderPortPrototypes) {
				if (senderPortPrototype->getID() == outportPrototype->getSENDER_PORT_REF_ID()) {
					//SenderPortSpecs* senderPortsSpecs = new SenderPortSpecs();
					vector<NonqueuedSenderComSpec*> nonqueuedSenderComSpecs;
					vector<OutportPrototype*> outportPrototypeList = util4ConfigXML.getOutports()->getOutportPrototypes();
					for (auto outportPrototype : outportPrototypeList) {
						if (senderPortPrototype->getID() == outportPrototype->getSENDER_PORT_REF_ID()) {
							NonqueuedSenderComSpec* nonqueuedSenderComSpec = new NonqueuedSenderComSpec();
							nonqueuedSenderComSpec->setELEMENT_REF_ID(outportPrototype->getELEMENT_REF_ID());

							InitValue* initValue = new InitValue();
							//initValue->setValue("0");
							VALUE* vALUE = new VALUE();
							vALUE->setValue("0");
							SHORTLABEL* sHORTLABEL = new SHORTLABEL();
							sHORTLABEL->setValue("DefaultInitValue_Double");
							NUMERICALVALUESPECIFICATION* nUMERICALVALUESPECIFICATION = new NUMERICALVALUESPECIFICATION();
							nUMERICALVALUESPECIFICATION->setVALUE(vALUE);
							nUMERICALVALUESPECIFICATION->setSHORTLABEL(sHORTLABEL);
							initValue->setNUMERICALVALUESPECIFICATION(nUMERICALVALUESPECIFICATION);//

							nonqueuedSenderComSpec->setInitValue(initValue);
							nonqueuedSenderComSpecs.push_back(nonqueuedSenderComSpec);
						}

					}
					senderPortPrototype->getSenderPortSpecs()->setNonqueuedSenderComSpecs(nonqueuedSenderComSpecs);
					//senderPortsSpecs->setNonqueuedSenderComSpecs(nonqueuedSenderComSpecs);
					//senderPortPrototype->setSenderPortSpecs(senderPortsSpecs);
				}
			}

		}
		util4ConfigXML.constructAccess();

		emit dataChanged(index, index);
		return true;
	}

	return false;
}

int OutportsMappingModel::rowCount(const QModelIndex & parent) const
{
	return outports->getOutportPrototypes().size();
}

QVariant OutportsMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Source";
		}
		else if (section == 1) {
			return "DataAccessMode";
		}
		else if (section == 2) {
			return "Port";
		}
		else if (section == 3) {
			return "Element";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex OutportsMappingModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex OutportsMappingModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool OutportsMappingModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool OutportsMappingModel::removeRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

bool OutportsMappingModel::insertRows(int row, int count, const QModelIndex & parent)
{
	return false;
}



/*
SignalsStatesMappingModel::SignalsStatesMappingModel(QObject *parent) 
	: QStandardItemModel(parent) {

	Util4ConfigXML util4ConfigXML;
	signalsMapping = util4ConfigXML.getSignalsStates()->getSignals();
	states = util4ConfigXML.getSignalsStates()->getStates();

	//TODO这里只写了state，后续可以写signals的
	vector<StatePrototype*> statePrototypes = states->getStatePrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (statePrototypes.size() != modelicaInfo.getPidsVec().size()) {
		vector<StatePrototype*> statePrototypes = vector<StatePrototype*>();
		for (auto pid : modelicaInfo.getPidsVec()) {
			StatePrototype* statePrototype = new StatePrototype();
			statePrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();
			source->setValue(util4ConfigXML.getRelativePath(pid.getFullName(), util4ConfigXML.getModelicaName()));
			statePrototype->setSource(source);
			MappedTo* mappedto = new MappedTo();
			mappedto->setValue("Auto");
			statePrototype->setMappedTo(mappedto);
			Path* path = new Path();
			path->setValue(util4ConfigXML.getAUTOSARInstance().getAUTOSARDictionary()->getAtomicComponents()->getSwcComponent()->getNAME());
			statePrototype->setPath(path);
			statePrototypes.push_back(statePrototype);

		}
		states->setStatePrototypes(statePrototypes);
	}



	
	// 添加子项 "Signals"
	//string strSignals = "Signals(" + signalsMapping->get ")";
	QStandardItem *signalsItem = new QStandardItem("Signals(0)");
	signalsItem->setEditable(false);
	this->appendRow(signalsItem);

	string strStates = "States(" + std::to_string(states->getStatePrototypes().size()) + ")";
	// 添加子项 "States"
	QStandardItem *statesItem = new QStandardItem(QString::fromStdString(strStates));
	statesItem->setEditable(false);
	this->appendRow(statesItem);

	// 在 "Signals" 节点下添加表格
	QStandardItem *signalTableItem = new QStandardItem("SignalTable");
	signalsItem->appendRow(signalTableItem);
	setupTable(signalTableItem);

	// 在 "States" 节点下添加表格
	QStandardItem *statesTableItem = new QStandardItem("StatesTable");
	statesItem->appendRow(statesTableItem);
	setupTable(statesTableItem);
	// 设置 "States" 表格的列数为3
	statesTableItem->setColumnCount(3);



}

int SignalsStatesMappingModel::columnCount(const QModelIndex & parent) const
{
	if (!parent.isValid()) {
		// 根项下的列数，即 "Signals" 和 "States" 两个子项
		return 3;
	}
	else {
		// 子项下的列数，根据具体情况返回
		QStandardItem *parentItem = itemFromIndex(parent);
		QString strStates = QString::fromStdString("States(" + std::to_string(states->getStatePrototypes().size()) + ")");

		if (parentItem && (parentItem->text() == "Signals(0)" || parentItem->text() == strStates)) {
			// 在 "Signals" 或 "States" 节点下的表格，列数为3
			return 3;
		}
		else {
			// 其他情况下，列数为1
			return 1;
		}
	}
}

Qt::ItemFlags SignalsStatesMappingModel::flags(const QModelIndex & index) const
{
	return Qt::ItemFlags();
}

QVariant SignalsStatesMappingModel::data(const QModelIndex & index, int role) const
{
	if (role == Qt::DisplayRole) {
		// 获取数据的逻辑
		if (isSignalTable(index)) {
			// 这是 Signals 子项下的表格
			return "signalItem";
		}
		else if (isStateTable(index)) {
			// 这是 States 子项下的表格
			return "stateItem";
		}
		return QStandardItemModel::data(index, role);
	}
	return QVariant();
}

bool SignalsStatesMappingModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (role == Qt::EditRole) {
		// 设置数据的逻辑
		if (isSignalTable(index)) {
			// 这是 Signals 子项下的表格
		}
		else if (isStateTable(index)) {
			// 这是 States 子项下的表格
		}
		return QStandardItemModel::setData(index, value, role);
	}
	return false;
}

int SignalsStatesMappingModel::rowCount(const QModelIndex & parent) const
{
	return 5;

}

QVariant SignalsStatesMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Source";
		}
		else if (section == 1) {
			return "Mapped To";
		}
		else if (section == 2) {
			return "Path";
		}

	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex SignalsStatesMappingModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex SignalsStatesMappingModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool SignalsStatesMappingModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool SignalsStatesMappingModel::removeRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

bool SignalsStatesMappingModel::insertRows(int row, int count, const QModelIndex & parent)
{
	return false;
}


void SignalsStatesMappingModel::setupTable(QStandardItem *parentItem) {

}
bool SignalsStatesMappingModel::isSignalTable(const QModelIndex & index) const
{
	return index.parent().isValid() && index.parent().data().toString() == "Signals";
}

bool SignalsStatesMappingModel::isStateTable(const QModelIndex & index) const
{
	return index.parent().isValid() && index.parent().data().toString() == "States";
}

*/

TreeItem::TreeItem(const QVector<QVariant> &data, TreeItem *parentItem)
	: itemData(data), parent(parentItem) {
}

SignalsStatesTreeModel::SignalsStatesTreeModel(const QVector<QString> &headers, QObject *parent)
	: QAbstractItemModel(parent), headers(headers) {
	QVector<QVariant> rootData;
	for (const QString &header : headers) {
		rootData << QVariant(header);
	}

	rootItem = new TreeItem(rootData);
	rootItem->setItemType(ItemType::RootType);
	setupModelData();

}

SignalsStatesTreeModel::~SignalsStatesTreeModel() {
	delete rootItem;
}

int SignalsStatesTreeModel::rowCount(const QModelIndex &parent) const {
	TreeItem *parentItem = getItem(parent);
	return parentItem ? parentItem->childCount() : 0;
}

int SignalsStatesTreeModel::columnCount(const QModelIndex &parent) const {
	Q_UNUSED(parent);
	return headers.count();
}




QVariant SignalsStatesTreeModel::data(const QModelIndex &index, int role) const {
	if (!index.isValid())
		return QVariant();

	TreeItem *item = getItem(index);
	if (!item)
		return QVariant();

	if (role == Qt::DisplayRole || role == Qt::EditRole)
		return item->data(index.column());

	return QVariant();
}

QVariant SignalsStatesTreeModel::headerData(int section, Qt::Orientation orientation, int role) const {
	if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
		return headers.at(section);

	return QVariant();
}


Qt::ItemFlags SignalsStatesTreeModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0|| index.column() == 2) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QModelIndex SignalsStatesTreeModel::index(int row, int column, const QModelIndex &parent) const {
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

QModelIndex SignalsStatesTreeModel::parent(const QModelIndex &index) const {
	if (!index.isValid())
		return QModelIndex();

	TreeItem *childItem = getItem(index);
	TreeItem *parentItem = childItem->parentItem();

	if (parentItem == rootItem || !parentItem)
		return QModelIndex();

	return createIndex(parentItem->row(), 0, parentItem);
}

bool SignalsStatesTreeModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (!index.isValid() || role != Qt::EditRole)
		return false;

	TreeItem *item = getItem(index);
	if (!item)
		return false;

	// 区分 TreeItem 的类型
	if (item->getItemType() == ItemType::SignalPrototypeType) {
		// 处理 signalsItem 下的数据修改
		if (index.column() == 1) {
			// 在这里执行 signalsItem 下第二列数据的修改操作
			// 例如，你可以根据 value 的值来决定如何修改数据
			if (signalsStates->getSignals() && signalsStates->getSignals()->getSignalPrototypes().size() > 0) {
				vector<SignalPrototype*> signalPrototypes = signalsStates->getSignals()->getSignalPrototypes();
				SignalPrototype* signalPrototype = signalPrototypes.at(index.row());
				MappedTo* mappedTo = new MappedTo();
				mappedTo->setValue(value.toString().toStdString());
				signalPrototype->setMappedTo(mappedTo);
				SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
				swCalibrationAccess->setValue("ReadWrite");
				signalPrototype->setSwCalibrationAccess(swCalibrationAccess);
				item->setData(index.column(), QVariant(QString::fromStdString(mappedTo->getValue())));
			}
			
		}
	}
	else if (item->getItemType() == ItemType::StatePrototypeType) {
		// 处理 statesItem 下的数据修改
		if (index.column() == 1) {
			// 在这里执行 statesItem 下第二列数据的修改操作
			// 例如，你可以根据 value 的值来决定如何修改数据
			if (signalsStates->getStates() && signalsStates->getStates()->getStatePrototypes().size() > 0) {
				vector<StatePrototype*> statePrototypes = signalsStates->getStates()->getStatePrototypes();
				StatePrototype* statePrototype = statePrototypes.at(index.row());
				MappedTo* mappedTo = new MappedTo();
				mappedTo->setValue(value.toString().toStdString());
				statePrototype->setMappedTo(mappedTo);
				item->setData(index.column(), QVariant(QString::fromStdString(mappedTo->getValue())));
			}
		}
		
	}
	// 发送数据变更信号
	emit dataChanged(index, index, { Qt::DisplayRole, Qt::EditRole });
	return true;
}

void SignalsStatesTreeModel::setupModelData() {
	qDebug() << "Setting up model data";
	Util4ConfigXML util4ConfigXML;
	signalsStates = util4ConfigXML.getSignalsStates();
	vector<SignalPrototype*> signalPrototypes = signalsStates->getSignals()->getSignalPrototypes();
	Util4SignalsXML* util4SignalsXML;
	vector<ConnectionPrototype*> connectionSignalPrototypes = util4SignalsXML->getSignalConnections();
	SignalBean& signalBean = SignalBean::getInstance();
	if (signalBean.getHasModefied() == true) {
		vector<SignalPrototype*> signalPrototypes_new = vector<SignalPrototype*>();
		for (auto signalConnect : connectionSignalPrototypes) {
			bool flag = false;
			for (auto signalPrototypeOld : signalPrototypes) {
				if (signalPrototypeOld->getSource()->getValue() == signalConnect->getLName()) {
					signalPrototypes_new.push_back(signalPrototypeOld);
					flag = true;
				}
			}
			if (!flag) {
				SignalPrototype* signalPrototype = new SignalPrototype();
				signalPrototype->setID(util4ConfigXML.getUUID4());
				Source* source = new Source();
				source->setValue(signalConnect->getLName());
				signalPrototype->setSource(source);
				MappedTo* mappedTo = new MappedTo();
				signalPrototype->setMappedTo(mappedTo);
				Path* path = new Path();
				path->setValue(signalConnect->getPath()->getValue());
				signalPrototype->setPath(path);
				SwCalibrationAccess* swCalibrationAccess = new SwCalibrationAccess();
				swCalibrationAccess->setValue("ReadWrite");
				signalPrototype->setSwCalibrationAccess(swCalibrationAccess);
				signalPrototypes_new.push_back(signalPrototype);
			}
		}
		signalsStates->getSignals()->setSignalPrototypes(signalPrototypes_new);
		signalBean.setHasModefied(false);
	}



	
	//TODO这里只写了state，后续可以写signals的
	vector<StatePrototype*> statePrototypes = signalsStates->getStates()->getStatePrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (statePrototypes.size() != modelicaInfo.getPidsVec().size()) {
		vector<StatePrototype*> statePrototypes = vector<StatePrototype*>();
		for (auto pid : modelicaInfo.getPidsVec()) {
			StatePrototype* statePrototype = new StatePrototype();
			statePrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();
			source->setValue(pid.getName());
			statePrototype->setSource(source);
			MappedTo* mappedto = new MappedTo();
			mappedto->setValue("Auto");
			statePrototype->setMappedTo(mappedto);
			Path* path = new Path();
			path->setValue(pid.getParentName());
			statePrototype->setPath(path);
			statePrototypes.push_back(statePrototype);

		}
		signalsStates->getStates()->setStatePrototypes(statePrototypes);
	}

	string strStates = "States(" + std::to_string(signalsStates->getStates()->getStatePrototypes().size()) + ")";

	string strSignals= "Signals(" + std::to_string(signalsStates->getSignals()->getSignalPrototypes().size()) + ")";



	TreeItem *signalsItem = new TreeItem({ QString::fromStdString(strSignals) }, rootItem);
	TreeItem *statesItem = new TreeItem({ QString::fromStdString(strStates) }, rootItem);
	signalsItem->setItemType(ItemType::SignalsType);
	statesItem->setItemType(ItemType::StatesType);
	rootItem->appendChild(signalsItem);
	rootItem->appendChild(statesItem);


	//signalsItem->appendChild(new TreeItem({ "Signal1", "Value1", "Description1" }, signalsItem));
	//signalsItem->appendChild(new TreeItem({ "Signal2", "Value2", "Description2" }, signalsItem));
	for (auto signalPrototype : signalsStates->getSignals()->getSignalPrototypes()) {
		QVector<QVariant> data;
		data << QVariant(QString::fromStdString(signalPrototype->getSource()->getValue()));
		data << QVariant(QString::fromStdString(signalPrototype->getMappedTo()->getValue()));
		data << QVariant(QString::fromStdString(signalPrototype->getPath()->getValue()));
		TreeItem *signalPrototypeItem = new TreeItem(data, signalsItem);
		signalPrototypeItem->setItemType(ItemType::SignalPrototypeType);
		signalsItem->appendChild(signalPrototypeItem);
	}

	for (auto statePrototype : signalsStates->getStates()->getStatePrototypes()) {
		QVector<QVariant> data;
		data << QVariant(QString::fromStdString(statePrototype->getSource()->getValue()));
		data << QVariant(QString::fromStdString(statePrototype->getMappedTo()->getValue()));
		data << QVariant(QString::fromStdString(statePrototype->getPath()->getValue()));
		TreeItem *statePrototypeItem = new TreeItem(data, statesItem);
		statePrototypeItem->setItemType(ItemType::StatePrototypeType);
		statesItem->appendChild(statePrototypeItem);
	}


}

TreeItem *SignalsStatesTreeModel::getItem(const QModelIndex &index) const {
	if (index.isValid()) {
		TreeItem *item = static_cast<TreeItem*>(index.internalPointer());
		if (item)
			return item;
	}
	return rootItem;
}




DataTransfersMappingModel::DataTransfersMappingModel(QObject* parent) :
	QAbstractTableModel(parent) {
	Util4ConfigXML util4ConfigXML;
	dataTransfers = util4ConfigXML.getDataTransfers();
	vector<DataTransferPrototype*> dataTransferPrototypes = dataTransfers->getDataTransferPrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (dataTransferPrototypes.size() != modelicaInfo.getIrvsVec().size()) {
		vector<DataTransferPrototype*> dataTransferPrototypes = vector<DataTransferPrototype*>();
		for (auto irv : modelicaInfo.getIrvsVec()) {
			DataTransferPrototype* dataTransferPrototype = new DataTransferPrototype();

			dataTransferPrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();

			source->setValue(util4ConfigXML.getRelativePath(irv.getFullName(), util4ConfigXML.getModelicaName()));


			dataTransferPrototype->setSource(source);
			IrvAccessMode* irvAccessMode = new IrvAccessMode();
			irvAccessMode->setValue("Implicit");
			dataTransferPrototype->setIrvAccessMode(irvAccessMode);
			dataTransferPrototypes.push_back(dataTransferPrototype);

		}
		dataTransfers->setDataTransferPrototypes(dataTransferPrototypes);
	}
}


int DataTransfersMappingModel::columnCount(const QModelIndex & parent) const
{
	return 3;
}

Qt::ItemFlags DataTransfersMappingModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant DataTransfersMappingModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= dataTransfers->getDataTransferPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		DataTransferPrototype* dataTransferPrototype = dataTransfers->getDataTransferPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(dataTransferPrototype->getSource()->getValue());
		}
		else if (index.column() == 1) {
			return QString::fromStdString(dataTransferPrototype->getIrvAccessMode()->getValue());
		}
		else if (index.column() == 2) {
			string nameElement = MapRecordSingleton::getInstance().getID2NameMap()[dataTransferPrototype->getIRV_REF_ID()];
		//	nameElement = nameElement.substr(0, nameElement.length() - 8);
			return QString::fromStdString(nameElement);
		}

	}

	return QVariant();
}

bool DataTransfersMappingModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		DataTransferPrototype* dataTransferPrototype = dataTransfers->getDataTransferPrototypes().at(index.row());

		if (index.column() == 1) {
			IrvAccessMode* irvAccessMode = new IrvAccessMode();
			irvAccessMode->setValue(value.toString().toStdString());
			dataTransferPrototype->setIrvAccessMode(irvAccessMode);
		}

		else if (index.column() == 2) {
			dataTransferPrototype->setIRV_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_element"]);
			Util4ConfigXML util4ConfigXML;
			util4ConfigXML.constructAccess();
		}
		emit dataChanged(index, index);
		return true;
	}
	return false;
}

int DataTransfersMappingModel::rowCount(const QModelIndex & parent) const
{
	return dataTransfers->getDataTransferPrototypes().size();
}

QVariant DataTransfersMappingModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Source";
		}
		else if (section == 1) {
			return "IrvAccessMode";
		}
		else if (section == 2) {
			return "IrvName";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex DataTransfersMappingModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex DataTransfersMappingModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool DataTransfersMappingModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool DataTransfersMappingModel::removeRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

bool DataTransfersMappingModel::insertRows(int row, int count, const QModelIndex & parent)
{
	return false;
}


ParametersTreeModel::ParametersTreeModel(const QVector<QString> &headers, QObject *parent)
	: QAbstractItemModel(parent), headers(headers) {
	QVector<QVariant> rootData;
	for (const QString &header : headers) {
		rootData << QVariant(header);
	}

	rootItem = new TreeItem(rootData);
	rootItem->setItemType(ItemType::RootType);
	setupModelData();

}

ParametersTreeModel::~ParametersTreeModel()
{
	delete rootItem;
}


QVariant ParametersTreeModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid())
		return QVariant();

	TreeItem *item = getItem(index);
	if (!item)
		return QVariant();

	if (role == Qt::DisplayRole || role == Qt::EditRole)
		return item->data(index.column());

	return QVariant();
}

QVariant ParametersTreeModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
		return headers.at(section);

	return QVariant();
}

Qt::ItemFlags ParametersTreeModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}


QModelIndex ParametersTreeModel::index(int row, int column, const QModelIndex & parent) const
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

QModelIndex ParametersTreeModel::parent(const QModelIndex & index) const
{
	if (!index.isValid())
		return QModelIndex();

	TreeItem *childItem = getItem(index);
	TreeItem *parentItem = childItem->parentItem();

	if (parentItem == rootItem || !parentItem)
		return QModelIndex();

	return createIndex(parentItem->row(), 0, parentItem);
}

bool ParametersTreeModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (!index.isValid() || role != Qt::EditRole) return false;
	TreeItem *item = getItem(index);
	if (!item) return false;
	if (item->getItemType() == ItemType::ModelParameterArgumentPrototpeType) {
		//处理ModelParameterArguments部分

	}
	else if (item->getItemType() == ItemType::ModelParameterPrototypeType) {
		//处理ModelParameters部分
		if (index.column() == 1) {
			//这里执行第二列数据
			if (parametersMappings->getModelParameters() && parametersMappings->getModelParameters()->getModelParameterPrototypes().size() > 0) {
				vector<ModelParameterPrototype*> modelParameterPrototypes = parametersMappings->getModelParameters()->getModelParameterPrototypes();
				ModelParameterPrototype* modelParameterPrototype = modelParameterPrototypes.at(index.row());
				MappedTo* mappedTo = new MappedTo();
				mappedTo->setValue(value.toString().toStdString());
				modelParameterPrototype->setMappedTo(mappedTo);
				item->setData(index.column(), QVariant(QString::fromStdString(mappedTo->getValue())));
			}
		}
	}
	emit dataChanged(index, index, { Qt::DisplayRole,Qt::EditRole });
	return true;
}

int ParametersTreeModel::rowCount(const QModelIndex & parent) const
{
	TreeItem *parentItem = getItem(parent);
	return parentItem ? parentItem->childCount() : 0;
}

int ParametersTreeModel::columnCount(const QModelIndex & parent) const
{
	Q_UNUSED(parent);
	return headers.count();
}

void ParametersTreeModel::setupModelData()
{
	qDebug() << "Setting up model data";
	Util4ConfigXML util4ConfigXML;
	parametersMappings = util4ConfigXML.getParametersMappings();
	//TODO这里只写ModelParameters，后续再写ModelParameter Arguments
	if (parametersMappings->getModelParameters() == nullptr) {
		parametersMappings->setModelParameters(new ModelParameters());
	}
	vector<ModelParameterPrototype*> modelParameterPrototypes = parametersMappings->getModelParameters()->getModelParameterPrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (modelParameterPrototypes.size() != modelicaInfo.getParametersVec().size()) {
		vector<ModelParameterPrototype*> modelParameterPrototypes = vector<ModelParameterPrototype*>();
		for (auto modelParameterPrototype:modelicaInfo.getParametersVec()) {
			if (modelParameterPrototype.getParameterType() != ParameterType::EnumModelParameters) continue;
			ModelParameterPrototype* modelParameterPrototpe = new ModelParameterPrototype();
			modelParameterPrototpe->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();
			source->setValue(modelParameterPrototype.getName());
			modelParameterPrototpe->setSource(source);
			MappedTo* mappedTo = new MappedTo();
			mappedTo->setValue("Auto");
			modelParameterPrototpe->setMappedTo(mappedTo);
			SwCalibrationAccess* swCabiAccess = new SwCalibrationAccess();
			swCabiAccess->setValue("ReadWrite");
			modelParameterPrototpe->setSwCalibrationAccess(swCabiAccess);
			modelParameterPrototypes.push_back(modelParameterPrototpe);	
		}
		parametersMappings->getModelParameters()->setModelParameterPrototypes(modelParameterPrototypes);
	}
	

	/*
	//TODO这里只写了state，后续可以写signals的
	vector<StatePrototype*> statePrototypes = signalsStates->getStates()->getStatePrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (statePrototypes.size() != modelicaInfo.getPidsVec().size()) {
		vector<StatePrototype*> statePrototypes = vector<StatePrototype*>();
		for (auto pid : modelicaInfo.getPidsVec()) {
			StatePrototype* statePrototype = new StatePrototype();
			statePrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();
			source->setValue(util4ConfigXML.getRelativePath(pid.getFullName(), util4ConfigXML.getModelicaName()));
			statePrototype->setSource(source);
			MappedTo* mappedto = new MappedTo();
			mappedto->setValue("Auto");
			statePrototype->setMappedTo(mappedto);
			Path* path = new Path();
			path->setValue(util4ConfigXML.getAUTOSARInstance().getAUTOSARDictionary()->getAtomicComponents()->getSwcComponent()->getNAME());
			statePrototype->setPath(path);
			statePrototypes.push_back(statePrototype);

		}
		signalsStates->getStates()->setStatePrototypes(statePrototypes);
	}

	string strStates = "States(" + std::to_string(signalsStates->getStates()->getStatePrototypes().size()) + ")";
	*/



	string strModelParameters = "Model(" + std::to_string(parametersMappings->getModelParameters()->getModelParameterPrototypes().size()) + ")";
	TreeItem *modelParameterArgumentsItem = new TreeItem({ "Model Parameter Arguments(0)" }, rootItem);
	TreeItem *modelParameters = new TreeItem({QString::fromStdString(strModelParameters)}, rootItem);
	modelParameterArgumentsItem->setItemType(ItemType::ModelParameterArgumentsType);
	modelParameters->setItemType(ItemType::ModelParametersType);
	rootItem->appendChild(modelParameterArgumentsItem);
	rootItem->appendChild(modelParameters);
	
	for (auto modelParameter : parametersMappings->getModelParameters()->getModelParameterPrototypes()) {
		QVector<QVariant> data;
		data << QVariant(QString::fromStdString(modelParameter->getSource()->getValue()));
		data << QVariant(QString::fromStdString(modelParameter->getMappedTo()->getValue()));
		TreeItem* modelParameterPorototypeItem = new TreeItem(data, modelParameters);
		modelParameterPorototypeItem->setItemType(ItemType::ModelParameterPrototypeType);
		modelParameters->appendChild(modelParameterPorototypeItem);
	}

	//signalsItem->appendChild(new TreeItem({ "Signal1", "Value1", "Description1" }, signalsItem));
	//signalsItem->appendChild(new TreeItem({ "Signal2", "Value2", "Description2" }, signalsItem));
	/*
	for (auto statePrototype : signalsStates->getStates()->getStatePrototypes()) {
		QVector<QVariant> data;
		data << QVariant(QString::fromStdString(statePrototype->getSource()->getValue()));
		data << QVariant(QString::fromStdString(statePrototype->getMappedTo()->getValue()));
		data << QVariant(QString::fromStdString(statePrototype->getPath()->getValue()));
		TreeItem *statePrototypeItem = new TreeItem(data, statesItem);
		statePrototypeItem->setItemType(ItemType::StatePrototypeType);
		statesItem->appendChild(statePrototypeItem);
	}
	*/
}

TreeItem * ParametersTreeModel::getItem(const QModelIndex & index) const
{
	if (index.isValid()) {
		TreeItem *item = static_cast<TreeItem*>(index.internalPointer());
		if (item)
			return item;
	}
	return rootItem;
}


DataStoresTreeModel::DataStoresTreeModel(const QVector<QString> &headers, QObject *parent)
	: QAbstractItemModel(parent), headers(headers) {
	QVector<QVariant> rootData;
	for (const QString &header : headers) {
		rootData << QVariant(header);
	}

	rootItem = new TreeItem(rootData);
	rootItem->setItemType(ItemType::RootType);
	setupModelData();

}

DataStoresTreeModel::~DataStoresTreeModel()
{
	delete rootItem;
}

QVariant DataStoresTreeModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid())
		return QVariant();

	TreeItem *item = getItem(index);
	if (!item)
		return QVariant();

	if (role == Qt::DisplayRole || role == Qt::EditRole)
		return item->data(index.column());

	return QVariant();
}

QVariant DataStoresTreeModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (orientation == Qt::Horizontal && role == Qt::DisplayRole)
		return headers.at(section);

	return QVariant();
}

Qt::ItemFlags DataStoresTreeModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0||index.column()==2) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QModelIndex DataStoresTreeModel::index(int row, int column, const QModelIndex & parent) const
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

QModelIndex DataStoresTreeModel::parent(const QModelIndex & index) const
{
	if (!index.isValid())
		return QModelIndex();

	TreeItem *childItem = getItem(index);
	TreeItem *parentItem = childItem->parentItem();

	if (parentItem == rootItem || !parentItem)
		return QModelIndex();

	return createIndex(parentItem->row(), 0, parentItem);
}

bool DataStoresTreeModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (!index.isValid() || role != Qt::EditRole) return false;
	TreeItem *item = getItem(index);
	if (!item) return false;
	if (item->getItemType() == ItemType::DataStorePrototypeItem) {
		if (index.column() == 1) {
			if (dataStores->getDataStorePrototypes().size() > 0) {
				vector<DataStorePrototype*> dataStorePrototypes = dataStores->getDataStorePrototypes();
				DataStorePrototype* dataStorePrototype = dataStorePrototypes.at(index.row());
				MappedTo* mappedTo = new MappedTo();
				mappedTo->setValue(value.toString().toStdString());
				dataStorePrototype->setMappedTo(mappedTo);
				item->setData(index.column(), QVariant(QString::fromStdString(mappedTo->getValue())));
			}
		}
	}

	emit dataChanged(index, index, {Qt::DisplayRole,Qt::EditRole});
	return true;
}

int DataStoresTreeModel::rowCount(const QModelIndex & parent) const
{
	TreeItem *parentItem = getItem(parent);
	return parentItem ? parentItem->childCount() : 0;
}

int DataStoresTreeModel::columnCount(const QModelIndex & parent) const
{
	Q_UNUSED(parent);
	return headers.count();
}

void DataStoresTreeModel::setupModelData()
{
	qDebug() << "Setting up model data";
	Util4ConfigXML util4ConfigXML;
	dataStores = util4ConfigXML.getDataStores();
	vector<DataStorePrototype*> dataStorePrototypes = dataStores->getDataStorePrototypes();
	ModelicaInfo& modelicaInfo= ModelicaInfo::getInstance();
	if (dataStorePrototypes.size() != modelicaInfo.getDataStoreMemoryVec().size()) {
		vector<DataStorePrototype*> dataStorePrototypesVec = vector<DataStorePrototype*>();
		for (auto dataStoreMemory : modelicaInfo.getDataStoreMemoryVec()) {
			DataStorePrototype* dataStorePrototype = new DataStorePrototype();
			dataStorePrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();
			source->setValue(dataStoreMemory.getName());
			dataStorePrototype->setSource(source);
			MappedTo* mappedTo = new MappedTo();
			mappedTo->setValue("Auto");
			dataStorePrototype->setMappedTo(mappedTo);
			Path* path = new Path();
			path->setValue(dataStoreMemory.getParentName());
			dataStorePrototype->setPath(path);
			NeedsNVRAMAccess* needsNVRAMAccess=new NeedsNVRAMAccess();
			needsNVRAMAccess->setValue("true");
			dataStorePrototype->setNeedsNVRAMAccess(needsNVRAMAccess);
			dataStorePrototypesVec.push_back(dataStorePrototype);
		}
		dataStores->setDataStorePrototypes(dataStorePrototypesVec);
	}

	/*
	//TODO这里只写了state，后续可以写signals的
	vector<StatePrototype*> statePrototypes = signalsStates->getStates()->getStatePrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (statePrototypes.size() != modelicaInfo.getPidsVec().size()) {
		vector<StatePrototype*> statePrototypes = vector<StatePrototype*>();
		for (auto pid : modelicaInfo.getPidsVec()) {
			StatePrototype* statePrototype = new StatePrototype();
			statePrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();
			source->setValue(util4ConfigXML.getRelativePath(pid.getFullName(), util4ConfigXML.getModelicaName()));
			statePrototype->setSource(source);
			MappedTo* mappedto = new MappedTo();
			mappedto->setValue("Auto");
			statePrototype->setMappedTo(mappedto);
			Path* path = new Path();
			path->setValue(util4ConfigXML.getAUTOSARInstance().getAUTOSARDictionary()->getAtomicComponents()->getSwcComponent()->getNAME());
			statePrototype->setPath(path);
			statePrototypes.push_back(statePrototype);

		}
		signalsStates->getStates()->setStatePrototypes(statePrototypes);
	}

	string strStates = "States(" + std::to_string(signalsStates->getStates()->getStatePrototypes().size()) + ")";
	*/


	string strDataStores = "Local Data Stores(" + std::to_string(dataStores->getDataStorePrototypes().size()) + ")";

	TreeItem *localDataStoresItem = new TreeItem({QString::fromStdString(strDataStores) }, rootItem);

	localDataStoresItem->setItemType(ItemType::DataStoresType);

	rootItem->appendChild(localDataStoresItem);
	for (auto dataStorePrototype : dataStores->getDataStorePrototypes()) {
		QVector<QVariant> data;
		data << QVariant(QString::fromStdString(dataStorePrototype->getSource()->getValue()));
		data << QVariant(QString::fromStdString(dataStorePrototype->getMappedTo()->getValue()));
		data << QVariant(QString::fromStdString(dataStorePrototype->getPath()->getValue()));
		TreeItem *dataStorePrototypeItem = new TreeItem(data, localDataStoresItem);
		dataStorePrototypeItem->setItemType(ItemType::DataStorePrototypeItem);
		localDataStoresItem->appendChild(dataStorePrototypeItem);
	}


	//signalsItem->appendChild(new TreeItem({ "Signal1", "Value1", "Description1" }, signalsItem));
	//signalsItem->appendChild(new TreeItem({ "Signal2", "Value2", "Description2" }, signalsItem));
	/*
	for (auto statePrototype : signalsStates->getStates()->getStatePrototypes()) {
		QVector<QVariant> data;
		data << QVariant(QString::fromStdString(statePrototype->getSource()->getValue()));
		data << QVariant(QString::fromStdString(statePrototype->getMappedTo()->getValue()));
		data << QVariant(QString::fromStdString(statePrototype->getPath()->getValue()));
		TreeItem *statePrototypeItem = new TreeItem(data, statesItem);
		statePrototypeItem->setItemType(ItemType::StatePrototypeType);
		statesItem->appendChild(statePrototypeItem);
	}
	*/
}

TreeItem * DataStoresTreeModel::getItem(const QModelIndex & index) const
{
	if (index.isValid()) {
		TreeItem *item = static_cast<TreeItem*>(index.internalPointer());
		if (item)
			return item;
	}
	return rootItem;
}




FunctionCallersModel::FunctionCallersModel(QObject* parent) :
	QAbstractTableModel(parent) {  
	Util4ConfigXML util4ConfigXML;
	functionCallers = util4ConfigXML.getFunctionCallers();
	vector<FunctionCallerPrototype*> functionCallerPrototypes = functionCallers->getFunctionCallerPrototypes();
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	if (functionCallerPrototypes.size() != modelicaInfo.getFunctionCallerVec().size()) {
		vector<FunctionCallerPrototype*> functionCallerPrototypes_ = vector<FunctionCallerPrototype*>();
		for (auto functionCaller : modelicaInfo.getFunctionCallerVec()) {
			FunctionCallerPrototype* functionCallerPrototype = new FunctionCallerPrototype();
			functionCallerPrototype->setID(util4ConfigXML.getUUID4());
			Source* source = new Source();
			source->setValue(util4ConfigXML.getRelativePath(functionCaller.getFullName(),util4ConfigXML.getModelicaName()));
			functionCallerPrototype->setSource(source);
			functionCallerPrototypes_.push_back(functionCallerPrototype);
		}
		functionCallers->setFunctionCallerPrototypes(functionCallerPrototypes_);
	}

}

int FunctionCallersModel::columnCount(const QModelIndex & parent) const
{
	return 3;
}

Qt::ItemFlags FunctionCallersModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant FunctionCallersModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= functionCallers->getFunctionCallerPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		FunctionCallerPrototype* functionCallerPrototype = functionCallers->getFunctionCallerPrototypes().at(index.row());
		//InportPrototype* inportPrototype = inports->getInportPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(functionCallerPrototype->getSource()->getValue());
		}
		//else if (index.column() == 1) {
		//	return QString::fromStdString(inportPrototype->getDataAccessMode()->getValue());
		//}
		else if (index.column() == 1) {
			string namePort = MapRecordSingleton::getInstance().getID2NameMap()[functionCallerPrototype->getCLIENT_PORT_REF_ID()];
			//namePort = namePort.substr(0, namePort.length() - 5);
			return QString::fromStdString(namePort);
		}
		else if (index.column() == 2) {
			//map<string, string> idPort2IdDataElementMap = MapRecordSingleton::getInstance().getIdPort2idDataElementMap();
			//string idDataElement = idPort2IdDataElementMap[inportPrototype->getRECEIVED_PORT_REF_ID()];

			//<Inport-Prototype>添加ELEMENT-REF-ID属性
			//string idDataElement = inportPrototype->getELEMENT_REF_ID();
			string idOperation = functionCallerPrototype->getOPERATION_REF_ID();
			string nameOperation = MapRecordSingleton::getInstance().getID2NameMap()[idOperation];
			//	nameElement = nameElement.substr(0, nameElement.length() - 8);
			return QString::fromStdString(nameOperation);

		}

	}

	return QVariant();
}

bool FunctionCallersModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {
		FunctionCallerPrototype* functionCallerPrototype = functionCallers->getFunctionCallerPrototypes().at(index.row());
		Util4ConfigXML util4ConfigXML;
		if (index.column() == 1) {
			functionCallerPrototype->setCLIENT_PORT_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_port"]);
			//Util4ConfigXML util4ConfigXML;
			//ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
			//for (auto rPort:modelicaInfo.getRPortVec()) {
			//	if (inportPrototype->getSource()->getValue() == rPort.getName()) {
			//		Period* period = new Period();
			//		period->setValue(rPort.getPeriod());
			//		vector<ReceiverPortPrototype*> receiverPortPrototypes = util4ConfigXML.getReceiverPorts()->getReceiverPortPrototypes();
			//		for (auto receiverPortPrototype : receiverPortPrototypes) {
			//			if (receiverPortPrototype->getID() == inportPrototype->getRECEIVED_PORT_REF_ID()) {
			//				receiverPortPrototype->setPeriod(period);
			//			}
			//		}
			//		


			//	}

			//}

			//
			//util4ConfigXML.constructAccess();
		}
		else if (index.column() == 2) {
			//<Inport-Prototype>添加ELEMENT-REF-ID属性
			functionCallerPrototype->setOPERATION_REF_ID(MapRecordSingleton::getInstance().getName2IDMap()[value.toString().toStdString() + "_operation"]);

		}
		emit dataChanged(index, index);
			return true;
		}
	

		return false;
	
}

int FunctionCallersModel::rowCount(const QModelIndex & parent) const
{
	return functionCallers->getFunctionCallerPrototypes().size();
}

QVariant FunctionCallersModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Source";
		}
		else if (section == 1) {
			return "ClientPort";
		}
		else if (section == 2) {
			return "Operation";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex FunctionCallersModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex FunctionCallersModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool FunctionCallersModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool FunctionCallersModel::removeRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

bool FunctionCallersModel::insertRows(int row, int count, const QModelIndex & parent)
{
	return false;
}



//新加ConnectionsModel
ConnectionsModel::ConnectionsModel(QObject* parent) :
	QAbstractTableModel(parent) {

	string fullName = ModelicaInfo::getInstance().getFullName();
	MWint cur_key = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(fullName);
	MWint key_top = ClassMgrPtr->GetMoHandler()->GetTopClassInFileByKey(cur_key);

	std::vector<MWint> vec_keys;//嵌套类的key
	std::vector<MWint> vec_connectkeys;//连接线的key

	// 定义一个用于存储connectkey和key对应关系的unordered_map,用于后续获取Path
	std::unordered_map<MWint, MWint> connectKeyToKeyMap;
	ClassMgrPtr->GetMoHandler()->GetNestedClassKeys(key_top, vec_keys);//获取嵌套类的key
	for (auto key : vec_keys) {
		//std::string FullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		//std::string Name = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		ClassMgrPtr->GetMoHandler()->GetConnectionKeys(key, vec_connectkeys, true);//获取连接线的key

		for (const auto& connectkey : vec_connectkeys) {
			// 将connectkey和对应的key存入map中
			if (connectKeyToKeyMap.find(connectkey) == connectKeyToKeyMap.end()) {
				connectKeyToKeyMap[connectkey] = key;
			}
		}
	}

	Util4SignalsXML util4SignalsXML;
	connections = util4SignalsXML.getConnections();
	vector<ConnectionPrototype*> connectionPrototypes = connections->getConnectionPrototypes();
	if (connectionPrototypes.size() != vec_connectkeys.size()) {
		connectionPrototypes = vector<ConnectionPrototype*>();
		for (auto connectkey : vec_connectkeys) {
			ConnectionPrototype* connectionPrototype = new ConnectionPrototype();
			MWint lkey;
			MWint rkey;
			//该连线connectKey的左右两端的模型键值
			ClassMgrPtr->GetMoHandler()->GetConnectionPortKeys(connectkey, &lkey, &rkey);
			connectionPrototype->setLName(ClassMgrPtr->GetMoHandler()->GetNameProp(lkey));

			Path* path = new Path();
			MWint keyForConnectKey = connectKeyToKeyMap[connectkey];
			path->setValue(ClassMgrPtr->GetMoHandler()->GetFullnameProp(keyForConnectKey));
			connectionPrototype->setPath(path);

			connectionPrototypes.push_back(connectionPrototype);
		}
		connections->setConnectionPrototypes(connectionPrototypes);
	}

}

int ConnectionsModel::columnCount(const QModelIndex & parent) const
{
	return 3;
}

Qt::ItemFlags ConnectionsModel::flags(const QModelIndex & index) const
{
	if (!index.isValid()) {
		return Qt::ItemIsEnabled;
	}
	if (index.column() == 0) {
		Qt::ItemFlags flags = QAbstractItemModel::flags(index);
		// Remove the Qt::ItemIsEditable flag for the third column
		flags &= ~Qt::ItemIsEditable;
		return flags;
	}
	return QAbstractItemModel::flags(index) | Qt::ItemIsEditable;
}

QVariant ConnectionsModel::data(const QModelIndex & index, int role) const
{
	if (!index.isValid()) {
		return QVariant();
	}
	if (index.row() >= connections->getConnectionPrototypes().size()) {
		return QVariant();
	}
	if (role == Qt::DisplayRole || role == Qt::EditRole) {
		ConnectionPrototype* connectionPrototype = connections->getConnectionPrototypes().at(index.row());
		if (index.column() == 0) {
			return QString::fromStdString(connectionPrototype->getLName());
		}
		else if (index.column() == 1) {
			return QString::fromStdString(connectionPrototype->getPath()->getValue());
		}
		else if (index.column() == 2) {
			return QString::fromStdString(connectionPrototype->getIS_SIGNAL());
		}
	}
	return QVariant();
}

bool ConnectionsModel::setData(const QModelIndex & index, const QVariant & value, int role)
{
	if (index.isValid() && role == Qt::EditRole) {

		ConnectionPrototype* connectionPrototype = connections->getConnectionPrototypes().at(index.row());
		if (index.column() == 2) {
			connectionPrototype->setIS_SIGNAL(value.toString().toStdString());
			SignalBean& signalBean = SignalBean::getInstance();
			signalBean.setHasModefied(true);
		}
		emit dataChanged(index, index);
		return true;
	}
	return false;
}

int ConnectionsModel::rowCount(const QModelIndex & parent) const
{
	return connections->getConnectionPrototypes().size();
}

QVariant ConnectionsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
	if (role == Qt::DisplayRole && orientation == Qt::Horizontal) {
		// 返回水平标题
		if (section == 0) {
			return "Source";
		}
		else if (section == 1) {
			return "Path";
		}
		else if (section == 2) {
			return "Is Signal";
		}
	}
	// 对于垂直标题或者其他角色，返回空的QVariant
	return QVariant();
}

QModelIndex ConnectionsModel::index(int row, int column, const QModelIndex & parent)
{
	return QModelIndex();
}

QModelIndex ConnectionsModel::parent(const QModelIndex & index)
{
	return QModelIndex();
}

bool ConnectionsModel::insertColumns(int column, int count, const QModelIndex & parent)
{
	return false;
}

bool ConnectionsModel::removeRows(int row, int count, const QModelIndex & parent)
{
	return false;
}

bool ConnectionsModel::insertRows(int row, int count, const QModelIndex & parent)
{
	return false;
}