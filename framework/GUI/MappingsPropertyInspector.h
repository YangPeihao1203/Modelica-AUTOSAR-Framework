#pragma once

#include <QDialog>
#include "ui_MappingsPropertyInspector.h"
#include "LockerButton.h"

class MappingsPropertyInspector : public QDialog
{
	Q_OBJECT

public:
	MappingsPropertyInspector(QWidget *parent = nullptr);
	~MappingsPropertyInspector();

private:
	Ui::MappingsPropertyInspectorClass ui;
	QWidget* tabPage_Properties;

	void showProperties();
	//void showInfo();
	//void showExecution();

	LockerButton* Properties_General_Button;
	QWidget* Properties_General_Widget;

	LockerButton* Properties_ExternalData_Button;
	QWidget* Properties_ExternalData_Widget;

	LockerButton* Properties_Callbacks_Button;
	QWidget* Properties_Callbacks_Widget;

	quint8 Properties_General_List;
	quint8 Properties_ExternalData_List;
	quint8 Properties_Callbacks_List;

	

private slots:
	void tabChanged(int index);
};
