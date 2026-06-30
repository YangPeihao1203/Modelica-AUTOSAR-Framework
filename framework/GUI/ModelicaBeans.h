#pragma once
#include "mw_batch_sim_plugin.h"
#include <mw_develop/mw_workbench_core.h>
#include <mw_develop/mw_sim_inst_panel.h>
#include <mw_sdk.h>
#include"utils.h"
#include<string.h>
#include<map>
#include <unordered_map>
#define ClassMgrPtr MwAppPtr->GetClassManager()

class VisibleElement
{
private:
	string fullName;
	string name;
	string parentName;

public:
	void setFullName(string fullName);
	string getFullName();
	void setName(string name);
	string getName();
	void setParentName(string parentName);
	string getParentName();
};


class RPort :public VisibleElement
{
private:
	string period;
public:
	void setPeriod(string period);
	string getPeriod();
};

class PPortModelica :public VisibleElement
{

};

class PidModelica :public VisibleElement
{

};

class IrvModelica :public VisibleElement
{

};

class RunnableEntityModelica :public VisibleElement
{
private:
	std::vector<RPort>  rPortsReadVec;
	std::vector<PPortModelica>  pPortsWriteVec;
	std::vector<IrvModelica>  irvsReadVec;
	std::vector<IrvModelica>  irvsWriteVec;

public:
	void setRPortsReadVec(vector<RPort> rPortsReadVec, std::string entityConnectName);
	vector<RPort> getRPortsReadVec();
	void setPPortsWriteVec(vector<PPortModelica> pPortsWriteVec, std::string entityConnectName);
	vector<PPortModelica> getPPortsWriteVec();
	void setIrvsReadVec(vector<IrvModelica> irvsReadVec, std::string entityConnectName);
	vector<IrvModelica> getIrvsReadVec();
	void setIrvsWriteVec(vector<IrvModelica> irvsWriteVec, std::string entityConnectName);
	vector<IrvModelica> getIrvsWriteVec();
};

enum ParameterType {
	EnumModelParameterArguments,
	EnumModelParameters
};

class ParameterModelica:public VisibleElement {
private:
	string value; 
	ParameterType type;
public:
	void setValue(string value);
	string getValue();
	void setParameterType(ParameterType type);
	ParameterType getParameterType();


};

class DataStoreMemoryModelica :public VisibleElement {
private:
	string initValue;
public:
	void setInitValue(string value);
	string getInitValue();
};

class FunctionCallerModelica :public VisibleElement {
private:
	//string initValue;
public:
	//void setInitValue(string value);
	//string getInitValue();
};

class ModelicaInfo
{
private:
	string modelName;
	string fullName;
	string moFilePath;
	std::vector<RunnableEntityModelica> runnableEntitiesVec;
	std::vector<RPort>  rPortsVec;
	std::vector<PPortModelica>  pPortsVec;
	std::vector<PidModelica>  pidsVec;
	std::vector<IrvModelica>  irvsVec;
	std::vector<ParameterModelica> parametersVec;
	std::vector<DataStoreMemoryModelica> dataStoreMemoryVec;
	std::vector<FunctionCallerModelica> functionCallerVec;
	ModelicaInfo();
	ModelicaInfo(const ModelicaInfo&) = delete;
	ModelicaInfo& operator=(const ModelicaInfo&) = delete;
	unordered_map<string, string> Type2NameMap;


public:
	static ModelicaInfo& getInstance()
	{
		static ModelicaInfo instance;
		return instance;
	}

	void setMoFilePath(string moFilePath);
	string getMoFilePath();
	void setFullName(string fullName);
	string getFullName();
	void setModelName(string modelName);
	string getModelName();
	void setRunnableEntitiesVec(vector<RunnableEntityModelica> runnableEntitiesVec);
	vector <RunnableEntityModelica> getRunnableEntitiesVec();
	void setRPortsVec(vector<RPort>  rPortsVec);
	vector<RPort>  getRPortVec();
	void setPPortsVec(vector<PPortModelica> pPortsVec);
	vector<PPortModelica> getPPortVec();
	void setPidsVec(vector<PidModelica> pidsVec);
	vector<PidModelica> getPidsVec();
	void setIrvsVec(vector<IrvModelica> irvsVec);
	vector<IrvModelica> getIrvsVec();
	void setParametersVec(vector<ParameterModelica> parametersVec);
	vector<ParameterModelica> getParametersVec();
	void setDataStoreMemoryVec(vector<DataStoreMemoryModelica> dataStoreMemoryVec);
	vector<DataStoreMemoryModelica> getDataStoreMemoryVec();
	void setFunctionCallerVec(vector<FunctionCallerModelica> functionCallerVec);
	vector<FunctionCallerModelica> getFunctionCallerVec();

	void loadInfo();
	bool generateInitTxt(string filePath);
};