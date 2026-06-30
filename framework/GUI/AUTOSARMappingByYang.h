#pragma once
#include "ui_MappingsSWComponent.h"

#include <QDialog>
#include<QWidget>
#include<QTabWidget>
#include<QTableWidget>
#include<QPushButton>
#include "ARConstructor.h"
class AUTOSARMappingByYang : public QDialog
{
	Q_OBJECT
public:
	AUTOSARMappingByYang(QWidget *parent = nullptr);

private:
	QTabWidget* tabWidget;
	/*
	QPushButton *buttonConfigurate;
	QPushButton *buttonRefresh;
	QPushButton *buttonApply;
	*/
private:
	Ui::MappingsSWComponentClass* ui;

private slots:
	void tabChanged(int index);

};