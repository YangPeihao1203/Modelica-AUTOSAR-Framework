#include "ViewCode.h"

ViewCode::ViewCode(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);

	//把默认的"?"改为“最小化”、“最大化”
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);
}

ViewCode::~ViewCode()
{}
