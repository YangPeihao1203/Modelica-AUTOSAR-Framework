#pragma once
//#include <string>
#include "autosar.h"
#include "UUID.h"
#include "ModelicaBeans.h"


class Util4ConfigXML {
public:
	std::string getSwcComponentName();
	void setAUTOSARQuickStartInfo(std::string nameAttrOfSwcComponent, std::string packageAttrOfComponentXmlOptions, std::string kindAttrOfSwcComponent);
	bool copyFile(std::string source, std::string target);
	std::string getNameXmlConfiguration();
	std::string getWorkPath();
	std::string getARTempPath();
	//std::string getWindowsUserName();
	QString constructPathFromFolder(const QString &filePath);
	bool fileExists(std::string filePath, std::string fileName);
	void createDefaultXmlFile(std::string filePath,std::string swcName);
	std::string getInstallFilePath();
	AUTOSARBean& getAUTOSARInstance();
	SRInterfaces* getSRInterfaces();
	CSInterfaces* getCSInterfaces();
	ReceiverPorts* getReceiverPorts();
	ClientPorts* getClientPorts();
	//SenderReceiverInterface* getSRInterfacesByID(string id);
	SenderPorts* getSenderPorts();
	Runnables* getRunnables();
	string getUUID4();
	IRVS* getIRVS();
	XMLOptions* getXMLOptions();
	SwAddrMethods* getSwAddrMethods();
	SwcComponent* getSwcComponent();
	string getModelicaName();
	void  saveXMLConfigFile();
	string getRelativePath(string absolutePath,string barrier);
	Functions* getFunctions();
	Inports* getInports();
	Outports* getOutports();
	SignalsStates* getSignalsStates();
	DataTransfers* getDataTransfers();
	ParametersMappings* getParametersMappings();
	DataStores* getDataStores();
	FunctionCallers* getFunctionCallers();
	void constructAccess();
	vector<string> getSplitTokens(string sentence,char split);
	bool directoryExists(const std::string& path);
	bool createDirectory(const std::string& path);
	void createDirectoryIfNotExists(const std::string& path);
	QString getARModelPath(QString pathModel);
	string getTypeTrefValue();

private:
	std::string getLastSegment(const std::string& input, char delimiter);
	std::string replaceString(std::string originalStr, std::string searchString, std::string replaceString);
};