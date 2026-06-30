#pragma once
#include <string>
#include "autosar_signals_class.h"

class Util4SignalsXML {
public:
	Connections * getConnections();
	SignalBean& getSignalInstance();
	vector<ConnectionPrototype*> getSignalConnections();
	void  saveXMLSignalsFile();
	void createDefaultXmlFile(std::string filePath);
private:
};