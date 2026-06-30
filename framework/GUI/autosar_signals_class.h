#pragma once
//#include<iostream>
//#include<string>
//#include<vector>
//#include<set>
//#include "tinyxml2.h"
//#include <map>
#include "autosar_configuration_class.h"
//using namespace std;
//using namespace tinyxml2;


class ConnectionPrototype :XMLConfiguration, public Subject {
private:
	string lname;
	Path* path;
	string IS_SIGNAL;
public:
	void setLName(string lname);
	string getLName();
	Path* getPath();
	void setPath(Path* path);
	void setIS_SIGNAL(string IS_SIGNAL);
	string getIS_SIGNAL();
	void loadFromXmlElement(XMLElement* xMLElement);
	XMLElement* loadToXmlElement(XMLElement* xMLElement);
};


class Connections :XMLConfiguration {
private:
	vector<ConnectionPrototype*> connectionPrototypes;

public:
	vector<ConnectionPrototype*> getConnectionPrototypes();
	void setConnectionPrototypes(vector<ConnectionPrototype*> connectionPrototypes);
	void loadFromXmlElement(XMLElement* xMLElement);
	XMLElement* loadToXmlElement(XMLElement* xMLElement);
};

class SignalBean {
private:
	Connections* connections;
	string xmlPath;
	SignalBean(){}
	SignalBean(const SignalBean&) = delete;
	SignalBean& operator=(const SignalBean&) = delete;
	bool hasModefied=true;

public:
	void setConnections(Connections* connections);
	Connections* getConnections();
	void loadFromXmlElement(XMLElement* xMLElement);
	XMLElement* loadToXmlElement(XMLElement* xMLElement);
	void setXmlPath(string xmlPath);
	string getXmlPath();
	void setHasModefied(bool hasModelifed);
	bool getHasModefied();


	static SignalBean& getInstance() {
		static SignalBean instance;
		return instance;
	}
	bool loadFile();
	bool writeFile();
};