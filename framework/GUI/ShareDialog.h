#pragma once

#include <QDialog>
#include "ui_ShareDialog.h"

class ShareDialog : public QDialog
{
	Q_OBJECT

public:
	ShareDialog(QWidget *parent = nullptr);
	~ShareDialog();

private:
	Ui::ShareDialog1 ui;
};
