#pragma once
#include <QStyledItemDelegate>
#include<QComboBox>
#include "Util4ConfigXML.h"
#include <QPainter>
#include <QTreeView>

class ReceiverPortPageComboBoxDelegate : public QStyledItemDelegate {
public:
	ReceiverPortPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

		void setEditorData(QWidget *editor, const QModelIndex &index) const override;


		void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};

class SenderPortPageComboBoxDelegate : public QStyledItemDelegate {
public:
	SenderPortPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};



class ClientPortPageComboBoxDelegate : public QStyledItemDelegate {
public:
	ClientPortPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};


class RunnablePageComboBoxDelegate : public QStyledItemDelegate {
public:
	RunnablePageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};


class IRVPageComboBoxDelegate : public QStyledItemDelegate {
public:
	IRVPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};


class SRInterfacesPageComboBoxDelegate : public QStyledItemDelegate {
public:
	SRInterfacesPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};

class CSInterfacesPageComboBoxDelegate : public QStyledItemDelegate {
public:
	CSInterfacesPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};

class DataElementsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	DataElementsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};

//ArgumentsPageComboBoxDelegate
class ArgumentsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	ArgumentsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};






class SwAddrMethodsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	SwAddrMethodsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};


class AtomicComponentsPageComboBoxDelegate : public QStyledItemDelegate {
public:
	AtomicComponentsPageComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}

	QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};


class AUTOSARPacakgeDelegate : public QStyledItemDelegate {
public:
	AUTOSARPacakgeDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {
	}
	void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override; 
	//QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override;

	//void setEditorData(QWidget *editor, const QModelIndex &index) const override;


	//void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;

private:

};