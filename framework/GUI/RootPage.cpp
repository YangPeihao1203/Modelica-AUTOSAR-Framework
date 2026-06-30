#include "RootPage.h"

RootPage::RootPage(QWidget* parent)
	: QWidget(parent),
	ui(new Ui::UI4RootPage) {
	ui->setupUi(this);
	ui->label_10->setFont(QFont("Arial",6));
	ui->label_11->setFont(QFont("Arial", 6));
	ui->label_12->setFont(QFont("Arial", 6));
	ui->label_13->setFont(QFont("Arial", 6));
	ui->label_14->setFont(QFont("Arial", 6));
	/*
	this->setObjectName(QString::fromUtf8("rootPage"));
	QVBoxLayout *layout = new QVBoxLayout(this);
	// 添加一个占位符 QWidget
	QWidget *spacer = new QWidget;
	spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);


	QTextEdit* textEdit = new QTextEdit();
	textEdit->setObjectName(QString::fromUtf8("textEdit"));
	textEdit->setGeometry(QRect(10, 10, 511, 171));
	textEdit->setStyleSheet(QString::fromUtf8("font: 10pt \"\345\276\256\350\275\257\351\233\205\351\273\221\";"));
	textEdit->setHtml(QCoreApplication::translate("UI4AUTOSARDictionary", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
		"<html><head><meta name=\"qrichtext\" content=\"1\" /><style type=\"text/css\">\n"
		"p, li { white-space: pre-wrap; }\n"
		"</style></head><body style=\" font-family:'\345\276\256\350\275\257\351\233\205\351\273\221'; font-size:10pt; font-weight:400; font-style:normal;\">\n"
		"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-size:9pt; font-weight:600;\">Use AUTOSAR Dictionary to configure elements and properties of AUTOSAR software components.</span></p></body></html>", nullptr));
	textEdit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
	layout->addWidget(textEdit);
	layout->addWidget(spacer);

	this->setLayout(layout);
	*/
}

RootPage::~RootPage()
{
}
