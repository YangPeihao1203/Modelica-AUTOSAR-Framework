#pragma once

#include <QDialog>
#include "ui_ViewCode.h"

class ViewCode : public QDialog
{
	Q_OBJECT

public:
	ViewCode(QWidget *parent = nullptr);
	~ViewCode();

private:
	Ui::ViewCodeClass ui;
};
