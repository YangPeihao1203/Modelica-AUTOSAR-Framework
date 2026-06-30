#include "Util4ConfigXML.h";
#include <cstdlib>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <fstream>
#include <mw_develop/mw_workbench_core.h>
#include <mw_develop/mw_sim_inst_panel.h>
#include <mw_sdk.h>
#include <dirent.h>
//#include "autosar_configuration_class.h"
#include <QDir>
#include <windows.h>
//#include <windows.h>
//#include <shlobj.h>
#include <codecvt>




#define ClassMgrPtr MwAppPtr->GetClassManager()


bool Util4ConfigXML::directoryExists(const std::string& path) {
	DWORD attrib = GetFileAttributesA(path.c_str());
	return (attrib != INVALID_FILE_ATTRIBUTES && (attrib & FILE_ATTRIBUTE_DIRECTORY));
}

bool Util4ConfigXML::createDirectory(const std::string& path) {
	return CreateDirectoryA(path.c_str(), NULL) || ERROR_ALREADY_EXISTS == GetLastError();
}

void Util4ConfigXML::createDirectoryIfNotExists(const std::string& path) {
	if (!directoryExists(path)) {
		if (createDirectory(path)) {
			std::cout << "Directory created: " << path << std::endl;
		}
		else {
			std::cerr << "Failed to create directory: " << path << std::endl;
		}
	}
	else {
		std::cout << "Directory already exists: " << path << std::endl;
	}
}


std::string Util4ConfigXML::getModelicaName() {
	
	//MwMoGraphicsViewController *mo_controller = MwAppPtr->GetWorkbench()->GetMoGVController();
	//MWint cur_key = mo_controller->GetCurrentClassKey();

	//MWint topClassKey = ClassMgrPtr->GetMoHandler()->GetTopClassInFileByKey(cur_key);

	//带层次的模型名
	//std::string topName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(topClassKey);

	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	std::string topName = modelicaInfo.getFullName();
	//简化的模型名
	std::string lastSegment = this->getLastSegment(topName, '.');
	return lastSegment;
	
}

void Util4ConfigXML::saveXMLConfigFile()
{
	getAUTOSARInstance().writeFile();
}

string Util4ConfigXML::getRelativePath(string absolutePath, string barrier)
{
	int i = 0;
	QString q_fullPath = QString::fromStdString(absolutePath);
	QString q_split = QString::fromStdString(barrier);
	QStringList q_paths_list = q_fullPath.split(".");
	for (QString q_path : q_paths_list) {
		i += 1;
		if (q_path == q_split) {
			QString q_res = q_paths_list.mid(i).join(".");
			return q_res.toStdString();
		}
	}
	return barrier;
}

Functions * Util4ConfigXML::getFunctions()
{
	return getAUTOSARInstance().getCodeMappings().at(0)->getFunctions();//加了.at(0)
}

Inports * Util4ConfigXML::getInports()
{
	return getAUTOSARInstance().getCodeMappings().at(0)->getInports();//加了.at(0)
}

Outports * Util4ConfigXML::getOutports()
{
	return getAUTOSARInstance().getCodeMappings().at(0)->getOutports();
}

SignalsStates * Util4ConfigXML::getSignalsStates()
{
	return getAUTOSARInstance().getCodeMappings().at(0)->getSignalsStates();
}

DataTransfers * Util4ConfigXML::getDataTransfers()
{
	return getAUTOSARInstance().getCodeMappings().at(0)->getDataTransfers();
}

ParametersMappings * Util4ConfigXML::getParametersMappings()
{
	return getAUTOSARInstance().getCodeMappings().at(0)->getParametersMappings();
}

DataStores * Util4ConfigXML::getDataStores()
{
	return getAUTOSARInstance().getCodeMappings().at(0)->getDataStores();
}

FunctionCallers * Util4ConfigXML::getFunctionCallers()
{
	return getAUTOSARInstance().getCodeMappings().at(0)->getFunctionCallers();
}

void Util4ConfigXML::constructAccess()
{
	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	vector<RunnableEntity*> runnableEntities = getRunnables()->getRunnableEntities();
	for (auto runnableEntity : runnableEntities) {
		runnableEntity->setDataReadAccess(nullptr);
		runnableEntity->setDataWriteAccess(nullptr);
		runnableEntity->setReadLocalAccess(nullptr);
		runnableEntity->setWriteLocalAccess(nullptr);
		vector<FunctionPrototype*> functionPrototypes = getFunctions()->getFunctionPrototypes();
		for (auto functionPrototype : functionPrototypes) {
			if (functionPrototype->getSource()->getValue() == "DataDictionary") {
				continue;
			}
			if (runnableEntity->getID() == functionPrototype->getRUNNABLE_ENTITY_REF_ID()) {
				string runnableModelicaXML = functionPrototype->getSource()->getValue();
				vector<RunnableEntityModelica> runnableEntityModelicaVec = modelicaInfo.getRunnableEntitiesVec();
				for (auto runnableEntityModelica : runnableEntityModelicaVec) {
					if (runnableModelicaXML == runnableEntityModelica.getName()) {

						//DataReadAccess
						if (runnableEntityModelica.getRPortsReadVec().size() > 0) {
							DataReadAccess* dataReadAccess = new DataReadAccess();
							runnableEntity->setDataReadAccess(dataReadAccess);
							vector<VariableAccess*> variableAccesses;
							for (auto rPortModelica : runnableEntityModelica.getRPortsReadVec()) {
								string sampleTime = rPortModelica.getPeriod();
								Events* events = runnableEntity->getEvents();
								if (events != nullptr) {
									vector<EventPrototype*>eventPrototypeList=events->getEventPrototypes();
									if (eventPrototypeList.size() > 0) {
										Period* period = new Period();
										period->setValue(sampleTime);
										eventPrototypeList.at(0)->setPeriod(period);
									}
								}
								VariableAccess* variableAccess = new VariableAccess();
								variableAccess->setID(getUUID4());
								PortPrototypeRef* portPrototypeRef = new PortPrototypeRef();
								string idPort;
								string idElement;
								for (auto inportPrototype : getInports()->getInportPrototypes()) {
									if (inportPrototype->getSource()->getValue() == rPortModelica.getName()) {
										idPort = inportPrototype->getRECEIVED_PORT_REF_ID();
										idElement = inportPrototype->getELEMENT_REF_ID();
									}
								}
								portPrototypeRef->setPORT_REF_ID(idPort);
								portPrototypeRef->setELEMENT_REF_ID(idElement);

								variableAccess->setPortPrototypeRef(portPrototypeRef);
								variableAccesses.push_back(variableAccess);
							}
							dataReadAccess->setVariableAccesses(variableAccesses);
						}


						//DataWriteAccess
						if (runnableEntityModelica.getPPortsWriteVec().size() > 0) {
							DataWriteAccess* dataWriteAccess = new DataWriteAccess();
							runnableEntity->setDataWriteAccess(dataWriteAccess);
							vector<VariableAccess*> variableAccesses;
							for (auto pPortModelica : runnableEntityModelica.getPPortsWriteVec()) {
								VariableAccess* variableAccess = new VariableAccess();
								variableAccess->setID(getUUID4());
								PortPrototypeRef* portPrototypeRef = new PortPrototypeRef();
								string idPort;
								string idElement;
								for (auto outportPrototype : getOutports()->getOutportPrototypes()) {
									if (outportPrototype->getSource()->getValue() == pPortModelica.getName()) {
										idPort = outportPrototype->getSENDER_PORT_REF_ID();
										idElement = outportPrototype->getELEMENT_REF_ID();
									}
								}
								portPrototypeRef->setPORT_REF_ID(idPort);
								portPrototypeRef->setELEMENT_REF_ID(idElement);
								variableAccess->setPortPrototypeRef(portPrototypeRef);
								variableAccesses.push_back(variableAccess);

							}
							dataWriteAccess->setVariableAccesses(variableAccesses);
						}

						//ReadLocalAccess
						if (runnableEntityModelica.getIrvsReadVec().size() > 0) {
							ReadLocalAccess* readLocalAccess = new ReadLocalAccess();
							runnableEntity->setReadLocalAccess(readLocalAccess);
							vector<VariableAccess*> variableAccesses;
							for (auto irvReadModelica : runnableEntityModelica.getIrvsReadVec()) {
								VariableAccess* variableAccess = new VariableAccess();
								variableAccess->setID(getUUID4());
								LocalPrototypeRef* localPrototypeRef = new LocalPrototypeRef();
								string id_Ref;
								for (auto dataTransferPrototype : getDataTransfers()->getDataTransferPrototypes()) {
									if (dataTransferPrototype->getSource()->getValue() == irvReadModelica.getName()) {
										id_Ref = dataTransferPrototype->getIRV_REF_ID();
									}
								}
								localPrototypeRef->setLOCAL_REF_ID(id_Ref);
								variableAccess->setLocalPrototypeRef(localPrototypeRef);
								variableAccesses.push_back(variableAccess);
							}
							readLocalAccess->setVariableAccesses(variableAccesses);
						}

						//WriteLocalAccess
						if (runnableEntityModelica.getIrvsWriteVec().size() > 0) {
							WriteLocalAccess* writeLocalAccess = new WriteLocalAccess();
							runnableEntity->setWriteLocalAccess(writeLocalAccess);
							vector<VariableAccess*> variableAccesses;
							for (auto irvWriteModelica : runnableEntityModelica.getIrvsWriteVec()) {
								VariableAccess* variableAccess = new VariableAccess();
								variableAccess->setID(getUUID4());
								LocalPrototypeRef* localPrototypeRef = new LocalPrototypeRef();
								string id_Ref;
								for (auto dataTransferPrototype : getDataTransfers()->getDataTransferPrototypes()) {
									if (dataTransferPrototype->getSource()->getValue() == irvWriteModelica.getName()) {
										id_Ref = dataTransferPrototype->getIRV_REF_ID();
									}
								}
								localPrototypeRef->setLOCAL_REF_ID(id_Ref);
								variableAccess->setLocalPrototypeRef(localPrototypeRef);
								variableAccesses.push_back(variableAccess);
							}
							writeLocalAccess->setVariableAccesses(variableAccesses);
						}
					}
				}

			}
		}




	}


	//for (auto runnableEntity : runnableEntities) {


	//}
}

vector<string> Util4ConfigXML::getSplitTokens(string sentence, char split)
{
	std::string inputString = sentence;
	std::vector<std::string> tokens;
	std::istringstream iss(inputString);
	std::string token;

	// 预分配足够的内存空间
	tokens.reserve(30);  // 假设最多有10个分割后的字符串

	// 使用 '/' 作为分隔符进行分割
	while (std::getline(iss, token, split)) {
		if (!token.empty()) {
			tokens.push_back(token);
		}
	}
	return tokens;
}

QString Util4ConfigXML::getARModelPath(QString pathModel)
{
	MWint topKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(pathModel.toStdString());
	std::string fullName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(topKey);
	std::vector<MWint> vec_keys;
	ClassMgrPtr->GetMoHandler()->GetNestedClassKeys(topKey,vec_keys);
	if (vec_keys.size() < 1) return pathModel;
	for(MWint key : vec_keys)
	{
		std::string comFullName= ClassMgrPtr->GetMoHandler()->GetFullnameProp(key);
		MWint topKeySub= ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(comFullName);
		std::string comName = ClassMgrPtr->GetMoHandler()->GetNameProp(key);
		std::vector<MWint> vec_nested_keys;
		ClassMgrPtr->GetMoHandler()->GetNestedCompKeys(key, vec_nested_keys);
		std::list<std::string> nameList;
		//nameList.push_back(comName);
		for  (MWint nested_key : vec_nested_keys)
		{
			string nested_com_name= ClassMgrPtr->GetMoHandler()->GetNameProp(nested_key);
			nameList.push_back(nested_com_name);
			MWint nested_com_type_key;  //求得类型key
			MWint nested_com_key = ClassMgrPtr->GetMoHandler()->LookupCompAndRegTypeEx(topKeySub, nameList,&nested_com_type_key);
			std::string className = ClassMgrPtr->GetMoHandler()->GetNameProp(nested_com_type_key); //获得类型名
			//todo 判断该类型是否有。。。
			nameList.pop_back();
			bool flag = (className.find("PPORT") != std::string::npos) ||
				(className.find("RPORT") != std::string::npos) ||
				(className.find("IRV") != std::string::npos) ||
				(className.find("RunnableEntity") != std::string::npos);
			if (flag) {
				return QString::fromStdString(comFullName);
			}

		}
	}
	return pathModel;
}

string Util4ConfigXML::getTypeTrefValue()
{
	string datatypePackage = getAUTOSARInstance().getAUTOSARDictionary().at(0)->getXMLOptions()->getPackagePaths()->getDATATYPE_PACKAGE();
	string implementationValue = getAUTOSARInstance().getImplementationValue();

	return string(datatypePackage+"/"+ implementationValue);
}

std::string Util4ConfigXML::getSwcComponentName() {

	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getNAME();
}

void Util4ConfigXML::setAUTOSARQuickStartInfo(std::string nameAttrOfSwcComponent, std::string  packageAttrOfComponentXmlOptions, std::string kindAttrOfSwcComponent)
{
	
	//AUTOSAR* autosar = new AUTOSAR();
	AUTOSARBean& autosarBean = AUTOSARBean::getInstance();
	string xmlPath = this->getWorkPath() + "\\" + this->getNameXmlConfiguration();
	autosarBean.setXmlPath(xmlPath);
	autosarBean.loadFile();
	SwcComponent* swcComponent= autosarBean.getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent();
	swcComponent->setNAME(nameAttrOfSwcComponent);
	swcComponent->setKIND(kindAttrOfSwcComponent);
	
	string oldPackage = swcComponent->getComponentXMLOptions()->getPackage();
	swcComponent->getComponentXMLOptions()->setPackage(packageAttrOfComponentXmlOptions);
	string internalBehaviorQualifiedName = swcComponent->getComponentXMLOptions()->getIntervalBehaviorQualifiedName();
	swcComponent->getComponentXMLOptions()->setIntervalBehaviorQualifiedName(this->replaceString(internalBehaviorQualifiedName, oldPackage, packageAttrOfComponentXmlOptions));
	string implementationQualifiedName = swcComponent->getComponentXMLOptions()->getImplementationQualifiedName();
	swcComponent->getComponentXMLOptions()->setImplementationQualifiedName(this->replaceString(implementationQualifiedName, oldPackage, packageAttrOfComponentXmlOptions));
	//autosarBean->writeFile(xmlPath);
	autosarBean.writeFile();
	
}

bool Util4ConfigXML::copyFile(std::string source, std::string target)
{
	std::ifstream  src(source, std::ios::binary);
	std::ofstream  dst(target, std::ios::binary);
	dst << src.rdbuf();
	return true;
}

std::string Util4ConfigXML::getNameXmlConfiguration()
{
	return this->getModelicaName() + "_configuration.xml";
}

std::string Util4ConfigXML::getWorkPath()
{
	// 使用系统命令获取当前工作目录
	FILE* pipe = _popen("cd", "r");
	if (!pipe) {
		return "Error";
	}

	char buffer[128];
	std::string result = "";
	while (!feof(pipe)) {
		if (fgets(buffer, 128, pipe) != nullptr) {
			result += buffer;
		}
	}
	_pclose(pipe);
	// 删除换行符
	result.erase(result.find_last_not_of("\n") + 1);
	return result;
}


std::string Util4ConfigXML::getARTempPath()
{
	string workPath = getWorkPath();
	return workPath + "/../AR/temp";
}


QString Util4ConfigXML::constructPathFromFolder(const QString & filePath)
{
	QFileInfo fileInfo(filePath);

	// 检查文件是否存在
	if (!fileInfo.exists()) {
		qDebug() << "Error: File does not exist";
		return QString();  // 返回空字符串表示错误
	}

	// 获取文件名（不包含扩展名）
	QString fileName = fileInfo.fileName().split(".")[0];

	// 初始化结果路径为文件名
	QString result = fileName;

	// 获取文件所在目录
	QDir fileDir = fileInfo.dir();

	// 在Examples目录中查找package.mo文件，如果存在，则在结果路径中添加Examples前缀
	while (fileDir.exists()) {
		// 获取当前目录名（不包含扩展名）
		QString currentFolderName = fileDir.dirName().split(".")[0];

		// 在当前目录中查找package.mo文件
		if (fileDir.exists("package.mo")) {
			result.prepend(currentFolderName + ".");
			fileDir.cdUp();
		}
		else {
			break;
		}
	}

	return result;
}

bool Util4ConfigXML::fileExists(std::string filePath, std::string fileName)
{
	const char* filename = fileName.c_str();
	const char* filepath = filePath.c_str();
	DIR* dir = opendir(filepath);
	if (dir == nullptr) {
		return false;
	}
	struct dirent* entry;
	while ((entry = readdir(dir)) != nullptr) {
		if (entry->d_type == DT_REG && std::strcmp(entry->d_name, filename) == 0) {
			closedir(dir);
			return true;
		}
	}
	closedir(dir);
	return false;
}



std::string Util4ConfigXML::getLastSegment(const std::string & input, char delimiter)
{
	size_t lastDelimiterPos = input.find_last_of(delimiter);
	if (lastDelimiterPos != std::string::npos) {
		return input.substr(lastDelimiterPos + 1);
	}
	else return input; // 如果没有找到分隔符，返回整个字符串
}

std::string Util4ConfigXML::replaceString(std::string originalStr, std::string searchString, std::string replaceString)
{

	size_t pos = originalStr.find(searchString);
	if (pos != std::string::npos) {
		originalStr.replace(pos, searchString.length(), replaceString);
	}
	return originalStr;
}


void Util4ConfigXML::createDefaultXmlFile(std::string filePath, std::string swcName)
{
	std::ofstream file(filePath.c_str());

	std::string longText = u8R"(<?xml version="1.0" encoding="UTF-8"?>
<!--
wumbuk2024v自定义AUTOSAR配置元素信息，包含
1. AUTOSAR 定义信息
2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
--><AUTOSAR xmlns="http://autosar_configuration.wumbuk" xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xsi:schemaLocation="http://autosar_configuration.wumbuk/r4/v1 autosar_configuration_4-3-1.xsd">
    <AUTOSAR-Dictionary ID="$ADID" MODEL-NAME="$MNNAME">
        <AtomicComponents>
            <SwcComponent ID="$SCID" NAME="$SwcName_" KIND="Application" EXPORT-XML-FILE="$ModelName_component.arxml">
                <Component-XML-Options Internal-Behavior-Qualified-Name="/Components/InternalBehaviors/test_IB" Implementation-Qualified-Name="/Components/SwcImplementations/test_IB" Package="/Components"/>
                <Ports>
                    <ReceiverPorts>
                    </ReceiverPorts>
                    <SenderPorts>
                    </SenderPorts>
                    <SenderReceiverPorts/>
                    <ModelReceiverPorts/>
                    <ModelSenderPorts/>
                    <ClientPorts/>
                    <ServerPorts/>
                    <NvReceiverPorts/>
                    <NvSenderPorts/>
                    <NvSenderReceiverPorts/>
                    <ParameterReceiverPorts/>
                    <TriggerReceiverPorts/>
                </Ports>
                <Runnables>

                </Runnables>
                <IRV>
                    <IRVS>

                    </IRVS>
                </IRV>
                <Parameters/>
            </SwcComponent>
        </AtomicComponents>
        <Interfaces>
            <S-R-Interfaces>
            </S-R-Interfaces>
            <M-S-Interfaces/>
            <NV-Interface/>
            <C-S-Interface/>
            <Parameter-Interface/>
            <Trigger-Interface/>
        </Interfaces>
        <Methods>
            <CompuMethods/>
            <SwAddrMethods>
            </SwAddrMethods>
        </Methods>
        <XML-Options>
            <View-And-Edit-Options XML-OPTIONS-SOURCE="Inlined in this model"/>
            <Packaging-Options EXPORTED-XML-FILE-PACKAGING="Modular"/>
            <Package-Paths DATATYPE-PACKAGE="/DataTypes" INTERFACE-PACKAGE="/Interfaces"/>
            <Additional-Packages APPLICATION-DATATYPE-PACKAGE="" SWBASETYPE-PACKAGE="/DataTypes/SwBaseTypes" DATATYPE-MAPPINGSET-PACKAGE="" CONSTANT-SPECIFICATION-PACKAGE="/DataTypes/Constants" PYSICAL-DATACONSTRAINT-PACKAGE="/DataTypes/ApplDataTypes/DataConstrs" SYSTEM-CONSTANT-PACAKGE="/DataTypes/SystemConstants" SWADDRESS-METHOD-PACKAGE="/DataTypes/SwAddrMethods" MODE-DECLARATION-GROUP-PACKAGE="" COMPU-METHOD-PACAKGE="" UNIT-PACKAGE="/DataTypes/Units" SWRECORDLAYOUT-PACKAGE="" INTERNAL-DATACONSTRAINT-PACKAGE=""/>
            <Additional-Options IMPLEMENTATION-DATATYPE-REFERENCE="Allowed" SWCALIBRATIONACCESS-DEFAULT-VALUE="ReadWrite" COMPUMETHOD-DIRECTION="InternalToPhys" INTERNAL-DATACONSTRAINS-EXPORT="false"/>
        </XML-Options>
    </AUTOSAR-Dictionary>
    <CODE-Mapping ID="$CMID" AUTOSAR-DICTIONARY-REF-ID="$ADRIID" InternalDataPackaging="PrivateStructure">
        <Functions>

        </Functions>
        <Inports>

        </Inports>
        <Outports>

        </Outports>
        <Parameters-Mappings>
		</Parameters-Mappings>
        <Data-Stores>
		</Data-Stores>
        <Signals-States>
            <Signals/>
            <States>

            </States>
        </Signals-States>
        <Data-Transfers>

        </Data-Transfers>
        <Function-Callers/>
    </CODE-Mapping>
    <UnModify>
        <IMPLEMENTATION-DATA-TYPE UUID="46d9e203-015e-4fac-8a9d-ec0b998f9961">
            <SHORT-NAME>Double</SHORT-NAME>
            <CATEGORY>VALUE</CATEGORY>
            <SW-DATA-DEF-PROPS>
                <SW-DATA-DEF-PROPS-VARIANTS>
                    <SW-DATA-DEF-PROPS-CONDITIONAL>
                        <BASE-TYPE-REF DEST="SW-BASE-TYPE">/DataTypes/SwBaseTypes/float64</BASE-TYPE-REF>
                    </SW-DATA-DEF-PROPS-CONDITIONAL>
                </SW-DATA-DEF-PROPS-VARIANTS>
            </SW-DATA-DEF-PROPS>
        </IMPLEMENTATION-DATA-TYPE>
        <SW-BASE-TYPE UUID="41f2a6d8-5d25-4d09-acb9-325f00c20b06">
            <SHORT-NAME>float64</SHORT-NAME>
            <CATEGORY>FIXED_LENGTH</CATEGORY>
            <BASE-TYPE-SIZE>64</BASE-TYPE-SIZE>
            <BASE-TYPE-ENCODING>IEEE754</BASE-TYPE-ENCODING>
            <NATIVE-DECLARATION>float64</NATIVE-DECLARATION>
        </SW-BASE-TYPE>
        <CONSTANT-SPECIFICATION UUID="34e0d5e9-e53a-57d0-0ddf-6294ff4da42e">
            <SHORT-NAME>DefaultInitValue_Double</SHORT-NAME>
            <VALUE-SPEC>
                <NUMERICAL-VALUE-SPECIFICATION>
                    <SHORT-LABEL>DefaultInitValue_Double</SHORT-LABEL>
                    <VALUE>0</VALUE>
                </NUMERICAL-VALUE-SPECIFICATION>
            </VALUE-SPEC>
        </CONSTANT-SPECIFICATION>
        <CONSTANT-SPECIFICATION UUID="0a7c964c-db7a-529f-b836-1261c80143fd">
            <SHORT-NAME>DefaultInitValu_036fab392deee624</SHORT-NAME>
            <VALUE-SPEC>
                <ARRAY-VALUE-SPECIFICATION>
                    <SHORT-LABEL>DefaultInitValu_036fab392deee624</SHORT-LABEL>
                    <ELEMENTS>
                        <CONSTANT-REFERENCE>
                            <SHORT-LABEL>DefaultInitValu_d172891e92bde674</SHORT-LABEL>
                            <CONSTANT-REF DEST="CONSTANT-SPECIFICATION">/pkg/dt/Ground/DefaultInitValue_Double</CONSTANT-REF>
                        </CONSTANT-REFERENCE>
                        <CONSTANT-REFERENCE>
                            <SHORT-LABEL>DefaultInitValu_2d898f9704c2f030</SHORT-LABEL>
                            <CONSTANT-REF DEST="CONSTANT-SPECIFICATION">/pkg/dt/Ground/DefaultInitValue_Double</CONSTANT-REF>
                        </CONSTANT-REFERENCE>
                    </ELEMENTS>
                </ARRAY-VALUE-SPECIFICATION>
            </VALUE-SPEC>
        </CONSTANT-SPECIFICATION>
    </UnModify>
</AUTOSAR>)";

	// 替换变量1
	std::string placeholder = "$ADID";
	size_t pos = longText.find(placeholder);
	std::string adid = getUUID4();
	while (pos != std::string::npos) {
		longText.replace(pos, placeholder.length(), adid);
		pos = longText.find(placeholder, pos + adid.length());
	}
	
	// 替换变量2
	std::string placeholder2 = "$MNNAME";
	size_t pos2 = longText.find(placeholder2);
	std::string mnname = getModelicaName();
	while (pos2 != std::string::npos) {
		longText.replace(pos2, placeholder2.length(), mnname);
		pos2 = longText.find(placeholder2, pos2 + mnname.length());
	}
	// 替换变量3
	std::string placeholder3 = "$SCID";
	size_t pos3 = longText.find(placeholder3);
	std::string scid = getUUID4();
	while (pos3 != std::string::npos) {
		longText.replace(pos3, placeholder3.length(), scid);
		pos3 = longText.find(placeholder3, pos3 + scid.length());
	}
	// 替换变量4
	std::string placeholder4 = "$CMID";
	size_t pos4 = longText.find(placeholder4);
	std::string cmid = getUUID4();
	while (pos4 != std::string::npos) {
		longText.replace(pos4, placeholder4.length(), cmid);
		pos4 = longText.find(placeholder4, pos4 + cmid.length());
	}
	// 替换变量5
	std::string placeholder5 = "$ADRIID";
	size_t pos5 = longText.find(placeholder5);
	
	while (pos5 != std::string::npos) {
		longText.replace(pos5, placeholder5.length(), adid);
		pos5 = longText.find(placeholder5, pos5 + adid.length());
	}
	// 替换变量6
	std::string placeholder6 = "$SwcName_";
	size_t pos6 = longText.find(placeholder6);

	while (pos6 != std::string::npos) {
		longText.replace(pos6, placeholder6.length(), swcName);
		pos6 = longText.find(placeholder6, pos6 + swcName.length());
	}



	// 将修改后的内容写入文件
	file << longText;
}

std::string Util4ConfigXML::getInstallFilePath()
{
	wchar_t exePath[MAX_PATH];
	if (GetModuleFileName(NULL, exePath, sizeof(exePath)) == 0) {
		std::cerr << "获取执行文件路径失败" << std::endl;
		return "//";
	}

	// 将wchar_t数组转换为char数组
	char exePathChar[MAX_PATH];
	if (wcstombs(exePathChar, exePath, sizeof(exePathChar)) == -1) {
		std::cerr << "转换为char数组失败" << std::endl;
		return "//";
	}

	// 提取目录部分
	std::string exeDir = exePathChar;
	size_t lastSlashPos = exeDir.find_last_of("\\/");
	if (lastSlashPos != std::string::npos) {
		exeDir = exeDir.substr(0, lastSlashPos);
	}


	std::cout << "执行文件所在目录: " << exeDir << std::endl;
	return exeDir;
}

AUTOSARBean& Util4ConfigXML::getAUTOSARInstance()
{
	AUTOSARBean& autosarBean = AUTOSARBean::getInstance();
	if (autosarBean.getXmlPath().empty()) {
		string xmlConfigPath = getWorkPath() + "/" + getNameXmlConfiguration();
		autosarBean.setXmlPath(xmlConfigPath);
		autosarBean.loadFile();
	}
	return autosarBean;
}

SRInterfaces* Util4ConfigXML::getSRInterfaces()
{
	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getInterfaces()->getSRInterfaces();
}

CSInterfaces * Util4ConfigXML::getCSInterfaces()
{

	CSInterfaces* cSInterface=getAUTOSARInstance().getAUTOSARDictionary().at(0)->getInterfaces()->getCSInterfaces();
	if (cSInterface == nullptr) {
		CSInterfaces* cSInterface_new = new CSInterfaces();
		getAUTOSARInstance().getAUTOSARDictionary().at(0)->getInterfaces()->setCSInterfaces(cSInterface_new);
		return cSInterface_new;
	}
	return cSInterface;
}

ReceiverPorts * Util4ConfigXML::getReceiverPorts()
{
	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getReceiverPorts();
}

ClientPorts * Util4ConfigXML::getClientPorts()
{
	ClientPorts* clientPorts = getAUTOSARInstance().getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getClientPorts();

	if (clientPorts == nullptr) {
		ClientPorts* clientPorts = new ClientPorts();
		getAUTOSARInstance().getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->setClientPorts(clientPorts);
		return clientPorts;
	}
	return clientPorts;
}

SenderPorts * Util4ConfigXML::getSenderPorts()
{
	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getSenderPorts();
}

Runnables * Util4ConfigXML::getRunnables()
{
	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getRunnables();
}

string Util4ConfigXML::getUUID4()
{
	UUIDUtils uuidUtils;
	return string(uuidUtils.GenerateUUID());
}

IRVS * Util4ConfigXML::getIRVS()
{
	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getIRV()->getIRVS();
}

XMLOptions * Util4ConfigXML::getXMLOptions()
{
	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getXMLOptions();
}

SwAddrMethods * Util4ConfigXML::getSwAddrMethods()
{
	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getMethods()->getSwAddrMethods();
}

SwcComponent * Util4ConfigXML::getSwcComponent()
{
	return getAUTOSARInstance().getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent();
}

/*
SenderReceiverInterface*  Util4ConfigXML::getSRInterfacesByID(string id)
{
	list<SenderReceiverInterface*> senderReceiverInterfaces = getSRInterfaces()->getSenderReceiverInterfaces();
	for (auto senderReceiverInterface : senderReceiverInterfaces) {
		if (senderReceiverInterface->getID() == id) {
			return senderReceiverInterface;
		}
	}

	return nullptr;
}
*/



