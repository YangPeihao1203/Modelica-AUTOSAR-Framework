#pragma once

#include <QAbstractTableModel>
#include"Util4ConfigXML.h"
#include "autosar.h"
#include "TreeItem.h"
class ReceiverPortsModel :public QAbstractTableModel {
	Q_OBJECT
public:
		ReceiverPortsModel(QObject *parent = nullptr);


		virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

		virtual Qt::ItemFlags flags(const QModelIndex &index) const;


		QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

		virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



		virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


		virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


		virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

		virtual QModelIndex parent(const QModelIndex &index);



		virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


		virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

		virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	ReceiverPorts* receiverPorts;
	//std::list<ReceiverPortPrototype*>::iterator it;
	

public slots:
	//void removeLastRow();


		
};


//ClientPortsModel

class ClientPortsModel :public QAbstractTableModel {
	Q_OBJECT
public:
	ClientPortsModel(QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	ClientPorts* clientPorts;
	//std::list<ReceiverPortPrototype*>::iterator it;


public slots:
	//void removeLastRow();



};




class SenderPortsModel :public QAbstractTableModel {
	Q_OBJECT
public:
	SenderPortsModel(QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	SenderPorts* senderPorts;
	//std::list<ReceiverPortPrototype*>::iterator it;


public slots:
	//void removeLastRow();



};

class RunnableEntityModel :public QAbstractTableModel {
	Q_OBJECT
public:
	RunnableEntityModel(QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	Runnables* runnables;
	//std::list<ReceiverPortPrototype*>::iterator it;


public slots:
	//void removeLastRow();



};


class IRVModel :public QAbstractTableModel {
	Q_OBJECT
public:
	IRVModel(QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index) ;



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	IRVS* irvs;
	//std::list<ReceiverPortPrototype*>::iterator it;


public slots:




};



class SRInterfacesModel :public QAbstractTableModel {
	Q_OBJECT
public:
	SRInterfacesModel(QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	SRInterfaces* srInterfaces;

public slots:


};


class CSInterfacesModel :public QAbstractTableModel {
	Q_OBJECT
public:
	CSInterfacesModel(QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	CSInterfaces* csInterfaces;

public slots:


};


class DataElementsModel :public QAbstractTableModel {
	Q_OBJECT
public:
	DataElementsModel(DataElements* dataElements ,QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	DataElements* dataElements;
	//std::list<ReceiverPortPrototype*>::iterator it;
	//SenderReceiverInterface* srInterface;


public slots:

};





class ArgumentsModel :public QAbstractTableModel {
	Q_OBJECT
public:
	ArgumentsModel(Arguments* arguments, QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	Arguments* arguments;
	//std::list<ReceiverPortPrototype*>::iterator it;
	//SenderReceiverInterface* srInterface;


public slots:

};












class OperationsModel :public QAbstractTableModel {
	Q_OBJECT
public:
	OperationsModel(Operations* operations, QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	Operations* operations;
	//std::list<ReceiverPortPrototype*>::iterator it;
	//SenderReceiverInterface* srInterface;


public slots:

};




class SwAddrMethodsModel :public QAbstractTableModel {
	Q_OBJECT
public:
	SwAddrMethodsModel(QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	SwAddrMethods* swAddrMethods;
	//std::list<ReceiverPortPrototype*>::iterator it;


public slots:




};



class AtomicComponentsModel :public QAbstractTableModel {
	Q_OBJECT
public:
	AtomicComponentsModel(QObject *parent = nullptr);


	virtual int columnCount(const QModelIndex &parent = QModelIndex()) const;

	virtual Qt::ItemFlags flags(const QModelIndex &index) const;


	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const;

	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);



	virtual int rowCount(const QModelIndex &parent = QModelIndex()) const;


	virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const;


	virtual QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex());

	virtual QModelIndex parent(const QModelIndex &index);



	virtual bool insertColumns(int column, int count, const QModelIndex &parent = QModelIndex());


	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());

	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());


private:
	SwcComponent* swcComponent;



public slots:




};


class PathTreeItem:public TreeItem {
public:
	PathTreeItem(const QVector<QVariant>&data, PathTreeItem *parent=nullptr);
	
	void addPathConfigurationElement(PathConfiguration* pathConfiguration);
	set<PathConfiguration*> getPathConfigurationSet();
	void setPathConfigurationSet(set<PathConfiguration*> pathConfigurationSet) {
		this->pathConfigurationSet = pathConfigurationSet;
	}
	QString getAbsolutePath();
	//void setName(string name);
	//string getName();
private:
	//string name;
	set<PathConfiguration*> pathConfigurationSet;
};

class AUTOSARPackageModel : public QAbstractItemModel,public Observer {
	Q_OBJECT

public:
	
	static AUTOSARPackageModel *getInstance(QObject *parent = nullptr);
	~AUTOSARPackageModel();

	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
	virtual Qt::ItemFlags flags(const QModelIndex &index) const;
	QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex parent(const QModelIndex &index) const override;
	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);
	int rowCount(const QModelIndex &parent = QModelIndex()) const override;
	int columnCount(const QModelIndex &parent = QModelIndex()) const override;
	void setIcons(const QVariant &value, TreeItem* item);
	PathTreeItem *getItem(const QModelIndex &index) const;
	virtual bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());
	virtual bool removeRows(int row, int count, const QModelIndex &parent = QModelIndex());
	void transferPackagePath(string oldPath,string newPath, PathConfiguration* pathConfiguration);
	void update(const NotificationData& data);


private:
	explicit AUTOSARPackageModel(QObject *parent = nullptr);
	void setupModelData();
	
	void handleConfigurationPaths(PathTreeItem *treeItem,PathConfiguration *pathconfiguration);
	void handleRecursivePaths(PathTreeItem* treeItem,PathConfiguration* pathConfiguration,vector<string> parts);
	void removeItemFromMapRecursive(PathTreeItem* item);
	void addItem2MapRecursive(PathTreeItem* item);
	void removePathConfigurationFromTreeItemRecursive(PathTreeItem * item,PathConfiguration* pathConfiguration=nullptr);

	static AUTOSARPackageModel *instance;

	// Disable copy constructor and assignment operator
	AUTOSARPackageModel(const AUTOSARPackageModel &) = delete;
	AUTOSARPackageModel &operator=(const AUTOSARPackageModel &) = delete;

	PathTreeItem *rootItem;
	QVector<QString> headers;
	//DataStores* dataStores;
	map<string, PathTreeItem*> name2PathTreeItemMap;


};