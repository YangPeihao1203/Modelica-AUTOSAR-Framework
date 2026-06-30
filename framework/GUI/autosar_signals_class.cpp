#include "autosar_signals_class.h"
#include"ModelicaBeans.h"
vector<ConnectionPrototype*> Connections::getConnectionPrototypes()
{
	return this->connectionPrototypes;
}

void Connections::setConnectionPrototypes(vector<ConnectionPrototype*> connectionPrototypes)
{
	this->connectionPrototypes = connectionPrototypes;
}

void Connections::loadFromXmlElement(XMLElement * xMLElement)
{
	XMLElement* connectionPrototypeXml = xMLElement->FirstChildElement("Connection-Prototype");
	vector<ConnectionPrototype*> connectionPrototypeVector;
	while (connectionPrototypeXml) {
		ConnectionPrototype* connectionPrototype = new ConnectionPrototype();
		connectionPrototype->loadFromXmlElement(connectionPrototypeXml);
		connectionPrototypeVector.push_back(connectionPrototype);
		connectionPrototypeXml = connectionPrototypeXml->NextSiblingElement("Connection-Prototype");
	}
	this->setConnectionPrototypes(connectionPrototypeVector);
}

XMLElement * Connections::loadToXmlElement(XMLElement * xMLElement)
{
	for (auto connectionPrototype : this->getConnectionPrototypes()) {
		XMLElement* connectionPrototypeXml = xMLElement->InsertNewChildElement("Connection-Prototype");
		connectionPrototype->loadToXmlElement(connectionPrototypeXml);
	}
	return xMLElement;
}



void ConnectionPrototype::setLName(string lname)
{
	this->lname = lname;
}

string ConnectionPrototype::getLName()
{
	return this->lname;
}

void ConnectionPrototype::setPath(Path * path)
{
	this->path = path;
}

Path *  ConnectionPrototype::getPath()
{
	return this->path;
}

void ConnectionPrototype::setIS_SIGNAL(string IS_SIGNAL)
{
	NotificationData data;
	data.label = Label::ConnectionPrototypeLabel;
	this->IS_SIGNAL = IS_SIGNAL;
	notifyObservers(data);
}

string ConnectionPrototype::getIS_SIGNAL()
{
	return this->IS_SIGNAL;
}

void ConnectionPrototype::loadFromXmlElement(XMLElement * xMLElement)
{
	this->setLName(xMLElement->FindAttribute("lname")->Value());
	this->setIS_SIGNAL(xMLElement->FindAttribute("IS-SIGNAL")->Value());
	XMLElement* pathXml = xMLElement->FirstChildElement("Path");
	if (pathXml) {
		Path* path = new Path();
		this->setPath(path);
		path->loadFromXmlElement(pathXml);
	}
}

XMLElement * ConnectionPrototype::loadToXmlElement(XMLElement * xMLElement)
{
	xMLElement->SetAttribute("lname", this->getLName().c_str());
	xMLElement->SetAttribute("IS-SIGNAL", this->getIS_SIGNAL().c_str());
	XMLElement* pathXml = xMLElement->InsertNewChildElement("Path");
	this->getPath()->loadToXmlElement(pathXml);
	return xMLElement;
}

void SignalBean::setConnections(Connections * connections)
{
	this->connections = connections;
}

Connections * SignalBean::getConnections()
{
	return this->connections;
}

void SignalBean::loadFromXmlElement(XMLElement * xMLElement)
{
	XMLElement* connectionsXml = xMLElement->FirstChildElement("Connections");
	if (connectionsXml) {
		Connections* connections = new Connections();
		this->setConnections(connections);
		connections->loadFromXmlElement(connectionsXml);
	}
}

XMLElement * SignalBean::loadToXmlElement(XMLElement * xMLElement)
{
	XMLElement* connectionsXml = xMLElement->InsertNewChildElement("Connections");
	this->getConnections()->loadToXmlElement(connectionsXml);
	return xMLElement;
}

void SignalBean::setXmlPath(string xmlPath)
{
	this->xmlPath = xmlPath;
}

string SignalBean::getXmlPath()
{
	return string(this->xmlPath);
}

void SignalBean::setHasModefied(bool hasModelifed)
{
	hasModefied = hasModefied;
}

bool SignalBean::getHasModefied()
{
	return this->hasModefied;
}

bool SignalBean::loadFile()
{
	XMLDocument doc;
	string filename_str = getXmlPath();
	const char *filename = filename_str.c_str();
	doc.LoadFile(filename);

	XMLElement* signalXml = doc.FirstChildElement("Signal");
	if (signalXml) {
		this->loadFromXmlElement(signalXml);
	}
	return true;
}

bool SignalBean::writeFile()
{
	XMLDocument doc;
	string filename_str = getXmlPath();
	const char *filename = filename_str.c_str();
	doc.LoadFile(filename);

	FILE *fp = nullptr;
	errno_t err = fopen_s(&fp, filename, "wt+");//

	XMLPrinter printer(fp);
	XMLElement* signalXml = doc.FirstChildElement("Signal");
	signalXml->DeleteChildren();
	this->loadToXmlElement(signalXml);

	doc.Print(&printer);
	fclose(fp);
	return true;
}
