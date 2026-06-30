
#include "AUTOSARDictionaryBuilder.h"
#include "Util4ConfigXML.h"
#include<QTreeWidget>
#include<QHeaderView>
#include<QVBoxLayout>
#include<QTextEdit>
#include<QCoreApplication>
#include<QLabel>
#include "Page.h"
#include "OperationsPage.h"

class DefaultAUTOSARDictionaryBuilder :public AUTOSARDictionaryBuilder {
public:
	DefaultAUTOSARDictionaryBuilder(std::map<QTreeWidgetItem*, QWidget*>& navItemPageMap):
		AUTOSARDictionaryBuilder(navItemPageMap)
	{

	}
	void buildRootPart() override;
	void buildComponentsPart() override;
	void buildOtherPart() override;

	void buildSRInterfaces(QTreeWidgetItem *item);
	void buildCSInterfaces(QTreeWidgetItem *item);
	void buildOperation(QTreeWidgetItem *item,Operations* operations);
	//void buildArguments(QTreeWidgetItem *item, Arguments* arguments);
public:
	QTreeWidget* getNavigation() override;
	QStackedWidget* getStackedWidget() override;

	

private:
	
	void buildMSInterfaces(QTreeWidgetItem *item);
	void buildNVInterfaces(QTreeWidgetItem *item);
	
	void buildParameterInterfaces(QTreeWidgetItem *item);
	void buildTriggerInterfaces(QTreeWidgetItem *item);
	void buildCompuMethods(QTreeWidgetItem *item);
	void buildSwAddrMethods(QTreeWidgetItem *item);

	
	/*
	QWidget* buildRootPage();
	SimplePage* buildAtomicComponentsPage();
	QWidget* buildComponentPage();
	DetailPage* buildReceiverPortsPage();
	DetailPage* buildSenderPortsPage();
	DetailPage* buildSenderReceiverPortsPage();
	DetailPage* buildModeReceiverPortsPage();
	DetailPage* buildModeSenderPortsPage();
	DetailPage* buildClientPortsPage();
	DetailPage* buildServerPortsPage();
	DetailPage* buildNvReceiverPortsPage();
	DetailPage* buildNvSenderPortsPage();
	DetailPage* buildNvSenderReceiverPortsPage();
	DetailPage* buildParameterReceiverPortsPage();
	DetailPage* buildTriggerReceiverPortsPage();
	DetailPage* buildRunnablesPage();
	DetailPage* buildIRVPage();
	DetailPage* buildParametersPage();
	DetailPage* buildSRInterfacesPage();
	QWidget* buildInterfacePage();
	DetailPage* buildDataElementsPage();
	DetailPage* buildMSInterfacesPage();
	DetailPage* buildNVInterfacesPage();
	DetailPage* buildCSInterfacesPage();
	DetailPage* buildParameterInterfacesPage();
	DetailPage* buildTriggerInterfacesPage();
	DetailPage* buildCompuMethodsPage();
	DetailPage* buildSwAddrMethodsPage();
	DetailPage* buildXMLOptionsPage();
	*/
};
