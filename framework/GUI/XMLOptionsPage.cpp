#include"XMLOptionsPage.h"
#include "Util4ConfigXML.h"
#include <QVBoxLayout>
#include<QLabel>
XMLOptionsPage::XMLOptionsPage(QWidget* parent):
	ui(new Ui::Ui4XMLOptions())
{
	
	ui->setupUi(this);

	
	Util4ConfigXML util4ConfigXML;
	XMLOptions* xmlOptions = util4ConfigXML.getXMLOptions();
	ui->boxComboXMLOptionsSource->setCurrentText(QString::fromStdString(xmlOptions->getviewAndEditOptions()->getXML_OPTIONS_SOURCE()));
	ui->comboBoxExportedXMLFilePackaging->setCurrentText(QString::fromStdString(xmlOptions->getPackagingOption()->getEXPORTED_XML_FILE_PACKAGING()));
	ui->lineEditDatatypePacakge->setText(QString::fromStdString(xmlOptions->getPackagePaths()->getDATATYPE_PACKAGE()));
	ui->lineEditInterfacePackage->setText(QString::fromStdString(xmlOptions->getPackagePaths()->getINTERFACE_PACKAGE()));

	ui->lineEditApplicationDatatypePackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getAPPLICATION_DATATYPE_PACKAGE()));
	ui->lineEditSwBaseTypePackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getSWBASETYPE_PACKAGE()));
	ui->lineEditDatatypeMappingSetPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getDATATYPE_MAPPINGSET_PACKAGE()));
	ui->lineEditConstantSpecificationPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getCONSTANT_SPECIFICATION_PACKAGE()));
	ui->lineEditPysicalDataConstraintsPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getPYSICAL_DATACONSTRAINT_PACKAGE()));
	ui->lineEditSystemConstanPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getSYSTEM_CONSTANT_PACAKGE()));
	ui->lineEditSwAddressMethod->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getSWADDRESS_METHOD_PACKAGE()));
	ui->lineEditModeDeclarationGroup->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getMODE_DECLARATION_GROUP_PACKAGE()));
	ui->lineEditCompuMethod->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getCOMPU_METHOD_PACAKGE()));
	ui->lineEditUnit->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getUNIT_PACKAGE()));
	ui->lineEditSwRecordLayout->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getSWRECORDLAYOUT_PACKAGE()));
	ui->lineEditPysicalDataConstraintsPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getINTERNAL_DATACONSTRAINT_PACKAGE()));

	ui->comboBoxImplementationDatatype->setCurrentText(QString::fromStdString(xmlOptions->getAdditionalOptions()->getIMPLEMENTATION_DATATYPE_REFERENCE()));
	ui->comboBoxSwCalibrationAccess->setCurrentText(QString::fromStdString(xmlOptions->getAdditionalOptions()->getSWCALIBRATIONACCESS_DEFAULT_VALUE()));
	ui->comboBoxCompuMethodDirection->setCurrentText(QString::fromStdString(xmlOptions->getAdditionalOptions()->getCOMPUMETHOD_DIRECTION()));

	if (xmlOptions->getAdditionalOptions()->getINTERNAL_DATACONSTRAINS_EXPORT() == "true") {
		ui->checkBoxInternalDataConstraintsExport->setCheckState(Qt::Checked);
	}
	else {
		ui->checkBoxInternalDataConstraintsExport->setCheckState(Qt::Unchecked);
	}

	util4ConfigXML.getXMLOptions()->getPackagePaths()->addObserver(this);
	util4ConfigXML.getXMLOptions()->getAdditionalPackages()->addObserver(this);
	util4ConfigXML.getXMLOptions()->getPackagingOption()->addObserver(this);
	this->ui->applyButton->setEnabled(false);
	connect(this->ui->applyButton,&QPushButton::clicked,this,&XMLOptionsPage::slotOnApplyButtonClicked);
	connect(this->ui->boxComboXMLOptionsSource, &QComboBox::currentTextChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->comboBoxExportedXMLFilePackaging, &QComboBox::currentTextChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditDatatypePacakge, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditInterfacePackage, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditApplicationDatatypePackage, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditSwBaseTypePackage, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditDatatypeMappingSetPackage, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditConstantSpecificationPackage, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditPysicalDataConstraintsPackage, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditSystemConstanPackage, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditSwAddressMethod, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditModeDeclarationGroup, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditCompuMethod, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditUnit, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditSwRecordLayout, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
	connect(this->ui->lineEditInterfaceDataConstraints, &QLineEdit::textChanged, this, &XMLOptionsPage::slotOnInputLineChanged);
}




void XMLOptionsPage::slotOnApplyButtonClicked() {
	Util4ConfigXML util4ConfigXML;
	XMLOptions* xmlOptions = util4ConfigXML.getXMLOptions();

	xmlOptions->getviewAndEditOptions()->setXML_OPTIONS_SOURCE(ui->boxComboXMLOptionsSource->currentText().toStdString());
	xmlOptions->getPackagingOption()->setEXPORTED_XML_FILE_PACKAGING(ui->comboBoxExportedXMLFilePackaging->currentText().toStdString());
	if (ui->lineEditDatatypePacakge->text().size() > 0&&(!ui->lineEditDatatypePacakge->text().startsWith("/") || ui->lineEditDatatypePacakge->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getPackagePaths()->setDATATYPE_PACKAGE(ui->lineEditDatatypePacakge->text().toStdString());
	if (ui->lineEditInterfacePackage->text().size() > 0&&(!ui->lineEditInterfacePackage->text().startsWith("/") || ui->lineEditInterfacePackage->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getPackagePaths()->setINTERFACE_PACKAGE(ui->lineEditInterfacePackage->text().toStdString());
	if (ui->lineEditApplicationDatatypePackage->text().size()>0&&(!ui->lineEditApplicationDatatypePackage->text().startsWith("/") || ui->lineEditApplicationDatatypePackage->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setAPPLICATION_DATATYPE_PACKAGE(ui->lineEditApplicationDatatypePackage->text().toStdString());
	if (ui->lineEditSwBaseTypePackage->text().size() > 0 && (!ui->lineEditSwBaseTypePackage->text().startsWith("/") || ui->lineEditSwBaseTypePackage->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setSWBASETYPE_PACKAGE(ui->lineEditSwBaseTypePackage->text().toStdString());
	if (ui->lineEditDatatypeMappingSetPackage->text().size() > 0 && (!ui->lineEditDatatypeMappingSetPackage->text().startsWith("/") || ui->lineEditDatatypeMappingSetPackage->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setDATATYPE_MAPPINGSET_PACKAGE(ui->lineEditDatatypeMappingSetPackage->text().toStdString());
	if (ui->lineEditConstantSpecificationPackage->text().size() > 0 && (!ui->lineEditConstantSpecificationPackage->text().startsWith("/") || ui->lineEditConstantSpecificationPackage->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setCONSTANT_SPECIFICATION_PACKAGE(ui->lineEditConstantSpecificationPackage->text().toStdString());
	if (ui->lineEditPysicalDataConstraintsPackage->text().size() > 0 && (!ui->lineEditPysicalDataConstraintsPackage->text().startsWith("/") || ui->lineEditPysicalDataConstraintsPackage->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setPYSICAL_DATACONSTRAINT_PACKAGE(ui->lineEditPysicalDataConstraintsPackage->text().toStdString());
	if (ui->lineEditSystemConstanPackage->text().size() > 0 && (!ui->lineEditSystemConstanPackage->text().startsWith("/") || ui->lineEditSystemConstanPackage->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setSYSTEM_CONSTANT_PACAKGE(ui->lineEditSystemConstanPackage->text().toStdString());
	if (ui->lineEditSwAddressMethod->text().size() > 0 && (!ui->lineEditSwAddressMethod->text().startsWith("/") || ui->lineEditSwAddressMethod->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setSWADDRESS_METHOD_PACKAGE(ui->lineEditSwAddressMethod->text().toStdString());
	if (ui->lineEditModeDeclarationGroup->text().size() > 0 && (!ui->lineEditModeDeclarationGroup->text().startsWith("/") || ui->lineEditModeDeclarationGroup->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setMODE_DECLARATION_GROUP_PACKAGE(ui->lineEditModeDeclarationGroup->text().toStdString());
	if (ui->lineEditCompuMethod->text().size() > 0 && (!ui->lineEditCompuMethod->text().startsWith("/") || ui->lineEditCompuMethod->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setCOMPU_METHOD_PACAKGE(ui->lineEditCompuMethod->text().toStdString());
	if (ui->lineEditUnit->text().size() > 0 && (!ui->lineEditUnit->text().startsWith("/") || ui->lineEditUnit->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setUNIT_PACKAGE(ui->lineEditUnit->text().toStdString());
	if (ui->lineEditSwRecordLayout->text().size() > 0 && (!ui->lineEditSwRecordLayout->text().startsWith("/") || ui->lineEditSwRecordLayout->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setSWRECORDLAYOUT_PACKAGE(ui->lineEditSwRecordLayout->text().toStdString());
	if (ui->lineEditPysicalDataConstraintsPackage->text().size() > 0 && (!ui->lineEditPysicalDataConstraintsPackage->text().startsWith("/") || ui->lineEditPysicalDataConstraintsPackage->text().endsWith("/"))) {
		QMessageBox::warning(this, "error", "package path format error, it must start with '/' and not end with '/'");
		return;
	}
	xmlOptions->getAdditionalPackages()->setINTERNAL_DATACONSTRAINT_PACKAGE(ui->lineEditPysicalDataConstraintsPackage->text().toStdString());

	xmlOptions->getAdditionalOptions()->setIMPLEMENTATION_DATATYPE_REFERENCE(ui->comboBoxImplementationDatatype->currentText().toStdString());

	xmlOptions->getAdditionalOptions()->setSWCALIBRATIONACCESS_DEFAULT_VALUE(ui->comboBoxSwCalibrationAccess->currentText().toStdString());

	xmlOptions->getAdditionalOptions()->setCOMPUMETHOD_DIRECTION(ui->comboBoxCompuMethodDirection->currentText().toStdString());





	if (ui->checkBoxInternalDataConstraintsExport->isChecked()) {
		xmlOptions->getAdditionalOptions()->setINTERNAL_DATACONSTRAINS_EXPORT("true");
	}
	else {
		xmlOptions->getAdditionalOptions()->setINTERNAL_DATACONSTRAINS_EXPORT("false");
	}	
}






void XMLOptionsPage::update(const NotificationData & data)
{
	Util4ConfigXML util4ConfigXML;
	XMLOptions* xmlOptions = util4ConfigXML.getXMLOptions();

	if (data.eventEnum == EventEnum::PackagePathChangeEvent){
		if (data.label == Label::DatatypePackagePackagePathsLabel) {
			ui->lineEditDatatypePacakge->setText(QString::fromStdString(xmlOptions->getPackagePaths()->getDATATYPE_PACKAGE()));
			ui->lineEditInterfacePackage->setText(QString::fromStdString(xmlOptions->getPackagePaths()->getINTERFACE_PACKAGE()));
		}
		else if (data.label == Label::AdditionalPackagesLabel) {
			ui->lineEditApplicationDatatypePackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getAPPLICATION_DATATYPE_PACKAGE()));
			ui->lineEditSwBaseTypePackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getSWBASETYPE_PACKAGE()));
			ui->lineEditDatatypeMappingSetPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getDATATYPE_MAPPINGSET_PACKAGE()));
			ui->lineEditConstantSpecificationPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getCONSTANT_SPECIFICATION_PACKAGE()));
			ui->lineEditPysicalDataConstraintsPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getPYSICAL_DATACONSTRAINT_PACKAGE()));
			ui->lineEditSystemConstanPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getSYSTEM_CONSTANT_PACAKGE()));
			ui->lineEditSwAddressMethod->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getSWADDRESS_METHOD_PACKAGE()));
			ui->lineEditModeDeclarationGroup->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getMODE_DECLARATION_GROUP_PACKAGE()));
			ui->lineEditCompuMethod->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getCOMPU_METHOD_PACAKGE()));
			ui->lineEditUnit->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getUNIT_PACKAGE()));
			ui->lineEditSwRecordLayout->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getSWRECORDLAYOUT_PACKAGE()));
			ui->lineEditPysicalDataConstraintsPackage->setText(QString::fromStdString(xmlOptions->getAdditionalPackages()->getINTERNAL_DATACONSTRAINT_PACKAGE()));
		}
	}
	this->ui->applyButton->setEnabled(false);
}

void XMLOptionsPage::slotOnInputLineChanged(const QString & text)
{
	this->ui->applyButton->setEnabled(true);
}
