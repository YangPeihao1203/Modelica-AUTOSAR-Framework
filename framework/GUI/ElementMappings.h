#pragma once

#include <QDialog>
#include "ui_ElementMappings.h"


class ElementMappings : public QDialog
{
	Q_OBJECT

public:
	ElementMappings(QWidget *parent = nullptr);
	~ElementMappings();

private:
	Ui::ElementMappingsClass ui;
	ElementMappings* ElementMappingsDialog;
};
