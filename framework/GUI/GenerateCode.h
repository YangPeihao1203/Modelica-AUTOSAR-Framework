#pragma once

#include <QDialog>
#include "ui_GenerateCode.h"

class GenerateCode : public QDialog
{
	Q_OBJECT

public:
	GenerateCode(QWidget *parent = nullptr);
	~GenerateCode();

private:
	Ui::GenerateCodeClass ui;
};
