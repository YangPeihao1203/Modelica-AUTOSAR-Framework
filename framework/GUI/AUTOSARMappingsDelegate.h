#pragma once

#include <QStyledItemDelegate>
#include<QComboBox>
#include "Util4ConfigXML.h"
#include "AUTOSARMappingModel.h"

class FunctionsMappingsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	FunctionsMappingsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};


class InportsMappingsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	InportsMappingsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};

class OutportsMappingsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	OutportsMappingsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};





class FunctionCallersMappingsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	FunctionCallersMappingsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};


class SignalsStatesMappingsPageComboBoxDelegate : public QStyledItemDelegate {
	Q_OBJECT
public:
	SignalsStatesMappingsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}


	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};

class DataTranfersMappingsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	DataTranfersMappingsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};


class ParametersMappingsPageComboBoxDelegate : public QStyledItemDelegate {
	Q_OBJECT
public:
	ParametersMappingsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}


	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};

class DataStoresMappingsPageComboBoxDelegate : public QStyledItemDelegate {
	Q_OBJECT
public:
	DataStoresMappingsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}


	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};



//ÐÂ¼ÓConnectionsPageComboBoxDelegate
class ConnectionsPageComboBoxDelegate : public QStyledItemDelegate {
	Q_OBJECT
public:
	ConnectionsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};
