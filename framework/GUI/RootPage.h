#pragma once
#include"ui_RootPage.h"
#include "QVBoxLayout"
#include "QTextEdit"
class RootPage:public QWidget {
	Q_OBJECT
public:
	RootPage(QWidget *parent = nullptr);
	~RootPage();
private:
	Ui::UI4RootPage* ui;
};