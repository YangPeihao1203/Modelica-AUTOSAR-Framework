#include "MapRecordSingleton.h"




MapRecordSingleton::MapRecordSingleton() {
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	SRInterfaces* srInterfaces = util4ConfigXML->getSRInterfaces();
	srInterfaces->addObserver(this);
	for (auto srInterface : srInterfaces->getSenderReceiverInterfaces()) {
		srInterface->addObserver(this);
		string id = srInterface->getID();
		string name = srInterface->getNAME();
		this->id2NameMap[id] = name;
		this->name2IdMap[name+"_interface"] = id;
		if (srInterface->getdataElements() != nullptr) {
			srInterface->getdataElements()->addObserver(this);
			for (auto variableDataPrototype : srInterface->getdataElements()->getVariableDataPrototypes()) {
				variableDataPrototype->addObserver(this);
				string id = variableDataPrototype->getID();
				string name = variableDataPrototype->getNAME();
				this->id2NameMap[id] = name;
				this->name2IdMap[name + "_element"] = id;
			}
		}
	}

	CSInterfaces* cSInterfaces = util4ConfigXML->getCSInterfaces();
	cSInterfaces->addObserver(this); 
	for (auto csInterface : cSInterfaces->getClientServerInterfaces()) {
		csInterface->addObserver(this); 
		string id = csInterface->getID();
		string name = csInterface->getNAME();
		this->id2NameMap[id] = name;
		this->name2IdMap[name + "_interface"] = id;
		if (csInterface->getOperations() != nullptr) {
			csInterface->getOperations()->addObserver(this);
			for (auto operationPrototype : csInterface->getOperations()->getOperationPrototypes()) {
				operationPrototype->addObserver(this);
				string id = operationPrototype->getID();
				string name = operationPrototype->getNAME();
				this->id2NameMap[id] = name;
				this->name2IdMap[name + "_operation"] = id;
			}
		}

	} 






	ReceiverPorts* receiverPorts = util4ConfigXML->getReceiverPorts();
	receiverPorts->addObserver(this);
	for (auto receiverPort : receiverPorts->getReceiverPortPrototypes()) {
		receiverPort->addObserver(this);
		string id = receiverPort->getID();
		string name = receiverPort->getNAME();
		this->id2NameMap[id] = name;
		this->name2IdMap[name + "_port"] = id;
		for (auto nonqueuedReceiverComSpec : receiverPort->getReceiverPortSpecs()->getNonqueuedReceiverComSpecs()) {
			idPort2idDataElementMap[id] = nonqueuedReceiverComSpec->getELEMENT_REF_ID();
			idDataElementMap2idPortMap[nonqueuedReceiverComSpec->getELEMENT_REF_ID()] = id;
		}
	}
	SenderPorts* senderPorts = util4ConfigXML->getSenderPorts();
	senderPorts->addObserver(this);
	for (auto senderPort : senderPorts->getSenderPortPrototypes()) {
		senderPort->addObserver(this);
		string id = senderPort->getID();
		string name = senderPort->getNAME();
		this->id2NameMap[id] = name;
		this->name2IdMap[name + "_port"] = id;
		for (auto nonqueuedSenderComSpec : senderPort->getSenderPortSpecs()->getNonqueuedSenderComSpecs()) {
			idPort2idDataElementMap[id] = nonqueuedSenderComSpec->getELEMENT_REF_ID();
			idDataElementMap2idPortMap[nonqueuedSenderComSpec->getELEMENT_REF_ID()] = id;
		}
	}

	ClientPorts* clientPorts = util4ConfigXML->getClientPorts();
	clientPorts->addObserver(this);
	for (auto clientPort : clientPorts->getClientPortPrototypes()) {
		clientPort->addObserver(this);
		string id = clientPort->getID();
		string name = clientPort->getNAME();
		this->id2NameMap[id] = name;
		this->name2IdMap[name + "_port"] = id;
	}

	Runnables* runnables = util4ConfigXML->getRunnables();
	runnables->addObserver(this);
	for (auto runnable : runnables->getRunnableEntities()) {
		runnable->addObserver(this);
		string id = runnable->getID();
		string name = runnable->getNAME();
		string runnableSymbol = runnable->getSymbol()->getValue() + "_runnable_symbol";
		this->id2NameMap[id] = name;
		this->id2NameMap[id + "runnable_symbol"] = runnableSymbol;
		this->name2IdMap[name + "_runnable"] = id;
		this->name2IdMap[runnableSymbol] = id + "_runnable_symbol";
		if (runnable->getEvents() != nullptr) {
			runnable->addObserver(this);
			runnable->getEvents()->addObserver(this);
			for (auto eventPrototype : runnable->getEvents()->getEventPrototypes()) {
				eventPrototype->addObserver(this);
				string id = eventPrototype->getID();
				string eventName = eventPrototype->getEventName()->getValue();
				this->id2NameMap[id] = eventName;
				this->name2IdMap[eventName + "_event"] = id;
			}
		}
	}
	IRVS* irvs = util4ConfigXML->getIRVS();
	irvs->addObserver(this);
	for (auto variableDataPrototype : irvs->getVariableDataPrototypes()) {
		variableDataPrototype->addObserver(this);
		string id = variableDataPrototype->getID();
		string name = variableDataPrototype->getNAME();
		this->id2NameMap[id] = name;
		this->name2IdMap[name + "_element"] = id;
	}



}

void MapRecordSingleton::update(const NotificationData & data)
{
	if (data.eventEnum==EventEnum::NameChangeEvent) {
		//设置的是id和name的映射
		if (data.label == Label::SenderReceiverInterfaceLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_interface");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second+"_interface"] = pair.first;
			}
		}
		else if (data.label == Label::VariableDataPrototypeLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_element" + data.parentInterfaceName);
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_element" + data.parentInterfaceName] = pair.first;
			}
		}
		else if (data.label == Label::ReceiverPortPrototypeLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_port");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_port"] = pair.first;
			}
		}
		else if (data.label == Label::SenderPortPrototypeLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_port");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_port"] = pair.first;
			}
		}
		else if (data.label == Label::ClientPortPrototypeLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_port");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_port"] = pair.first;
			}
		}
		else if (data.label == Label::RunnableEntityLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_runnable");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_runnable"] = pair.first;
			}
		}
		else if (data.label == Label::RunnableEntitySymbolLabel)  {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first+"_runnable_symbol");
				this->name2IdMap.erase(pair.second + "_runnable_symbol");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first+"_runnable_symbol"] = pair.second+"_runnable_symbol";
				this->name2IdMap[pair.second + "_runnable_symbol"] = pair.first+"_runnable_symbol";
			}
		}
		else if (data.label == Label::EventPrototypeLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_event");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_event"] = pair.first;
			}
		}
		else if (data.label == Label::ClientServerInterfaceLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second+"_interface");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_interface"] = pair.first;
			}
		}
		else if (data.label == Label::OperationPrototypeLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_operation");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_operation"] = pair.first;
			}
		}
	}
	else if(data.eventEnum == EventEnum::VectorChangeEvent) {
		//设置的是监听关系
		Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
		if (data.label == Label::SRInterfacesLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_interface");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_interface"] = pair.first;
			}
			SRInterfaces* srInterfaces = util4ConfigXML->getSRInterfaces();
			srInterfaces->addObserver(this);
			for (auto srInterface : srInterfaces->getSenderReceiverInterfaces()) {
				srInterface->addObserver(this);
				if (srInterface->getdataElements() != nullptr) {
					srInterface->getdataElements()->addObserver(this);
				}
			}
		}

		if (data.label == Label::CSInterfacesLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_interface");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_interface"] = pair.first;
			}
			CSInterfaces* csInterfaces = util4ConfigXML->getCSInterfaces();
			csInterfaces->addObserver(this);
			for (auto csInterface : csInterfaces->getClientServerInterfaces()) {
				csInterface->addObserver(this);
				if (csInterface->getOperations() != nullptr) {
					csInterface->getOperations()->addObserver(this);
				}
			}
		}

		else if(data.label == Label::ReceiverPortsLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_port");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_port"] = pair.first;
			}
			ReceiverPorts* receiverPorts = util4ConfigXML->getReceiverPorts();
			for (auto receiverPort : receiverPorts->getReceiverPortPrototypes()) {
				receiverPort->addObserver(this);
			}
		}
		else if (data.label == Label::SenderPortsLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_port");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_port"] = pair.first;
			}
			SenderPorts* senderPorts = util4ConfigXML->getSenderPorts();
			for (auto senderPort : senderPorts->getSenderPortPrototypes()) {
				senderPort->addObserver(this);
			}
		}

		else if (data.label == Label::ClientPortsLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_port");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_port"] = pair.first;
			}
			ClientPorts* clientPorts = util4ConfigXML->getClientPorts();
			for (auto clientPort : clientPorts->getClientPortPrototypes()) {
				clientPort->addObserver(this);
			}
		}

		else if (data.label == Label::DataElementsLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_element"+data.parentInterfaceName);
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_element" + data.parentInterfaceName] = pair.first;
			}
			for (auto variableDataPrototype : data.dataElements->getVariableDataPrototypes()) {
				variableDataPrototype->addObserver(this);
			}
		}
		else if (data.label == Label::OperationsLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_operation" + data.parentInterfaceName);
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_operation" + data.parentInterfaceName] = pair.first;
			}
			for (auto operationPrototype : data.operations->getOperationPrototypes()) {
				operationPrototype->addObserver(this);
			}
		}
		else if (data.label == Label::RunnablesLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				std::string suffix = "_runnable_symbol";
				if (pair.second.length() >= suffix.length() &&
					pair.second.compare(pair.second.length() - suffix.length(), suffix.length(), suffix) == 0) {
					std::cout << "字符串以'_runnable_symbol'结尾。" << std::endl;
					this->name2IdMap.erase(pair.second);
				}
				else {
					std::cout << "字符串不以'_runnable_symbol'结尾。" << std::endl;
					this->name2IdMap.erase(pair.second+"_runnable");
				}
				
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				std::string suffix = "_runnable_symbol";
				if (pair.second.length() >= suffix.length() &&
					pair.second.compare(pair.second.length() - suffix.length(), suffix.length(), suffix) == 0) {
					std::cout << "字符串以'_runnable_symbol'结尾。" << std::endl;
					this->name2IdMap[pair.second] = pair.first;
				}
				else {
					std::cout << "字符串不以'_runnable_symbol'结尾。" << std::endl;
					this->name2IdMap[pair.second+"_runnable"] = pair.first;
				}


				
			}
			Runnables* runnables = util4ConfigXML->getRunnables();
			for (auto runnable : runnables->getRunnableEntities()) {
				runnable->addObserver(this);
			}
		}
		else if (data.label == Label::RunnableEntityEventsLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_event");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_event"] = pair.first;
			}
			for (auto eventPrototype : data.events->getEventPrototypes()) {
				eventPrototype->addObserver(this);
			}
		}
		
		else if (data.label == Label::IRVSLabel) {
			for (const auto& pair : data.id2NameMapOld) {
				this->id2NameMap.erase(pair.first);
				this->name2IdMap.erase(pair.second + "_element");
			}
			for (const auto& pair : data.id2NameMapNew) {
				this->id2NameMap[pair.first] = pair.second;
				this->name2IdMap[pair.second + "_element"] = pair.first;
			}
			IRVS* irvs = util4ConfigXML->getIRVS();
			for (auto variableDataPrototype : irvs->getVariableDataPrototypes()) {
				variableDataPrototype->addObserver(this);
			}
		}

	}
	else if (data.eventEnum == EventEnum::PortAndDataElementEvent) {
		if (data.label == Label::ReceiverPortPrototypeLabel || data.label == Label::SenderPortPrototypeLabel) {
			for (const auto& pair : data.idPort2idElementOld) {
				this->idPort2idDataElementMap.erase(pair.first);
				this->idDataElementMap2idPortMap.erase(pair.second);
			}
			for (const auto& pair : data.idPort2idElementNew) {
				this->idPort2idDataElementMap[pair.first] = pair.second;
				this->idDataElementMap2idPortMap[pair.second] = pair.first;
			}
		}

	}
}