#include "Util4SignalsXML.h";
#include "Util4ConfigXML.h";
#include <fstream>;
Connections * Util4SignalsXML::getConnections()
{
	return getSignalInstance().getConnections();
}

SignalBean & Util4SignalsXML::getSignalInstance()
{
	SignalBean& signalBean = SignalBean::getInstance();
	Util4ConfigXML util4ConfigXML;
	if (signalBean.getXmlPath().empty()) {
		string xmlSignalPath = util4ConfigXML.getWorkPath() + "\\..\\AR\\temp\\" + util4ConfigXML.getModelicaName() + "_signals.xml";
		signalBean.setXmlPath(xmlSignalPath);
		//如果不存在，就新建_signals.xml文件
		std::ifstream file(xmlSignalPath);
		if (!file) {
			createDefaultXmlFile(xmlSignalPath);
		}
		signalBean.loadFile();
	}
	return signalBean;
}

vector<ConnectionPrototype*> Util4SignalsXML::getSignalConnections()
{
	vector<ConnectionPrototype*> connectionList = vector<ConnectionPrototype*>();
	Connections* connections = getSignalInstance().getConnections();
	for (auto connection : connections->getConnectionPrototypes()) {
		if (connection->getIS_SIGNAL() == "true") {
			connectionList.push_back(connection);
		}
	}
	return connectionList;
}

void Util4SignalsXML::saveXMLSignalsFile()
{
	getSignalInstance().writeFile();
}

void Util4SignalsXML::createDefaultXmlFile(std::string filePath)
{
	std::ofstream file(filePath.c_str());
	const char* longText = u8R"(<?xml version="1.0" encoding="UTF-8"?>
<Signal>
    <Connections>
        <Connection-Prototype lname="" IS-SIGNAL="">
            <Path>
            </Path>
        </Connection-Prototype>
    </Connections>
</Signal>


    )";
	if (file.is_open()) {

		file << longText;
		file.close();
		std::cout << "signalsXML 文件已创建。" << std::endl;
	}
	else {
		std::cerr << "无法创建 signalsXML 文件。" << std::endl;
	}
}

