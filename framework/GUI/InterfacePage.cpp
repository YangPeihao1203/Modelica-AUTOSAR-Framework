#include"InterfacePage.h"
#include <QVBoxLayout>
#include<QLabel>
#include "Util4ConfigXML.h"
InterfacePage::InterfacePage(SenderReceiverInterface* srInterface, QWidget* parent) :
	QWidget(parent),
	ui(new Ui::UI4Interface),
	srInterface(srInterface),
	operationPrototype(nullptr),
	csInterface(nullptr)
{
	ui->setupUi(this);
	Util4ConfigXML util4ConfigXML;
	XMLOptions* xmlOptions=util4ConfigXML.getXMLOptions();
	

	QString htmlText = R"(
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0//EN" "http://www.w3.org/TR/REC-html40/strict.dtd">
<html><head><meta name="qrichtext" content="1" /><style type="text/css">
p, li { white-space: pre-wrap; }
</style></head><body style=" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;">
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;"><span style=" font-size:14pt; font-weight:600;">Interface Name:</span><span style=" font-size:12pt;"> %1</span></p>
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;"><span style=" font-size:14pt; font-weight:600;">IsService:</span><span style=" font-size:14pt;"> %2</span></p></body></html>
    )";

	/*
	QVBoxLayout* layout = new QVBoxLayout();
	QLabel* label = new QLabel();
	label->setText("InterfacePage");
	
	QLabel* label2 = new QLabel();
	label->setText(QString::fromStdString(srInterface->getNAME()));
	layout->addWidget(label);
	layout->addWidget(label2);

	this->setLayout(layout);
	*/
	
	if (srInterface != nullptr) {
		ui->lineEdit->setText(QString::fromStdString(srInterface->getPACKAGE()));
		htmlText = htmlText.arg(QString::fromStdString(srInterface->getNAME())).arg(QString::fromStdString(srInterface->getIS_SERVICE()));
		ui->textBrowser->setHtml(htmlText);
		srInterface->addObserver(this);
	}
	else {
		ui->lineEdit->setText(QString::fromStdString(csInterface->getPACKAGE()));
		htmlText = htmlText.arg(QString::fromStdString(csInterface->getNAME())).arg(QString::fromStdString(csInterface->getIS_SERVICE()));
		ui->textBrowser->setHtml(htmlText);
		csInterface->addObserver(this);
	}

	connect(ui->packageButton,&QPushButton::clicked,this, &InterfacePage::slotOnPackageButtonClicked);
	connect(ui->lineEdit,&QLineEdit::editingFinished,this,&InterfacePage::slotOnEditLineChanged);

}

InterfacePage::InterfacePage(ClientServerInterface* csInterface, QWidget* parent) :
	QWidget(parent),
	ui(new Ui::UI4Interface),
	srInterface(nullptr),
	operationPrototype(nullptr),
	csInterface(csInterface)
{
	ui->setupUi(this);
	Util4ConfigXML util4ConfigXML;
	XMLOptions* xmlOptions = util4ConfigXML.getXMLOptions();


	QString htmlText = R"(
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0//EN" "http://www.w3.org/TR/REC-html40/strict.dtd">
<html><head><meta name="qrichtext" content="1" /><style type="text/css">
p, li { white-space: pre-wrap; }
</style></head><body style=" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;">
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;"><span style=" font-size:14pt; font-weight:600;">Interface Name:</span><span style=" font-size:12pt;"> %1</span></p>
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;"><span style=" font-size:14pt; font-weight:600;">IsService:</span><span style=" font-size:14pt;"> %2</span></p></body></html>
    )";

	/*
	QVBoxLayout* layout = new QVBoxLayout();
	QLabel* label = new QLabel();
	label->setText("InterfacePage");

	QLabel* label2 = new QLabel();
	label->setText(QString::fromStdString(srInterface->getNAME()));
	layout->addWidget(label);
	layout->addWidget(label2);

	this->setLayout(layout);
	*/

	if (srInterface != nullptr) {
		ui->lineEdit->setText(QString::fromStdString(srInterface->getPACKAGE()));
		htmlText = htmlText.arg(QString::fromStdString(srInterface->getNAME())).arg(QString::fromStdString(srInterface->getIS_SERVICE()));
		ui->textBrowser->setHtml(htmlText);
		srInterface->addObserver(this);
	}
	else {
		ui->lineEdit->setText(QString::fromStdString(csInterface->getPACKAGE()));
		htmlText = htmlText.arg(QString::fromStdString(csInterface->getNAME())).arg(QString::fromStdString(csInterface->getIS_SERVICE()));
		ui->textBrowser->setHtml(htmlText);
		csInterface->addObserver(this);
	}

	connect(ui->packageButton, &QPushButton::clicked, this, &InterfacePage::slotOnPackageButtonClicked);
	connect(ui->lineEdit, &QLineEdit::editingFinished, this, &InterfacePage::slotOnEditLineChanged);

}

InterfacePage::InterfacePage(OperationPrototype* operationPrototype, QWidget* parent) :
	QWidget(parent),
	ui(new Ui::UI4Interface),
	srInterface(nullptr),
	csInterface(nullptr),
	operationPrototype(operationPrototype)
{
	ui->setupUi(this);
	Util4ConfigXML util4ConfigXML;
	XMLOptions* xmlOptions = util4ConfigXML.getXMLOptions();


	QString htmlText = R"(
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0//EN" "http://www.w3.org/TR/REC-html40/strict.dtd">
<html><head><meta name="qrichtext" content="1" /><style type="text/css">
p, li { white-space: pre-wrap; }
</style></head><body style=" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;">
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;"><span style=" font-size:14pt; font-weight:600;">Operation Name:</span><span style=" font-size:12pt;"> %1</span></p></body></html>
    )";

	/*
	QVBoxLayout* layout = new QVBoxLayout();
	QLabel* label = new QLabel();
	label->setText("InterfacePage");

	QLabel* label2 = new QLabel();
	label->setText(QString::fromStdString(srInterface->getNAME()));
	layout->addWidget(label);
	layout->addWidget(label2);

	this->setLayout(layout);
	*/

	if (srInterface != nullptr) {
		ui->lineEdit->setText(QString::fromStdString(srInterface->getPACKAGE()));
		htmlText = htmlText.arg(QString::fromStdString(srInterface->getNAME())).arg(QString::fromStdString(srInterface->getIS_SERVICE()));
		ui->textBrowser->setHtml(htmlText);
		srInterface->addObserver(this);
	}
	else if(csInterface!=nullptr) {
		ui->lineEdit->setText(QString::fromStdString(csInterface->getPACKAGE()));
		htmlText = htmlText.arg(QString::fromStdString(csInterface->getNAME())).arg(QString::fromStdString(csInterface->getIS_SERVICE()));
		ui->textBrowser->setHtml(htmlText);
		csInterface->addObserver(this);
	}
	else {
		ui->lineEdit->setHidden(true);
		ui->label->setHidden(true);
		ui->packageButton->setHidden(true);
		htmlText = htmlText.arg(QString::fromStdString(operationPrototype->getNAME()));
		ui->textBrowser->setHtml(htmlText);
		operationPrototype->addObserver(this);

	}

	connect(ui->packageButton, &QPushButton::clicked, this, &InterfacePage::slotOnPackageButtonClicked);
	connect(ui->lineEdit, &QLineEdit::editingFinished, this, &InterfacePage::slotOnEditLineChanged);

}





void InterfacePage::slotOnEditLineChanged() {
	const QString &text = ui->lineEdit->text();
	if (!text.startsWith("/") || text.endsWith("/")) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	if (srInterface != nullptr) {
		srInterface->setPACKAGE(text.toStdString());
		ui->lineEdit->setText(QString::fromStdString(srInterface->getPACKAGE()));
	}
	else {
		csInterface->setPACKAGE(text.toStdString());
		ui->lineEdit->setText(QString::fromStdString(csInterface->getPACKAGE()));
	}
}

InterfacePage::~InterfacePage()
{
}

void InterfacePage::update(const NotificationData & data)
{
	if (data.label == Label::SenderReceiverInterfaceLabel&&data.eventEnum == EventEnum::PackagePathChangeEvent) {
		ui->lineEdit->setText(QString::fromStdString(srInterface->getPACKAGE()));
	}
	else if (data.label == Label::ClientServerInterfaceLabel&&data.eventEnum == EventEnum::PackagePathChangeEvent) {
		ui->lineEdit->setText(QString::fromStdString(csInterface->getPACKAGE()));
	}
}

void InterfacePage::slotOnPackageButtonClicked()
{
	autosarPackageBrowserDialog=new AUTOSARPackageBrowserDialog();
	autosarPackageBrowserDialog->show();
	connect(autosarPackageBrowserDialog,&AUTOSARPackageBrowserDialog::packagePathApplyed,this,&InterfacePage::slotOnApplyPackagePath);
}

void InterfacePage::slotOnApplyPackagePath(const QString path)
{
	qDebug() << "slotOnApplyPackagePath: " << path;
	if (srInterface) {
		string oldPath = "Root/Packages" + srInterface->getPACKAGE();
		srInterface->setPACKAGE(path.toStdString());
		string newPath = "Root/Packages" + srInterface->getPACKAGE();
		autosarPackageBrowserDialog->transerPackagePath(oldPath, newPath, srInterface);
		ui->lineEdit->setText(QString::fromStdString(srInterface->getPACKAGE()));
	}
	else {
		string oldPath = "Root/Packages" + csInterface->getPACKAGE();
		csInterface->setPACKAGE(path.toStdString());
		string newPath = "Root/Packages" + csInterface->getPACKAGE();
		autosarPackageBrowserDialog->transerPackagePath(oldPath, newPath, csInterface);
		ui->lineEdit->setText(QString::fromStdString(csInterface->getPACKAGE()));
	}

}
