#pragma once
#include <QAbstractTableModel>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QVariant>
#include <QVector>
#include"Util4ConfigXML.h"
#include"ModelicaBeans.h"
#include "autosar.h"
#include"TreeItem.h"
#include "Util4SignalsXML.h"
#include "autosar_signals_class.h"

class FunctionsMappingModel :public QAbstractTableModel {
	Q_OBJECT
public:
	FunctionsMappingModel(QObject *parent = nullptr);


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
	Functions* functions;



public slots:




};



class InportsMappingModel :public QAbstractTableModel {
	Q_OBJECT
public:
	InportsMappingModel(QObject *parent = nullptr);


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
	Inports* inports;

public slots:

};



class OutportsMappingModel :public QAbstractTableModel {
	Q_OBJECT
public:
	OutportsMappingModel(QObject *parent = nullptr);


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
	Outports* outports;

public slots:

};

/*
class SignalsStatesMappingModel :public QStandardItemModel {
	Q_OBJECT
public:
	SignalsStatesMappingModel(QObject *parent = nullptr);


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
	SignalsStates* signalsStates;

public slots:

private:
	void setupTable(QStandardItem *parentItem);
	bool isSignalTable(const QModelIndex &index) const;
	bool isStateTable(const QModelIndex &index) const;
	
	Signals* signalsMapping;
	States* states;
	
};
*/





class SignalsStatesTreeModel : public QAbstractItemModel {
	Q_OBJECT

public:
	explicit SignalsStatesTreeModel(const QVector<QString> &headers, QObject *parent = nullptr);
	~SignalsStatesTreeModel();

	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
	virtual Qt::ItemFlags flags(const QModelIndex &index) const;
	QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex parent(const QModelIndex &index) const override;
	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);
	int rowCount(const QModelIndex &parent = QModelIndex()) const override;
	int columnCount(const QModelIndex &parent = QModelIndex()) const override;

private:
	void setupModelData();
	TreeItem *getItem(const QModelIndex &index) const;

	TreeItem *rootItem;
	QVector<QString> headers;
	SignalsStates* signalsStates;
	
};


class DataTransfersMappingModel :public QAbstractTableModel {
	Q_OBJECT
public:
	explicit DataTransfersMappingModel(QObject *parent = nullptr);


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
	DataTransfers* dataTransfers;

public slots:

};


class ParametersTreeModel : public QAbstractItemModel {
	Q_OBJECT

public:
	explicit ParametersTreeModel(const QVector<QString> &headers, QObject *parent = nullptr);
	~ParametersTreeModel();

	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
	virtual Qt::ItemFlags flags(const QModelIndex &index) const;
	QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex parent(const QModelIndex &index) const override;
	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);
	int rowCount(const QModelIndex &parent = QModelIndex()) const override;
	int columnCount(const QModelIndex &parent = QModelIndex()) const override;

private:
	void setupModelData();
	TreeItem *getItem(const QModelIndex &index) const;

	TreeItem *rootItem;
	QVector<QString> headers;
	//SignalsStates* signalsStates;
	ParametersMappings* parametersMappings;
	

};


class DataStoresTreeModel : public QAbstractItemModel {
	Q_OBJECT

public:
	explicit DataStoresTreeModel(const QVector<QString> &headers, QObject *parent = nullptr);
	~DataStoresTreeModel();

	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
	QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
	virtual Qt::ItemFlags flags(const QModelIndex &index) const;
	QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex parent(const QModelIndex &index) const override;
	virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole);
	int rowCount(const QModelIndex &parent = QModelIndex()) const override;
	int columnCount(const QModelIndex &parent = QModelIndex()) const override;

private:
	void setupModelData();
	TreeItem *getItem(const QModelIndex &index) const;

	TreeItem *rootItem;
	QVector<QString> headers;
	DataStores* dataStores;

};


class FunctionCallersModel :public QAbstractTableModel {
	Q_OBJECT
public:
	explicit FunctionCallersModel(QObject *parent = nullptr);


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
	FunctionCallers* functionCallers;

public slots:

};

//ÐÂ¼ÓConnectionsModel
class ConnectionsModel :public QAbstractTableModel {
	Q_OBJECT
public:
	explicit ConnectionsModel(QObject *parent = nullptr);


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
	Connections* connections;

public slots:

};




