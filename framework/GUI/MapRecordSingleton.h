#pragma once
#include "Util4ConfigXML.h"

#include <map>
#include <string>

class MapRecordSingleton:public Observer {
public:
	static MapRecordSingleton& getInstance() {
		static MapRecordSingleton instance; // Guaranteed to be destroyed and instantiated on first use.
		return instance;
	}
	void update(const NotificationData& data);

	// Delete copy constructor and assignment operation to ensure singleton
	MapRecordSingleton(MapRecordSingleton const&) = delete;
	void operator=(MapRecordSingleton const&) = delete;

	// Public interface to access the map
	std::map<std::string, std::string>& getID2NameMap() {
		return id2NameMap;
	}
	std::map<std::string, std::string>& getName2IDMap() {
		return name2IdMap;
	}

	std::map<string, string>& getIdPort2idDataElementMap() {
		return idPort2idDataElementMap;
	}
	std::map<string, string>& getIdDataElementMap2idPort() {
		return idDataElementMap2idPortMap;
	}

private:
	// Private constructor
	MapRecordSingleton();

	// The map instance
	std::map<std::string, std::string> id2NameMap;
	std::map<std::string, std::string> name2IdMap;
	std::map<std::string, std::string> idPort2idDataElementMap;
	std::map<std::string, std::string> idDataElementMap2idPortMap;
};
