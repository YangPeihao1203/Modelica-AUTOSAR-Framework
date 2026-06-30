#include "ComponentPage.h"
#include<QDebug>

ComponentPage::ComponentPage(QWidget * parent)
	: QWidget(parent),
	ui(new Ui::UI4ComponentPage)
{
	ui->setupUi(this);
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	swcComponent = util4ConfigXML->getSwcComponent();

	QString componentName = QString::fromStdString(swcComponent->getNAME());
	QString componentType = QString::fromStdString(swcComponent->getKIND());
	QString internalBehaviorQualifiedName = QString::fromStdString(swcComponent->getComponentXMLOptions()->getIntervalBehaviorQualifiedName());
	QString implementationQualifiedName = QString::fromStdString(swcComponent->getComponentXMLOptions()->getImplementationQualifiedName());
	QString package = QString::fromStdString(swcComponent->getComponentXMLOptions()->getPackage());
	
	QString htmlText = R"(
<!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0//EN" "http://www.w3.org/TR/REC-html40/strict.dtd">
<html><head><meta name="qrichtext" content="1" /><style type="text/css">
p, li { white-space: pre-wrap; }
</style></head><body style=" font-family:'SimSun'; font-size:9pt; font-weight:400; font-style:normal;">
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;"><span style=" font-size:11pt; font-weight:600;">Component Name:</span> <span style=" font-size:11pt;">%1</span></p>
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;"><span style=" font-size:11pt; font-weight:600;">Component Type:</span> <span style=" font-size:11pt;">%2</span></p></body></html>
)";
	htmlText = htmlText.arg(componentName).arg(componentType);
	this->ui->textBrowser->setHtml(htmlText);
	QString tips = R"(
	To view software component elements,exapand the %1 component tree.
)";
	tips = tips.arg(componentName);
	this->ui->tipsLabel->setText(tips);

	this->ui->lineEditInternal->setText(internalBehaviorQualifiedName);
	this->ui->lineEditImplementation->setText(implementationQualifiedName);
	this->ui->lineEditPacakge->setText(package);

	swcComponent->getComponentXMLOptions()->addObserver(this);

	connect(ui->lineEditInternal, &QLineEdit::editingFinished, this, &ComponentPage::slotOnInternalBehaviorQualifiedNameChanged);
	connect(ui->lineEditImplementation, &QLineEdit::editingFinished, this, &ComponentPage::slotOnImplementationQualifiedNameChange);
	connect(ui->lineEditPacakge, &QLineEdit::editingFinished, this, &ComponentPage::slotOnPackageChanged);
	connect(ui->pacakgeButton, &QPushButton::clicked, this, &ComponentPage::slotOnPackageButtonClicked);




}

void ComponentPage::slotOnInternalBehaviorQualifiedNameChanged() {
	QString text = ui->lineEditInternal->text();
	qDebug() << "slotOnInternalBehaviorQualifiedNameChanged";
	if (!text.startsWith("/") || text.endsWith("/")) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	swcComponent->getComponentXMLOptions()->setIntervalBehaviorQualifiedName(text.toStdString());
}

void ComponentPage::update(const NotificationData & data)
{
	if (data.label == Label::ComponentXMLOptionsLabel &&data.eventEnum == EventEnum::PackagePathChangeEvent) {
		Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
		swcComponent = util4ConfigXML->getSwcComponent();
		QString internalBehaviorQualifiedName = QString::fromStdString(swcComponent->getComponentXMLOptions()->getIntervalBehaviorQualifiedName());
		QString implementationQualifiedName = QString::fromStdString(swcComponent->getComponentXMLOptions()->getImplementationQualifiedName());
		QString package = QString::fromStdString(swcComponent->getComponentXMLOptions()->getPackage());
		this->ui->lineEditInternal->setText(internalBehaviorQualifiedName);
		this->ui->lineEditImplementation->setText(implementationQualifiedName);
		this->ui->lineEditPacakge->setText(package);
	}
}

void ComponentPage::slotOnImplementationQualifiedNameChange()
{
	const QString & text = ui->lineEditImplementation->text();
	qDebug() << "slotOnImplementationQualifiedNameChange";
	if (!text.startsWith("/") || text.endsWith("/")) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	swcComponent->getComponentXMLOptions()->setImplementationQualifiedName(text.toStdString());

}

void ComponentPage::slotOnPackageChanged()
{
	const QString & text = ui->lineEditPacakge->text();
	qDebug() << "slotOnPackageChanged";
	if (!text.startsWith("/") || text.endsWith("/")) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	swcComponent->getComponentXMLOptions()->setPackage(text.toStdString());

}

void ComponentPage::slotOnPackageButtonClicked()
{
	qDebug() << "slotOnPackageButtonClicked";

	autosarPackageBrowserDialog = new AUTOSARPackageBrowserDialog();
	autosarPackageBrowserDialog->show();
	connect(autosarPackageBrowserDialog, &AUTOSARPackageBrowserDialog::packagePathApplyed, this, &ComponentPage::slotOnApplyPackagePath);

}

void ComponentPage::slotOnApplyPackagePath(const QString path)
{
	qDebug() << "slotOnApplyPackagePath" << path;
	
	Util4ConfigXML util4Config;
	ComponentXMLOptions* componentXMLOptions= util4Config.getSwcComponent()->getComponentXMLOptions();
	string oldPath = "Root/Packages" + componentXMLOptions->getPackage();
	componentXMLOptions->setPackage(path.toStdString());
	string newPath = "Root/Packages" + componentXMLOptions->getPackage();
	autosarPackageBrowserDialog->transerPackagePath(oldPath,newPath, componentXMLOptions);
	this->ui->lineEditPacakge->setText(QString::fromStdString(componentXMLOptions->getPackage()));

	
}
