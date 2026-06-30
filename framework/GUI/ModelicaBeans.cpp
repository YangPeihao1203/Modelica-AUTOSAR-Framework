#include "ModelicaBeans.h"
#include<iterator>
#include <iostream>
#include <map>
#include <vector>
#include <algorithm>

void VisibleElement::setFullName(string fullName)
{
	this->fullName = fullName;
}

string VisibleElement::getFullName()
{
	return this->fullName;
}

void VisibleElement::setName(string name)
{
	this->name = name;
}

string VisibleElement::getName()
{
	return string(this->name);
}

void VisibleElement::setParentName(string parentName)
{
	this->parentName = parentName;
}

string VisibleElement::getParentName()
{
	return this->parentName;
}

void RPort::setPeriod(string period)
{
	this->period = period;
}

string RPort::getPeriod()
{
	return this->period;
}

void ModelicaInfo::setMoFilePath(string moFilePath)
{
	this->moFilePath = moFilePath;
}

string ModelicaInfo::getMoFilePath()
{
	return this->moFilePath;
}

void ModelicaInfo::setFullName(string fullName)
{
	this->fullName = fullName;
}

string ModelicaInfo::getFullName()
{
	return this->fullName;
}

void ModelicaInfo::setModelName(string modelName)
{
	this->modelName = modelName;
}

string ModelicaInfo::getModelName()
{
	return string(modelName);
}

void ModelicaInfo::setRunnableEntitiesVec(vector<RunnableEntityModelica> runnableEntitiesVec)
{
	this->runnableEntitiesVec = runnableEntitiesVec;
}

vector<RunnableEntityModelica> ModelicaInfo::getRunnableEntitiesVec()
{
	return vector <RunnableEntityModelica>(this->runnableEntitiesVec);
}


void ModelicaInfo::setRPortsVec(vector<RPort> rPortsVec)
{
	this->rPortsVec = rPortsVec;
}

vector<RPort> ModelicaInfo::getRPortVec()
{
	return vector<RPort>(this->rPortsVec);
}

void ModelicaInfo::setPPortsVec(vector<PPortModelica> pPortsVec)
{
	this->pPortsVec = pPortsVec;
}

vector<PPortModelica> ModelicaInfo::getPPortVec()
{
	return vector<PPortModelica>(this->pPortsVec);
}

void ModelicaInfo::setPidsVec(vector<PidModelica> pidsVec)
{
	this->pidsVec = pidsVec;
}

vector<PidModelica>ModelicaInfo::getPidsVec()
{
	return vector<PidModelica>(this->pidsVec);
}

void ModelicaInfo::setIrvsVec(vector<IrvModelica> irvsVec)
{
	this->irvsVec = irvsVec;
}

vector<IrvModelica>ModelicaInfo::getIrvsVec()
{
	return vector<IrvModelica>(this->irvsVec);
}

void ModelicaInfo::setParametersVec(vector<ParameterModelica> parametersVec)
{
	this->parametersVec = parametersVec;
}

vector<ParameterModelica> ModelicaInfo::getParametersVec()
{
	return vector<ParameterModelica>(this->parametersVec);
}

void ModelicaInfo::setDataStoreMemoryVec(vector<DataStoreMemoryModelica> dataStoreMemoryVec)
{
	this->dataStoreMemoryVec = dataStoreMemoryVec;
}

vector<DataStoreMemoryModelica> ModelicaInfo::getDataStoreMemoryVec()
{
	return vector<DataStoreMemoryModelica>(this->dataStoreMemoryVec);
}

void ModelicaInfo::setFunctionCallerVec(vector<FunctionCallerModelica> functionCallerVec)
{
	this->functionCallerVec = functionCallerVec;
}

vector<FunctionCallerModelica> ModelicaInfo::getFunctionCallerVec()
{
	return this->functionCallerVec;
}

bool ModelicaInfo::generateInitTxt(string filePath)
{

	std::ofstream outputFile(filePath);

	// 检查文件是否成功打开
	if (!outputFile.is_open()) {
		std::cerr << "Failed to open file: " << filePath << std::endl;
		return false;
	}
	string initContent = "";
	string modelFullname = getFullName();
	MWint cur_key = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(modelFullname);
	string modelName = ClassMgrPtr->GetMoHandler()->GetNameProp(cur_key);
	Utils* utils = new Utils();
	std::set<std::string>s;
	//获得RunnableEntity的内容
	std::vector<MWint> matchedKeys = vector<MWint>();
	std::string matchKeyword = "Integrator";
	utils->GetMatchKeys(cur_key, matchKeyword, &matchedKeys, s);
	for (auto key : matchedKeys) {
		std::string pIDFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		pIDFullName = utils->replaceKeyWord(pIDFullName, Type2NameMap);
		string pidName = utils->interceptRelativePaths(pIDFullName, modelName);
		QString q_pidName = QString::fromStdString(pidName);
		QStringList q_pidList = q_pidName.split(".");
		MwStrList name_nodes;
		for (QString q_pid : q_pidList) {
			name_nodes.push_back(q_pid.toStdString());
		}
		//查找k的值
		name_nodes.push_back("k");
		string k = ClassMgrPtr->GetMoHandler()->GetParamValue(cur_key, name_nodes);
		string name_parameter;
		for (string name_node : name_nodes) {
			name_parameter += name_node + ".";
		}
		if (!name_parameter.empty()) {
			name_parameter.erase(name_parameter.size() - 1);
		}

		initContent = initContent + name_parameter + " = " + k + "\n";
		name_nodes.pop_back();
		//查找y_start的值
		name_nodes.push_back("y_start");
		string y_start = ClassMgrPtr->GetMoHandler()->GetParamValue(cur_key, name_nodes);
		name_parameter = "";
		for (string name_node : name_nodes) {
			name_parameter += name_node + ".";
		}
		if (!name_parameter.empty()) {
			name_parameter.erase(name_parameter.size() - 1);
		}
		initContent = initContent + name_parameter + " = " + y_start + "\n";
		name_nodes.pop_back();
	}

	matchedKeys = vector<MWint>();
	matchKeyword = "Gain";
	utils->GetMatchKeys(cur_key, matchKeyword, &matchedKeys, s);
	for (auto key : matchedKeys) {
		std::string gainFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		gainFullName = utils->replaceKeyWord(gainFullName, Type2NameMap);
		string gainName = utils->interceptRelativePaths(gainFullName, modelName);
		QString q_gainName = QString::fromStdString(gainName);
		QStringList q_gainList = q_gainName.split(".");
		MwStrList name_nodes;
		for (QString q_gain : q_gainList) {
			name_nodes.push_back(q_gain.toStdString());
		}
		//查找k的值
		name_nodes.push_back("k");
		string k = ClassMgrPtr->GetMoHandler()->GetParamValue(cur_key, name_nodes);
		string name_parameter;
		for (string name_node : name_nodes) {
			name_parameter += name_node + ".";
		}
		if (!name_parameter.empty()) {
			name_parameter.erase(name_parameter.size() - 1);
		}

		initContent = initContent + name_parameter + " = " + k + "\n";
		name_nodes.pop_back();
	}

	matchedKeys = vector<MWint>();
	matchKeyword = "Add";
	utils->GetMatchKeys(cur_key, matchKeyword, &matchedKeys, s);
	for (auto key : matchedKeys) {
		std::string addFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		addFullName = utils->replaceKeyWord(addFullName, Type2NameMap);
		string addName = utils->interceptRelativePaths(addFullName, modelName);
		QString q_addName = QString::fromStdString(addName);
		QStringList q_addList = q_addName.split(".");
		MwStrList name_nodes;
		for (QString q_add : q_addList) {
			name_nodes.push_back(q_add.toStdString());
		}
		//查找k的值
		name_nodes.push_back("k1");
		string k1 = ClassMgrPtr->GetMoHandler()->GetParamValue(cur_key, name_nodes);
		string name_parameter;
		for (string name_node : name_nodes) {
			name_parameter += name_node + ".";
		}
		if (!name_parameter.empty()) {
			name_parameter.erase(name_parameter.size() - 1);
		}

		initContent = initContent + name_parameter + " = " + k1 + "\n";
		name_nodes.pop_back();

		//查找k的值
		name_nodes.push_back("k2");
		string k2 = ClassMgrPtr->GetMoHandler()->GetParamValue(cur_key, name_nodes);
		name_parameter = "";
		for (string name_node : name_nodes) {
			name_parameter += name_node + ".";
		}
		if (!name_parameter.empty()) {
			name_parameter.erase(name_parameter.size() - 1);
		}

		initContent = initContent + name_parameter + " = " + k2 + "\n";
		name_nodes.pop_back();


	}


	outputFile << initContent;
	outputFile.close();
	return true;


}

void ModelicaInfo::loadInfo()
{
	//MwMoGraphicsViewController *mo_controller = MwAppPtr->GetWorkbench()->GetMoGVController();
	//MWint cur_key = mo_controller->GetCurrentClassKey();
	MWint cur_key = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(getFullName());
	string modelName = ClassMgrPtr->GetMoHandler()->GetNameProp(cur_key);

	MWint key_top = ClassMgrPtr->GetMoHandler()->GetTopClassInFileByKey(cur_key);
	string name_top_full = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key_top);
	this->setModelName(modelName);
	Utils* utils = new Utils();
	std::set<std::string>s;




	//0.0 RunnableEntity组件类型名称和组件名称的映射
	std::vector<MWint> toReplacedKeys = vector<MWint>();
	std::string matchKeyword = "RunnableEntity";
	utils->GetMatchKeys(cur_key, matchKeyword, &toReplacedKeys, s);

	for (auto key : toReplacedKeys) {
		std::string runnableEntityFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		std::string runnableEntityName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		std::string prop = "Type";
		std::string propValueVar = ClassMgrPtr->GetMoHandler()->GetPropAsString(key, prop);
		std::string typeValue = name_top_full + "." + propValueVar;
		Type2NameMap[typeValue] = runnableEntityFullName;
		//sortByKeyLength(Type2NameMap);
		/*
		QStringList nameQStringList = QString::fromStdString(runnableEntityFullName).split(".");
		nameQStringList.pop_back();
		std::string parentModelName = nameQStringList.join(".").toStdString();//M2.Example.autosar_swc
		MWint parentModelKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(parentModelName);


		std::list<std::string> nameList;
		nameList.push_back(runnableEntityName);//r_port
		MWint classKey;
		MWint componentNameKey = ClassMgrPtr->GetMoHandler()->LookupCompAndTypeEx(parentModelKey, nameList, &classKey);

		std::string componentClassName = ClassMgrPtr->GetMoHandler()->GetNameProp(classKey);//Todo 获取到另外端口所在组件的类型，从而设置是Port，还是LocalIRV
		Type2NameMap[componentClassName] = runnableEntityName;
		*/
	}


	//0.1Subsystem的组件类型名称和组件名称的映射
	toReplacedKeys = vector<MWint>();
	matchKeyword = "Subsystem";
	utils->GetMatchKeys(cur_key, matchKeyword, &toReplacedKeys, s);

	for (auto key : toReplacedKeys) {
		std::string subSystemFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		std::string subSystemName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);//Subsystem的key值
		std::string prop = "Type";
		std::string propValueVar = ClassMgrPtr->GetMoHandler()->GetPropAsString(key, prop);
		std::string typeValue = name_top_full + "." + propValueVar;
		subSystemFullName = utils->replaceKeyWord(subSystemFullName, Type2NameMap);
		Type2NameMap[typeValue] = subSystemFullName;
		//sortByKeyLength(Type2NameMap);
		/*
		QStringList nameQStringList = QString::fromStdString(subSystemFullName).split(".");
		nameQStringList.pop_back();
		std::string parentModelName = nameQStringList.join(".").toStdString();//M2.Example.autosar_swc
		MWint parentModelKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(parentModelName);


		std::list<std::string> nameList;
		nameList.push_back(subSystemName);//r_port
		MWint classKey;
		*/
		//这一块是要找entyityConnectComp的类型。要注意Modelica实例对象（即，组件）和类型的区别。下面的内容中,entityConnectNameList是实例相对于autosarModelKey的相对路径列表
		//connectClassKey表示该实例类型的Key，connectCompKey表示该实例的Key
		/*
		MWint componentNameKey = ClassMgrPtr->GetMoHandler()->LookupCompAndTypeEx(parentModelKey, nameList, &classKey);

		std::string componentClassName = ClassMgrPtr->GetMoHandler()->GetNameProp(classKey);//Todo 获取到另外端口所在组件的类型，从而设置是Port，还是LocalIRV
		Type2NameMap[componentClassName] = subSystemName;
		*/

	}


	//0.2 RunnableEntity组件类型名称和组件名称的映射
	/*
	toReplacedKeys = vector<MWint>();
	matchKeyword = "RunnableEntity";
	utils->GetMatchKeys(cur_key, matchKeyword, &toReplacedKeys, s);

	for (auto key : toReplacedKeys) {
		std::string runnableEntityFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		std::string runnableEntityName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);//Subsystem的key值


		QStringList nameQStringList = QString::fromStdString(runnableEntityFullName).split(".");
		nameQStringList.pop_back();
		std::string parentModelName = nameQStringList.join(".").toStdString();//M2.Example.autosar_swc
		MWint parentModelKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(parentModelName);


		std::list<std::string> nameList;
		nameList.push_back(runnableEntityName);//r_port
		MWint classKey;
		MWint componentNameKey = ClassMgrPtr->GetMoHandler()->LookupCompAndTypeEx(parentModelKey, nameList, &classKey);

		std::string componentClassName = ClassMgrPtr->GetMoHandler()->GetNameProp(classKey);//Todo 获取到另外端口所在组件的类型，从而设置是Port，还是LocalIRV
		Type2NameMap[componentClassName] = runnableEntityName;
	}

	*/



	// 表示rports，和simulink中的例子对应要作为Code Mappings->Inports->Source中的内容
	std::vector<MWint> rPortKeys;
	matchKeyword = "RPORT";
	utils->GetMatchKeys(cur_key, matchKeyword, &rPortKeys, s);

	vector<RPort> rPortsVec;
	for (auto key : rPortKeys) {
		RPort rPort;
		std::string rPORTFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		//获取period
	//	QStringList rPORTQStringList = QString::fromStdString(rPORTFullName).split(".");
	//	rPORTQStringList.pop_back();
	//	std::string autosarModelName = rPORTQStringList.join(".").toStdString();
	//	MWint autosarModelKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(autosarModelName);
		std::string nameRPORT = ClassMgrPtr->GetMoHandler()->GetNameProp(key);

		//	std::list<std::string> rportNameList;
		//	rportNameList.push_back(nameRPORT);
		//	MWint rportClassKey;
		//	MWint key = ClassMgrPtr->GetMoHandler()->LookupCompAndTypeEx(autosarModelKey, rportNameList, &rportClassKey);
		MwStrList name_nodes;
		name_nodes.push_back(nameRPORT);
		name_nodes.push_back("sample_time");

		std::string period = ClassMgrPtr->GetMoHandler()->GetParamValue(cur_key, name_nodes);

		//	rPORTFullName = utils->filterModelicaSubsystem(rPORTFullName, Type2NameMap);
		rPort.setFullName(rPORTFullName);
		rPort.setName(utils->interceptRelativePaths(rPORTFullName, modelName));
		rPort.setParentName(utils->getParentName(rPORTFullName, modelName));
		rPort.setPeriod(period);
		rPortsVec.push_back(rPort);
	}
	this->setRPortsVec(rPortsVec);

	std::vector<MWint> pPortKeys;
	matchKeyword = "PPORT";
	utils->GetMatchKeys(cur_key, matchKeyword, &pPortKeys, s);

	vector<PPortModelica> pPortsVec;

	for (auto key : pPortKeys) {
		PPortModelica pPort;
		std::string pPORTFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		std::string pPORTName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		//pPORTFullName = utils->filterModelicaSubsystem(pPORTFullName, Type2NameMap);
		pPort.setFullName(pPORTFullName);
		//std::string pPORTName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		pPort.setName(utils->interceptRelativePaths(pPORTFullName, modelName));
		pPort.setParentName(utils->getParentName(pPORTFullName, modelName));
		pPortsVec.push_back(pPort);
	}
	this->setPPortsVec(pPortsVec);

	std::vector<MWint> iRVKeys;
	matchKeyword = "IRV";
	utils->GetMatchKeys(cur_key, matchKeyword, &iRVKeys, s);

	for (auto key : iRVKeys) {
		IrvModelica iRV;
		std::string iRVFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		iRV.setFullName(iRVFullName);
		//std::string iRVName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		iRV.setName(utils->interceptRelativePaths(iRVFullName, modelName));
		iRV.setParentName(utils->getParentName(iRVFullName, modelName));
		irvsVec.push_back(iRV);
	}
	this->setIrvsVec(irvsVec);

	std::vector<MWint> pIDs;
	matchKeyword = "(Integrator|Delay)";
	utils->GetMatchKeys(cur_key, matchKeyword, &pIDs, s);

	for (auto key : pIDs) {
		PidModelica pID;

		std::string pIDFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		std::string pIDName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		pIDFullName = utils->replaceKeyWord(pIDFullName, Type2NameMap);
		pID.setFullName(pIDFullName);
		//std::string pIDName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		pID.setName(pIDName);
		pID.setParentName(utils->getParentName(pIDFullName, modelName));
		pidsVec.push_back(pID);
	}
	this->setPidsVec(pidsVec);


   //DataStoreMemory的配置
	std::vector<MWint> dataStoreMemories;
	matchKeyword = "(DataStoreMemory)";
	utils->GetMatchKeys(cur_key, matchKeyword, &dataStoreMemories, s);
	for (auto key : dataStoreMemories) {
		DataStoreMemoryModelica dataStoreMemeory;
		std::string dataStoreMemoryFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		std::string dataStoreMemoryName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		dataStoreMemoryFullName = utils->replaceKeyWord(dataStoreMemoryFullName, Type2NameMap);
		dataStoreMemeory.setFullName(dataStoreMemoryFullName);
		//std::string pIDName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		dataStoreMemeory.setName(dataStoreMemoryName);
		dataStoreMemeory.setParentName(utils->getParentName(dataStoreMemoryFullName, modelName));

		dataStoreMemoryVec.push_back(dataStoreMemeory);
	}

	//FunctionCaller的配置
	std::vector<MWint> functionCallers;
	matchKeyword = "(FunctionCaller)";
	utils->GetMatchKeys(cur_key, matchKeyword, &functionCallers, s);
	for (auto key : functionCallers) {
		FunctionCallerModelica functionCaller;
		std::string functionCallerFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		std::string functionCallerName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		functionCallerFullName = utils->replaceKeyWord(functionCallerFullName, Type2NameMap);
		functionCaller.setFullName(functionCallerFullName);
		//std::string pIDName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		functionCaller.setName(functionCallerName);
		functionCaller.setParentName(utils->getParentName(functionCallerFullName, modelName));

		functionCallerVec.push_back(functionCaller);
	}








	//1 表示Runnable Enitity，和simulink中的例子对应要作为Code Mappings->Functions->Source中的内容
	std::vector<MWint> runnableKeys;
	matchKeyword = "RunnableEntity";
	utils->GetMatchKeys(cur_key, matchKeyword, &runnableKeys, s);

	vector<RunnableEntityModelica> runnableEntitiesVec;

	RunnableEntityModelica runnableEntityModelica;
	runnableEntityModelica.setFullName("DataDictionary");
	runnableEntitiesVec.push_back(runnableEntityModelica);

	for (auto key : runnableKeys)
	{
		RunnableEntityModelica runnableEntityModelica;
		std::string entityFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		std::string entityName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);//RunnableEntity

		//本循环中下面的都是新增测试的

		QStringList entityQStringList = QString::fromStdString(entityFullName).split(".");
		entityQStringList.pop_back();
		std::string autosarModelName = entityQStringList.join(".").toStdString();//M2.Example.autosar_swc
		MWint autosarModelKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(autosarModelName);

		//connectKeyList表示的是，在autosarModelKey（键值）中，entityName（模型名）所相连的所有连线的集合
		std::vector<MWint> connectKeyList = ClassMgrPtr->GetMoHandler()->LookupConnectionsOfPort(autosarModelKey, entityName);//注意这个函数，第一个参数表示父级模型id，第二个参数表示父级模型所包含的子模型中某个子模型的名字。返回值为与这个子模型相关的所有的连线的key值列表。

//		std::vector<std::string > RunnableEntity_nameConnectComClass_list;
		foreach(auto connectKey, connectKeyList) {
			MWint lkey;
			MWint rkey;
			//该连线connectKey的左右两端的模型键值
			ClassMgrPtr->GetMoHandler()->GetConnectionPortKeys(connectKey, &lkey, &rkey);
			//对应的左右两端的模型名
			std::string lname = ClassMgrPtr->GetMoHandler()->GetNameProp(lkey);//r_port
			std::string rname = ClassMgrPtr->GetMoHandler()->GetNameProp(rkey);//RunnableEntity.u
			//获得在autosarModelKey父模型下的两个相连的直接1层子模型
			QString lCompName = QString::fromStdString(lname).split(".").at(0);//r_port
			QString rCompName = QString::fromStdString(rname).split(".").at(0);//RunnableEntity
			bool flag = lCompName.toStdString() == entityName;
			//entityConnectComp表示的是与本RunnableEnity相连的另一个模型名字
			//thisCompName表示的是本RunanbleEntity的名字，比如RunnableEntity.u1
			QString entityConnectComp;
			std::string thisCompName;
			if (flag)
			{
				entityConnectComp = rCompName;
				thisCompName = lname;
			}
			else
			{
				entityConnectComp = lCompName;//r_port
				thisCompName = rname;//RunnableEntity.u
			}//判断线两头模型位置并获取模型名
			entityQStringList.push_back(entityConnectComp);//r_port
			//entityConnectName表示的是与本RunnableEntity相连的另一个模型的全名
			std::string entityConnectName = entityQStringList.join(".").toStdString();//M2.Example.autosar_swc.r_port
			//QStringList thisCompNameList = QString::fromStdString(thisCompName).split(".");
			entityQStringList.pop_back(); //再退回

			std::list<std::string> entityConnectNameList;
			entityConnectNameList.push_back(entityConnectComp.toStdString());//r_port
			MWint connectClassKey;
			//这一块是要找entyityConnectComp的类型。要注意Modelica实例对象（即，组件）和类型的区别。下面的内容中,entityConnectNameList是实例相对于autosarModelKey的相对路径列表
			//connectClassKey表示该实例类型的Key，connectCompKey表示该实例的Key
			MWint connectCompKey = ClassMgrPtr->GetMoHandler()->LookupCompAndTypeEx(autosarModelKey, entityConnectNameList, &connectClassKey);

			std::string nameConnectComClass = ClassMgrPtr->GetMoHandler()->GetNameProp(connectClassKey);//Todo 获取到另外端口所在组件的类型，从而设置是Port，还是LocalIRV
			//RPORT1
			//RunnableEntity_nameConnectComClass_list.push_back(nameConnectComClass);

			QStringList thisCompNameListQ = QString::fromStdString(thisCompName).split(".");//RunnableEntity、u
			std::list<std::string> thisCompNameList;
			for (auto thisCompNameQ : thisCompNameListQ)
			{
				thisCompNameList.push_back(thisCompNameQ.toStdString());//RunnableEntity、u
			}
			MWint classKey;
			MWint thisCompKey = ClassMgrPtr->GetMoHandler()->LookupCompAndTypeEx(autosarModelKey, thisCompNameList, &classKey);
			std::string nameThisComClass = ClassMgrPtr->GetMoHandler()->GetNameProp(classKey);//获取到本RunnableEntity的当前的连接的端口，从而判断是什么方向的线
			//AutoInput1
			std::regex keyWordInputReg(".*Input.*");
			std::regex keyWordRPORTReg("RPORT.*");
			std::regex keyWordPPORTReg("PPORT.*");
			std::regex keyWordIRVReg("IRV.*");

			bool matchInputRes = std::regex_match(nameThisComClass, keyWordInputReg);
			bool matchRPORTRes = std::regex_match(nameConnectComClass, keyWordRPORTReg);
			bool matchPPORTRes = std::regex_match(nameConnectComClass, keyWordPPORTReg);
			bool matchIRVRes = std::regex_match(nameConnectComClass, keyWordIRVReg);
			bool rPortsReadCheck = matchInputRes && matchRPORTRes;
			bool pPortsWriteCheck = (!matchInputRes) && matchPPORTRes;
			bool iRVReadCheck = matchInputRes && matchIRVRes;
			bool iRVWriteCheck = (!matchInputRes) && matchIRVRes;
			if (rPortsReadCheck)
			{
				runnableEntityModelica.setRPortsReadVec(rPortsVec, entityConnectName);
			}
			if (pPortsWriteCheck)
			{
				runnableEntityModelica.setPPortsWriteVec(pPortsVec, entityConnectName);
			}
			if (iRVReadCheck)
			{
				runnableEntityModelica.setIrvsReadVec(irvsVec, entityConnectName);
			}
			if (iRVWriteCheck)
			{
				runnableEntityModelica.setIrvsWriteVec(irvsVec, entityConnectName);
			}
			//对照着xml配置文件，有4种access：
			//1. 如果nameConnectComClass包含RPORT关键字，并且isInDirection为true，则表示XML文件中的Data-Read-Access
			//2. 如果nameConnectComClass包含PPORT关键字，且isInDirection为false,则表示XML文件中的Data-Write-Access
			//3. 如果nameConnectComClass包含IRV关键字，且isInDirection为true，且表示XML文件中的Read-Local-Access
			//4. 如果nameConnectComClass包含IRV关键字，且isInDirection为false，则表示XML文件中的Write-Local-Access

		}
		entityFullName = utils->replaceKeyWord(entityFullName, Type2NameMap);
		runnableEntityModelica.setFullName(entityFullName);
		runnableEntityModelica.setName(utils->interceptRelativePaths(entityFullName, modelName));
		runnableEntityModelica.setParentName(utils->getParentName(entityFullName, modelName));
		runnableEntitiesVec.push_back(runnableEntityModelica);

	}
	this->setRunnableEntitiesVec(runnableEntitiesVec);
	//表示积分器，和simulink中的例子对应要作为Code Mappings->Signals/States->States->Source中的内容

//	MWint topClassKey = ClassMgrPtr->GetMoHandler()->GetTopClassInFileByKey(cur_key);
	//M2模型库中具有AUTOSARTemplates、MSR、Utilities、VisibleElements这四个包，s容器表示不进行这4个包的内容搜索，因为其是模型库固有的内容，不是用户建立的模型
	//std::set<std::string>s;
//	s.insert("AUTOSARTemplates"); s.insert("MSR"); s.insert("Utilities"); s.insert("VisibleElements");

//	string topName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(topClassKey);

//	Utils* utils = new Utils();
	//做Parameter有关的内容工作
	MwStrList name_nodes;
	vector<MwParamInfo> cur_param_info;
	ClassMgrPtr->GetMoHandler()->GetParamInfoEx(cur_key, name_nodes, &cur_param_info);
	vector<ParameterModelica> parametersVec;
	for (auto param : cur_param_info) {
		ParameterModelica parameterModelica;
		parameterModelica.setParameterType(ParameterType::EnumModelParameters);
		parameterModelica.setName(param.ident);
		parameterModelica.setValue(param.value);
		parametersVec.push_back(parameterModelica);
	}
	this->setParametersVec(parametersVec);





	/*

	// 表示rports，和simulink中的例子对应要作为Code Mappings->Inports->Source中的内容
	std::vector<MWint> rPortKeys;
	matchKeyword = "RPORT";
	utils->GetMatchKeys(topClassKey, matchKeyword, &rPortKeys, s);

	vector<RPort> rPortsVec;
	for (auto key : rPortKeys) {

		RPort rPort;
		std::string rPORTFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		//获取period
		QStringList rPORTQStringList = QString::fromStdString(rPORTFullName).split(".");
		rPORTQStringList.pop_back();
		std::string autosarModelName = rPORTQStringList.join(".").toStdString();
		MWint autosarModelKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(autosarModelName);
		std::string nameRPORT = ClassMgrPtr->GetMoHandler()->GetNameProp(key);

		std::list<std::string> rportNameList;
		rportNameList.push_back(nameRPORT);
		MWint rportClassKey;
		MWint key = ClassMgrPtr->GetMoHandler()->LookupCompAndTypeEx(autosarModelKey, rportNameList, &rportClassKey);
		std::string name_parameter = "sample_time";
		std::list<std::string> parameterList;
		parameterList.push_back(name_parameter);
		std::string period = ClassMgrPtr->GetMoHandler()->GetParamValue(rportClassKey, parameterList);

		rPORTFullName = utils->filterModelicaSubsystem(rPORTFullName, Type2NameMap);
		rPort.setFullName(rPORTFullName);
		rPort.setName(utils->interceptRelativePaths(rPORTFullName, topName));
		rPort.setPeriod(period);
		rPortsVec.push_back(rPort);
	}
	this->setRPortsVec(rPortsVec);
	*/

	//表示pports,和simulink中的例子对应要作为Code Mappings->Outports->Source中的内容A
	/*
	std::vector<MWint> pPortKeys;
	matchKeyword = "PPORT";
	utils->GetMatchKeys(topClassKey, matchKeyword, &pPortKeys, s);

	vector<PPortModelica> pPortsVec;

	for (auto key : pPortKeys) {
		PPortModelica pPort;
		std::string pPORTFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		pPORTFullName = utils->filterModelicaSubsystem(pPORTFullName, Type2NameMap);
		pPort.setFullName(pPORTFullName);
		//std::string pPORTName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		pPort.setName(utils->interceptRelativePaths(pPORTFullName, topName));
		pPortsVec.push_back(pPort);
	}
	this->setPPortsVec(pPortsVec);
	*/
	//表示IRV，和simulink中的例子对应要作为Code Mappings->Data Transfers->Source中的内容
	/*
	std::vector<MWint> iRVKeys;
	matchKeyword = "IRV";
	utils->GetMatchKeys(topClassKey, matchKeyword, &iRVKeys, s);

	for (auto key : iRVKeys) {
		IrvModelica iRV;
		std::string iRVFullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		iRVFullName = utils->filterModelicaSubsystem(iRVFullName, Type2NameMap);
		iRV.setFullName(iRVFullName);
		//std::string iRVName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		iRV.setName(utils->interceptRelativePaths(iRVFullName, modelName));
		irvsVec.push_back(iRV);
	}
	this->setIrvsVec(irvsVec);
	*/






}

void RunnableEntityModelica::setRPortsReadVec(vector<RPort> rPortsReadVec, std::string entityConnectName)
{
	for (auto & obj : rPortsReadVec) {
		if (obj.getFullName() == entityConnectName) {
			this->rPortsReadVec.push_back(obj);
		}
	}
}


vector<RPort> RunnableEntityModelica::getRPortsReadVec()
{
	return vector<RPort>(this->rPortsReadVec);
}

void RunnableEntityModelica::setPPortsWriteVec(vector<PPortModelica> pPortsWriteVec, std::string entityConnectName)
{
	for (auto & obj : pPortsWriteVec) {
		if (obj.getFullName() == entityConnectName) {
			this->pPortsWriteVec.push_back(obj);
		}
	}
}

vector<PPortModelica> RunnableEntityModelica::getPPortsWriteVec()
{
	return vector<PPortModelica>(this->pPortsWriteVec);
}

void RunnableEntityModelica::setIrvsReadVec(vector<IrvModelica> irvsReadVec, std::string entityConnectName)
{
	for (auto & obj : irvsReadVec) {
		if (obj.getFullName() == entityConnectName) {
			this->irvsReadVec.push_back(obj);
		}
	}
}

vector<IrvModelica> RunnableEntityModelica::getIrvsReadVec()
{
	return vector<IrvModelica>(this->irvsReadVec);
}

void RunnableEntityModelica::setIrvsWriteVec(vector<IrvModelica> irvsWriteVec, std::string entityConnectName)
{
	for (auto & obj : irvsWriteVec) {
		if (obj.getFullName() == entityConnectName) {
			this->irvsWriteVec.push_back(obj);
		}
	}
}

vector<IrvModelica>RunnableEntityModelica::getIrvsWriteVec()
{
	return vector<IrvModelica>(this->irvsWriteVec);
}

ModelicaInfo::ModelicaInfo() {






}

void ParameterModelica::setValue(string value)
{
	this->value = value;
}

string ParameterModelica::getValue()
{
	return this->value;
}

void ParameterModelica::setParameterType(ParameterType type)
{
	this->type = type;
}

ParameterType ParameterModelica::getParameterType()
{
	return ParameterType(this->type);
}

void DataStoreMemoryModelica::setInitValue(string value)
{
	this->initValue = value;
}

string DataStoreMemoryModelica::getInitValue()
{
	return this->initValue;
}
