#include"WhiteBoardFactory.h"

#include <QtWidgets/QTextEdit>
QWidget* WhiteBoardFactory::getWhiteBoardWidget() {
	
	QTextEdit* textEdit = new QTextEdit();
	textEdit->setObjectName(QString::fromUtf8("textEdit"));
	textEdit->setGeometry(QRect(10, 10, 511, 171));
	//textEdit->setStyleSheet(QString::fromUtf8("font: 10pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";"));
	return nullptr;
}