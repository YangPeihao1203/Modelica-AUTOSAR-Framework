#include "GenerateCode.h"

GenerateCode::GenerateCode(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);

	//把默认的"?"改为“最小化”、“最大化”
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);
}

GenerateCode::~GenerateCode()
{}
