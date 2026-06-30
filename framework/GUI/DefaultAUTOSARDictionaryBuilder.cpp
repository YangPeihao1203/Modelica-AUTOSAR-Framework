#include "DefaultAUTOSARDictionaryBuilder.h"
#include "RootPage.h"
#include "AtomicComponentsPage.h"
#include "ComponentPage.h"
#include "ReceiverPortsPage.h"
#include "SenderPortsPage.h"
#include "SenderReceiverPortsPage.h"
#include "ModeReceiverPortsPage.h"
#include "ModeSenderPortsPage.h"
#include "ClientPortsPage.h"
#include "ServerPortsPage.h"
#include "NvReceiverPortsPage.h"
#include "NvSenderPortsPage.h"
#include "NvSenderReceiverPortsPage.h"
#include "ParameterReceiverPortsPage.h"
#include "TriggerReceiverPortsPage.h"
#include "RunnablesPage.h"
#include "IRVPage.h"
#include "ParametersPage.h"
#include "SRInterfacesPage.h"
#include "InterfacePage.h"
#include "DataElementsPage.h"
#include "MSInterfacesPage.h"
#include "NVInterfacesPage.h"
#include "CSInterfacesPage.h"
#include "ParameterInterfacesPage.h"
#include "TriggerInterfacesPage.h"
#include "CompuMethodsPage.h"
#include "SwAddrMethodsPage.h"
#include "XMLOptionsPage.h"
#include "ArgumentsPage.h"

//#include "ui_AUTOSARDictionaryDlg.h"
void DefaultAUTOSARDictionaryBuilder::buildRootPart() {
	navigationTree = new QTreeWidget();//// 创建左侧菜单栏
	navigationTree->setColumnCount(1);
	navigationTree->header()->setHidden(true);// 隐藏QTreeWidget的列标题
	//navigationTree->setFixedWidth(220);




	stackedWidget = new QStackedWidget(); //创建页面的栈结构
	QTreeWidgetItem *rootItem = new QTreeWidgetItem(navigationTree);// 添加根节点
	rootItem->setText(0, "AUTOSAR");
	QIcon rootIcon(":/images/images/CIAUTOSAR.jpg");
	rootItem->setIcon(0, rootIcon);
	rootItem->setExpanded(true);//展开根目录
	QWidget* rootPage = new RootPage();
	stackedWidget->addWidget(rootPage);
	(*navItemPageMap)[rootItem] = rootPage;
}
void DefaultAUTOSARDictionaryBuilder::buildComponentsPart() {
	//AtomicComponents
	QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	QTreeWidgetItem *item_AtomicComponents = new QTreeWidgetItem(rootItem);
	item_AtomicComponents->setText(0, "AtomicComponents");
	QIcon Icon_AtomicComponents(":/images/images/AtomicComponents.jpg");
	item_AtomicComponents->setIcon(0, Icon_AtomicComponents);
	SimplePage* atomicComponentPage= new AtomicComponentsPage();
	stackedWidget->addWidget(atomicComponentPage);
	(*navItemPageMap)[item_AtomicComponents] = atomicComponentPage;
	

	//组件名
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	std::string model_name = util4ConfigXML->getSwcComponentName();
	QTreeWidgetItem *item_Component = new QTreeWidgetItem(item_AtomicComponents);
	item_Component->setText(0, QString::fromStdString(model_name));
	QIcon Icon_test(":/images/images/test.jpg");
	item_Component->setIcon(0, Icon_test);
	QWidget* componentPage = new ComponentPage();
	stackedWidget->addWidget(componentPage);
	(*navItemPageMap)[item_Component] = componentPage;


	//ReceiverPorts
	QTreeWidgetItem *item_ReceiverPorts = new QTreeWidgetItem(item_Component);
	item_ReceiverPorts->setText(0, "ReceiverPorts");
	QIcon Icon_ReceiverPorts(":/images/images/ReceiverPorts.jpg");
	item_ReceiverPorts->setIcon(0, Icon_ReceiverPorts);
	QWidget* receiverPortsPage = new ReceiverPortsPage();
	stackedWidget->addWidget(receiverPortsPage);
	(*navItemPageMap)[item_ReceiverPorts] = receiverPortsPage;


	//SenderPorts
	QTreeWidgetItem *item_SenderPorts = new QTreeWidgetItem(item_Component);
	item_SenderPorts->setText(0, "SenderPorts");
	QIcon Icon_SenderPorts(":/images/images/SenderPorts.jpg");
	item_SenderPorts->setIcon(0, Icon_SenderPorts);
	QWidget* senderPortsPage = new SenderPortsPage();
	stackedWidget->addWidget(senderPortsPage);
	(*navItemPageMap)[item_SenderPorts] = senderPortsPage;

	//SenderReceiverPorts
	QTreeWidgetItem *item_SenderReceiverPorts = new QTreeWidgetItem(item_Component);
	item_SenderReceiverPorts->setText(0, "SenderReceiverPorts");
	QIcon Icon_SenderReceiverPorts(":/images/images/SenderReceiverPorts.jpg");
	item_SenderReceiverPorts->setIcon(0, Icon_SenderReceiverPorts);
	QWidget* senderReceiverPortsPage = new SenderReceiverPortsPage();
	stackedWidget->addWidget(senderReceiverPortsPage);
	(*navItemPageMap)[item_SenderReceiverPorts] = senderReceiverPortsPage;

	//ModeReceiverPorts
	QTreeWidgetItem *item_ModeReceiverPorts = new QTreeWidgetItem(item_Component);
	item_ModeReceiverPorts->setText(0, "ModeReceiverPorts");
	QIcon Icon_ModeReceiverPorts(":/images/images/ModeReceiverPorts.jpg");
	item_ModeReceiverPorts->setIcon(0, Icon_ModeReceiverPorts);
	QWidget* modeReceiverPortsPage = new ModeReceiverPortsPage();
	stackedWidget->addWidget(modeReceiverPortsPage);
	(*navItemPageMap)[item_ModeReceiverPorts] = modeReceiverPortsPage;

	//ModeSenderPorts
	QTreeWidgetItem *item_ModeSenderPorts = new QTreeWidgetItem(item_Component);
	item_ModeSenderPorts->setText(0, "ModeSenderPorts");
	QIcon Icon_ModeSenderPorts(":/images/images/ModeSenderPorts.jpg");
	item_ModeSenderPorts->setIcon(0, Icon_ModeSenderPorts);
	QWidget* modeSenderPortsPage = new ModeSenderPortsPage();
	stackedWidget->addWidget(modeSenderPortsPage);
	(*navItemPageMap)[item_ModeSenderPorts] = modeSenderPortsPage;

	//ClientPorts
	QTreeWidgetItem *item_ClientPorts = new QTreeWidgetItem(item_Component);
	item_ClientPorts->setText(0, "ClientPorts");
	QIcon Icon_ClientPorts(":/images/images/ClientPorts.jpg");
	item_ClientPorts->setIcon(0, Icon_ClientPorts);
	QWidget* clientPortsPage = new ClientPortsPage();
	stackedWidget->addWidget(clientPortsPage);
	(*navItemPageMap)[item_ClientPorts] = clientPortsPage;

	//ServerPorts
	QTreeWidgetItem *item_ServerPorts = new QTreeWidgetItem(item_Component);
	item_ServerPorts->setText(0, "ServerPorts");
	QIcon Icon_ServerPorts(":/images/images/ServerPorts.jpg");
	item_ServerPorts->setIcon(0, Icon_ServerPorts);
	QWidget* serverPortsPage = new ServerPortsPage();
	stackedWidget->addWidget(serverPortsPage);
	(*navItemPageMap)[item_ServerPorts] = serverPortsPage;


	//NvReceiverPorts
	QTreeWidgetItem *item_NvReceiverPorts = new QTreeWidgetItem(item_Component);
	item_NvReceiverPorts->setText(0, "NvReceiverPorts");
	QIcon Icon_NvReceiverPorts(":/images/images/NvReceiverPorts.jpg");
	item_NvReceiverPorts->setIcon(0, Icon_NvReceiverPorts);
	QWidget* nvReceiverPortsPage = new NvReceiverPortsPage();
	stackedWidget->addWidget(nvReceiverPortsPage);
	(*navItemPageMap)[item_NvReceiverPorts] = nvReceiverPortsPage;

	//NvSenderPorts
	QTreeWidgetItem *item_NvSenderPorts = new QTreeWidgetItem(item_Component);
	item_NvSenderPorts->setText(0, "NvSenderPorts");
	QIcon Icon_NvSenderPorts(":/images/images/NvSenderPorts.jpg");
	item_NvSenderPorts->setIcon(0, Icon_NvSenderPorts);
	QWidget* nvSenderPortsPage = new NvSenderPortsPage();
	stackedWidget->addWidget(nvSenderPortsPage);
	(*navItemPageMap)[item_NvSenderPorts] = nvSenderPortsPage;


	//NvSenderReceiverPorts
	QTreeWidgetItem *item_NvSenderReceiverPorts = new QTreeWidgetItem(item_Component);
	item_NvSenderReceiverPorts->setText(0, "NvSenderReceiverPorts");
	QIcon Icon_NvSenderReceiverPorts(":/images/images/NvSenderReceiverPorts.jpg");
	item_NvSenderReceiverPorts->setIcon(0, Icon_NvSenderReceiverPorts);
	QWidget* nvSenderReceiverPortsPage = new NvSenderReceiverPortsPage();
	stackedWidget->addWidget(nvSenderReceiverPortsPage);
	(*navItemPageMap)[item_NvSenderReceiverPorts] = nvSenderReceiverPortsPage;

	//ParameterReceiverPorts
	QTreeWidgetItem *item_ParameterReceiverPorts = new QTreeWidgetItem(item_Component);
	item_ParameterReceiverPorts->setText(0, "ParameterReceiverPorts");
	QIcon Icon_ParameterReceiverPorts(":/images/images/ParameterReceiverPorts.jpg");
	item_ParameterReceiverPorts->setIcon(0, Icon_ParameterReceiverPorts);
	QWidget* parameterReceiverPortsPage = new ParameterReceiverPortsPage();
	stackedWidget->addWidget(parameterReceiverPortsPage);
	(*navItemPageMap)[item_ParameterReceiverPorts] = parameterReceiverPortsPage;

	//TriggerReceiverPorts
	QTreeWidgetItem *item_TriggerReceiverPorts = new QTreeWidgetItem(item_Component);
	item_TriggerReceiverPorts->setText(0, "TriggerReceiverPorts");
	QIcon Icon_TriggerReceiverPorts(":/images/images/TriggerReceiverPorts.jpg");
	item_TriggerReceiverPorts->setIcon(0, Icon_TriggerReceiverPorts);
	QWidget* triggerReceiverPortsPage = new TriggerReceiverPortsPage();
	stackedWidget->addWidget(triggerReceiverPortsPage);
	(*navItemPageMap)[item_TriggerReceiverPorts] = triggerReceiverPortsPage;

	//Runnables
	QTreeWidgetItem *item_Runnables = new QTreeWidgetItem(item_Component);
	item_Runnables->setText(0, "Runnables");
	QIcon Icon_Runnables(":/images/images/Runnables.jpg");
	item_Runnables->setIcon(0, Icon_Runnables);
	QWidget* runnablesPage = new RunnablePage();
	stackedWidget->addWidget(runnablesPage);
	(*navItemPageMap)[item_Runnables] = runnablesPage;

	//IRV
	QTreeWidgetItem *item_IRV = new QTreeWidgetItem(item_Component);
	item_IRV->setText(0, "IRV");
	QIcon Icon_IRV(":/images/images/IRV.jpg");
	item_IRV->setIcon(0, Icon_IRV);
	QWidget* irvPage = new IRVPage();
	stackedWidget->addWidget(irvPage);
	(*navItemPageMap)[item_IRV] = irvPage;

	//Parameters
	QTreeWidgetItem *item_Parameters = new QTreeWidgetItem(item_Component);
	item_Parameters->setText(0, "Parameters");
	QIcon Icon_Parameters(":/images/images/Parameters.jpg");
	item_Parameters->setIcon(0, Icon_Parameters);
	QWidget* parametersPage = new ParametersPage();
	stackedWidget->addWidget(parametersPage);
	(*navItemPageMap)[item_Parameters] = parametersPage;
}

void DefaultAUTOSARDictionaryBuilder::buildOtherPart() {
	QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//S-R Interfaces
	QTreeWidgetItem* item_SRInterfaces = new QTreeWidgetItem(rootItem);
	item_SRInterfaces->setText(0, "S-R Interfaces");
	QIcon Icon_SRInterfaces(":/images/images/SRInterface.jpg");
	item_SRInterfaces->setIcon(0, Icon_SRInterfaces);
	QWidget* srInterfacesPage = new SRInterfacesPage();
	stackedWidget->addWidget(srInterfacesPage);
	(*navItemPageMap)[item_SRInterfaces] = srInterfacesPage;
	buildSRInterfaces(item_SRInterfaces);


	//QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//M-S Interfaces
	QTreeWidgetItem *item_MSInterfaces = new QTreeWidgetItem(rootItem);
	item_MSInterfaces->setText(0, "M-S Interfaces");
	QIcon Icon_MSInterfaces(":/images/images/SRInterface.jpg");
	item_MSInterfaces->setIcon(0, Icon_MSInterfaces);
	QWidget* msInterfacesPage = new MSInterfacesPage();
	stackedWidget->addWidget(msInterfacesPage);
	(*navItemPageMap)[item_MSInterfaces] = msInterfacesPage;
	buildMSInterfaces(item_MSInterfaces);

	//QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//NV Interfaces
	QTreeWidgetItem *item_NVInterfaces = new QTreeWidgetItem(rootItem);
	item_NVInterfaces->setText(0, "NV Interfaces");
	QIcon Icon_NVInterfaces(":/images/images/SRInterface.jpg");
	item_NVInterfaces->setIcon(0, Icon_NVInterfaces);
	QWidget* nvInterfacesPage = new NVInterfacesPage();
	stackedWidget->addWidget(nvInterfacesPage);
	(*navItemPageMap)[item_NVInterfaces] = nvInterfacesPage;
	buildNVInterfaces(item_NVInterfaces);

	//QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//C-S Interfaces
	QTreeWidgetItem *item_CSInterfaces = new QTreeWidgetItem(rootItem);
	item_CSInterfaces->setText(0, "C-S Interfaces");
	QIcon Icon_CSInterfaces(":/images/images/SRInterface.jpg");
	item_CSInterfaces->setIcon(0, Icon_CSInterfaces);
	QWidget* csInterfacesPage = new CSInterfacesPage();
	stackedWidget->addWidget(csInterfacesPage);
	(*navItemPageMap)[item_CSInterfaces] = csInterfacesPage;
	buildCSInterfaces(item_CSInterfaces);

	//QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//Parameter Interfaces
	QTreeWidgetItem *item_ParameterInterfaces = new QTreeWidgetItem(rootItem);
	item_ParameterInterfaces->setText(0, "Parameter Interfaces");
	QIcon Icon_ParameterInterfaces(":/images/images/SRInterface.jpg");
	item_ParameterInterfaces->setIcon(0, Icon_ParameterInterfaces);
	QWidget* parameterInterfacesPage = new ParameterInterfacesPage();
	stackedWidget->addWidget(parameterInterfacesPage);
	(*navItemPageMap)[item_ParameterInterfaces] = parameterInterfacesPage;
	buildParameterInterfaces(item_ParameterInterfaces);

	//QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//Trigger Inteerfaces
	QTreeWidgetItem *item_TriggerInterfaces = new QTreeWidgetItem(rootItem);
	item_TriggerInterfaces->setText(0, "Trigger Interfaces");
	QIcon Icon_TriggerInterfaces(":/images/images/SRInterface.jpg");
	item_TriggerInterfaces->setIcon(0, Icon_TriggerInterfaces);
	QWidget* triggerInterfacesPage = new TriggerInterfacesPage();
	stackedWidget->addWidget(triggerInterfacesPage);
	(*navItemPageMap)[item_TriggerInterfaces] = triggerInterfacesPage;
	buildTriggerInterfaces(item_TriggerInterfaces);

	//QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//CompuMethods
	QTreeWidgetItem *item_CompuMethods = new QTreeWidgetItem(rootItem);
	item_CompuMethods->setText(0, "CompuMethods");
	QIcon Icon_CompuMethods(":/images/images/CompuMethods.jpg");
	item_CompuMethods->setIcon(0, Icon_CompuMethods);
	QWidget* compuMethodsPage = new CompuMethodsPage();
	stackedWidget->addWidget(compuMethodsPage);
	(*navItemPageMap)[item_CompuMethods] = compuMethodsPage;
	buildCompuMethods(item_CompuMethods);

	//QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//SwAddrMethods
	QTreeWidgetItem *item_SwAddrMethods = new QTreeWidgetItem(rootItem);
	item_SwAddrMethods->setText(0, "SwAddrMethods");
	QIcon Icon_SwAddrMethods(":/images/images/SwAddrMethods.jpg");
	item_SwAddrMethods->setIcon(0, Icon_SwAddrMethods);
	QWidget* swAddrMethodsPage = new SwAddrMethodsPage();
	stackedWidget->addWidget(swAddrMethodsPage);
	(*navItemPageMap)[item_SwAddrMethods] = swAddrMethodsPage;
	buildSwAddrMethods(item_SwAddrMethods);

	//QTreeWidgetItem* rootItem = navigationTree->topLevelItem(0);
	//XMLOptions
	QTreeWidgetItem *item_XMLOptions = new QTreeWidgetItem(rootItem);
	item_XMLOptions->setText(0, "XML Options");
	QIcon Icon_XMLOptions(":/images/images/XMLOptions.jpg");
	item_XMLOptions->setIcon(0, Icon_XMLOptions);
	QWidget* xmlOptionsPage = new XMLOptionsPage();
	stackedWidget->addWidget(xmlOptionsPage);
	(*navItemPageMap)[item_XMLOptions] = xmlOptionsPage;
}
QTreeWidget* DefaultAUTOSARDictionaryBuilder::getNavigation() {
	return this->navigationTree;
}

QStackedWidget* DefaultAUTOSARDictionaryBuilder::getStackedWidget() {
	return this->stackedWidget;
}

void DefaultAUTOSARDictionaryBuilder::buildSRInterfaces(QTreeWidgetItem *item)
{
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	SRInterfaces* srInterfaces = util4ConfigXML->getSRInterfaces();
	for (SenderReceiverInterface* srInterface : srInterfaces->getSenderReceiverInterfaces()) {
		//Interface
		QTreeWidgetItem *item_Interface = new QTreeWidgetItem(item);
		item_Interface->setText(0, QString::fromStdString(srInterface->getNAME()));
		QIcon Icon_In1_1s(":/images/images/In11s.jpg");
		item_Interface->setIcon(0, Icon_In1_1s);
		QWidget* srInterfacePage = new InterfacePage(srInterface=srInterface);
		stackedWidget->addWidget(srInterfacePage);
		(*navItemPageMap)[item_Interface] = srInterfacePage;

		//DataElements
		QTreeWidgetItem *item_DataElements = new QTreeWidgetItem(item_Interface);
		item_DataElements->setText(0, "DataElements");
		QIcon Icon_In1_1s_DataElements(":/images/images/DataElement.jpg");
		item_DataElements->setIcon(0, Icon_In1_1s_DataElements);
		QWidget* dataElementsPage = new DataElementsPage(srInterface->getdataElements());
		stackedWidget->addWidget(dataElementsPage);
		(*navItemPageMap)[item_DataElements] = dataElementsPage;


	}

	/*
	//In1_1s
	QTreeWidgetItem *item1_In1_1s = new QTreeWidgetItem(item);
	item1_In1_1s->setText(0, "In1_1s");
	QIcon Icon_In1_1s(":/images/images/In11s.jpg");
	item1_In1_1s->setIcon(0, Icon_In1_1s);
	//In1_1s_DataElements
	QTreeWidgetItem *item2_In1_1s_DataElements = new QTreeWidgetItem(item1_In1_1s);
	item2_In1_1s_DataElements->setText(0, "DataElements(In1_1s)");
	QIcon Icon_In1_1s_DataElements(":/images/images/DataElement.jpg");
	item2_In1_1s_DataElements->setIcon(0, Icon_In1_1s_DataElements);
	//In2_2s
	QTreeWidgetItem *item1_In2_2s = new QTreeWidgetItem(item);
	item1_In2_2s->setText(0, "In2_2s");
	QIcon Icon_In2_2s(":/images/images/In11s.jpg");
	item1_In2_2s->setIcon(0, Icon_In2_2s);
	//In2_2s_DataElements
	QTreeWidgetItem *item2_In2_2s_DataElements = new QTreeWidgetItem(item1_In2_2s);
	item2_In2_2s_DataElements->setText(0, "DataElements(In2_2s)");
	QIcon Icon_In2_2s_DataElements(":/images/images/DataElement.jpg");
	item2_In2_2s_DataElements->setIcon(0, Icon_In2_2s_DataElements);
	//Out1
	QTreeWidgetItem *item1_Out1 = new QTreeWidgetItem(item);
	item1_Out1->setText(0, "Out1");
	QIcon Icon_Out1(":/images/images/In11s.jpg");
	item1_Out1->setIcon(0, Icon_Out1);
	//Out1_DataElements
	QTreeWidgetItem *item2_Out1_DataElements = new QTreeWidgetItem(item1_Out1);
	item2_Out1_DataElements->setText(0, "DataElements(Out1)");
	QIcon Icon_Out1_DataElements(":/images/images/DataElement.jpg");
	item2_Out1_DataElements->setIcon(0, Icon_Out1_DataElements);
	//Out2
	QTreeWidgetItem *item1_Out2 = new QTreeWidgetItem(item);
	item1_Out2->setText(0, "Out2");
	QIcon Icon_Out2(":/images/images/In11s.jpg");
	item1_Out2->setIcon(0, Icon_Out2);
	//Out2_DataElements
	QTreeWidgetItem *item2_Out2_DataElements = new QTreeWidgetItem(item1_Out2);
	item2_Out2_DataElements->setText(0, "DataElements(Out2)");
	QIcon Icon_Out2_DataElements(":/images/images/DataElement.jpg");
	item2_Out2_DataElements->setIcon(0, Icon_Out2_DataElements);
	*/
}

void DefaultAUTOSARDictionaryBuilder::buildMSInterfaces(QTreeWidgetItem *item)
{

}

void DefaultAUTOSARDictionaryBuilder::buildNVInterfaces(QTreeWidgetItem *item)
{

}

void DefaultAUTOSARDictionaryBuilder::buildCSInterfaces(QTreeWidgetItem *item)
{
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	CSInterfaces* csInterfaces = util4ConfigXML->getCSInterfaces();
	for (ClientServerInterface* csInterface : csInterfaces->getClientServerInterfaces()) {
		//Interface
		QTreeWidgetItem *item_Interface = new QTreeWidgetItem(item);
		item_Interface->setText(0, QString::fromStdString(csInterface->getNAME()));
		QIcon Icon_In1_1s(":/images/images/CSInterface.jpg");
		item_Interface->setIcon(0, Icon_In1_1s);
		QWidget* csInterfacePage = new InterfacePage(csInterface);
		stackedWidget->addWidget(csInterfacePage);
		(*navItemPageMap)[item_Interface] = csInterfacePage;

		//Operations
		QTreeWidgetItem *item_Operations = new QTreeWidgetItem(item_Interface);
		item_Operations->setText(0, "Operations");
		QIcon Icon_In1_1s_Operations(":/images/images/operations.jpg");
		item_Operations->setIcon(0, Icon_In1_1s_Operations);
		
		QWidget* operationsPage = new OperationsPage(csInterface->getOperations());
		stackedWidget->addWidget(operationsPage);
		(*navItemPageMap)[item_Operations] = operationsPage;
		buildOperation(item_Operations,csInterface->getOperations());
	}

}

void DefaultAUTOSARDictionaryBuilder::buildOperation(QTreeWidgetItem *item, Operations* operations) {
	for (OperationPrototype* operationPrototype : operations->getOperationPrototypes()) {
		//OperationPrototype
		QTreeWidgetItem *item_operation = new QTreeWidgetItem(item);
		item_operation->setText(0, QString::fromStdString(operationPrototype->getNAME()));
		QIcon icon_operation(":/images/images/operations.jpg");
		item_operation->setIcon(0,icon_operation);

		QWidget* operationPrototypePage = new InterfacePage(operationPrototype);
		stackedWidget->addWidget(operationPrototypePage);
		(*navItemPageMap)[item_operation] = operationPrototypePage;

		//Arguments
		QTreeWidgetItem *item_Arguments = new QTreeWidgetItem(item_operation);
		item_Arguments->setText(0,"Arguments");
		QIcon icon_item_arguments(":/images/images/arguments.jpg");
		item_Arguments->setIcon(0,icon_item_arguments);
		
		QWidget* argumentsPage = new ArgumentsPage(operationPrototype->getArguments());
		stackedWidget->addWidget(argumentsPage);
		(*navItemPageMap)[item_Arguments] = argumentsPage;


	}
}

/*
void DefaultAUTOSARDictionaryBuilder::buildArguments(QTreeWidgetItem * item, Arguments * arguments)
{

}
*/



void DefaultAUTOSARDictionaryBuilder::buildParameterInterfaces(QTreeWidgetItem *item)
{

}

void DefaultAUTOSARDictionaryBuilder::buildTriggerInterfaces(QTreeWidgetItem *item)
{

}

void DefaultAUTOSARDictionaryBuilder::buildCompuMethods(QTreeWidgetItem *item)
{

}

void DefaultAUTOSARDictionaryBuilder::buildSwAddrMethods(QTreeWidgetItem *item)
{

}

/*
QWidget * DefaultAUTOSARDictionaryBuilder::buildRootPage()
{
	
	Ui::UI4AUTOSARDictionary *ui4AUTOSARDictionary = new Ui::UI4AUTOSARDictionary();
	QDialog* temp = new QDialog();
	ui4AUTOSARDictionary->setupUi(temp);
	return ui4AUTOSARDictionary->page;
	
	QWidget* page = new QWidget();
	page->setObjectName(QString::fromUtf8("rootPage"));
	QVBoxLayout *layout = new QVBoxLayout(page);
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
	textEdit->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Expanding);

	
	//QVBoxLayout *layoutSpacer = new QVBoxLayout();

	//QLabel *label = new QLabel("This is a label.");
	//label->setStyleSheet("border: 1px solid black;");

	//layoutSpacer->addWidget(label); // 使用标签代替表格
	
	//spacer->setLayout(layoutSpacer);

	layout->addWidget(textEdit);
	layout->addWidget(spacer);

	page->setLayout(layout);
	
	
	QWidget* verticalLayoutWidget = new QWidget(page);
	verticalLayoutWidget->setObjectName(QString::fromUtf8("verticalLayoutWidget"));
	verticalLayoutWidget->setGeometry(QRect(30, 325, 331, 221));
	QVBoxLayout* verticalLayout_2 = new QVBoxLayout(verticalLayoutWidget);
	verticalLayout_2->setSpacing(6);
	verticalLayout_2->setContentsMargins(11, 11, 11, 11);
	verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
	verticalLayout_2->setContentsMargins(0, 0, 0, 0);
	QLabel* label_4 = new QLabel(verticalLayoutWidget);
	label_4->setObjectName(QString::fromUtf8("label_4"));
	label_4->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_4);

	QLabel* label_15 = new QLabel(verticalLayoutWidget);
	label_15->setObjectName(QString::fromUtf8("label_15"));
	label_15->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_15);

	QLabel* label_27 = new QLabel(verticalLayoutWidget);
	label_27->setObjectName(QString::fromUtf8("label_27"));
	label_27->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_27);

	QLabel* label_29 = new QLabel(verticalLayoutWidget);
	label_29->setObjectName(QString::fromUtf8("label_29"));
	label_29->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_29);

	QLabel* label_30 = new QLabel(verticalLayoutWidget);
	label_30->setObjectName(QString::fromUtf8("label_30"));
	label_30->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_30);

	QLabel* label_31 = new QLabel(verticalLayoutWidget);
	label_31->setObjectName(QString::fromUtf8("label_31"));
	label_31->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_31);

	QLabel* label_32 = new QLabel(verticalLayoutWidget);
	label_32->setObjectName(QString::fromUtf8("label_32"));
	label_32->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_32);

	QLabel* label_33 = new QLabel(verticalLayoutWidget);
	label_33->setObjectName(QString::fromUtf8("label_33"));
	label_33->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_33);

	QLabel* label_34 = new QLabel(verticalLayoutWidget);
	label_34->setObjectName(QString::fromUtf8("label_34"));
	label_34->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_34);

	QLabel* label_35 = new QLabel(verticalLayoutWidget);
	label_35->setObjectName(QString::fromUtf8("label_35"));
	label_35->setStyleSheet(QString::fromUtf8("font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_2->addWidget(label_35);

	QWidget* verticalLayoutWidget_2 = new QWidget(page);
	verticalLayoutWidget_2->setObjectName(QString::fromUtf8("verticalLayoutWidget_2"));
	verticalLayoutWidget_2->setGeometry(QRect(358, 325, 131, 221));
	QVBoxLayout* verticalLayout_4 = new QVBoxLayout(verticalLayoutWidget_2);
	verticalLayout_4->setSpacing(6);
	verticalLayout_4->setContentsMargins(11, 11, 11, 11);
	verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
	verticalLayout_4->setContentsMargins(0, 0, 0, 0);
	QLabel* label_AtomicComponents = new QLabel(verticalLayoutWidget_2);
	label_AtomicComponents->setObjectName(QString::fromUtf8("label_AtomicComponents"));
	QFont font;
	font.setFamily(QString::fromUtf8("Adobe Devanagari"));
	font.setPointSize(8);
	font.setBold(false);
	font.setItalic(false);
	font.setUnderline(true);
	font.setWeight(50);
	label_AtomicComponents->setFont(font);
	label_AtomicComponents->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_AtomicComponents);

	QLabel* label_SRInterfaces = new QLabel(verticalLayoutWidget_2);
	label_SRInterfaces->setObjectName(QString::fromUtf8("label_SRInterfaces"));
	label_SRInterfaces->setFont(font);
	label_SRInterfaces->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_SRInterfaces);

	QLabel* label_MSInterfaces = new QLabel(verticalLayoutWidget_2);
	label_MSInterfaces->setObjectName(QString::fromUtf8("label_MSInterfaces"));
	label_MSInterfaces->setFont(font);
	label_MSInterfaces->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_MSInterfaces);

	QLabel* label_CSInterfaces = new QLabel(verticalLayoutWidget_2);
	label_CSInterfaces->setObjectName(QString::fromUtf8("label_CSInterfaces"));
	label_CSInterfaces->setFont(font);
	label_CSInterfaces->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_CSInterfaces);

	QLabel* label_NVInterfaces = new QLabel(verticalLayoutWidget_2);
	label_NVInterfaces->setObjectName(QString::fromUtf8("label_NVInterfaces"));
	label_NVInterfaces->setFont(font);
	label_NVInterfaces->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_NVInterfaces);

	QLabel* label_ParameterInterfaces = new QLabel(verticalLayoutWidget_2);
	label_ParameterInterfaces->setObjectName(QString::fromUtf8("label_ParameterInterfaces"));
	label_ParameterInterfaces->setFont(font);
	label_ParameterInterfaces->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_ParameterInterfaces);

	QLabel* label_TriggerInterfaces = new QLabel(verticalLayoutWidget_2);
	label_TriggerInterfaces->setObjectName(QString::fromUtf8("label_TriggerInterfaces"));
	label_TriggerInterfaces->setFont(font);
	label_TriggerInterfaces->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_TriggerInterfaces);

	QLabel* label_CompuMethonds = new QLabel(verticalLayoutWidget_2);
	label_CompuMethonds->setObjectName(QString::fromUtf8("label_CompuMethonds"));
	label_CompuMethonds->setFont(font);
	label_CompuMethonds->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_CompuMethonds);

	QLabel* label_SwAddrMethods = new QLabel(verticalLayoutWidget_2);
	label_SwAddrMethods->setObjectName(QString::fromUtf8("label_SwAddrMethods"));
	label_SwAddrMethods->setFont(font);
	label_SwAddrMethods->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_SwAddrMethods);

	QLabel* label_XMLOptions = new QLabel(verticalLayoutWidget_2);
	label_XMLOptions->setObjectName(QString::fromUtf8("label_XMLOptions"));
	label_XMLOptions->setFont(font);
	label_XMLOptions->setStyleSheet(QString::fromUtf8("color: rgb(0, 0, 255);font: 7pt \"Adobe Devanagari\";"));

	verticalLayout_4->addWidget(label_XMLOptions);

	QFrame* line = new QFrame(page);
	line->setObjectName(QString::fromUtf8("line"));
	line->setGeometry(QRect(80, 300, 401, 20));
	line->setFrameShape(QFrame::HLine);
	line->setFrameShadow(QFrame::Sunken);
	QFrame* line_3 = new QFrame(page);
	line_3->setObjectName(QString::fromUtf8("line_3"));
	line_3->setGeometry(QRect(470, 310, 20, 241));
	line_3->setFrameShape(QFrame::VLine);
	line_3->setFrameShadow(QFrame::Sunken);
	QFrame* line_4 = new QFrame(page);
	line_4->setObjectName(QString::fromUtf8("line_4"));
	line_4->setGeometry(QRect(20, 540, 461, 20));
	line_4->setFrameShape(QFrame::HLine);
	line_4->setFrameShadow(QFrame::Sunken);
	QFrame* line_5 = new QFrame(page);
	line_5->setObjectName(QString::fromUtf8("line_5"));
	line_5->setGeometry(QRect(10, 310, 20, 241));
	line_5->setFrameShape(QFrame::VLine);
	line_5->setFrameShadow(QFrame::Sunken);
	QFrame* line_6 = new QFrame(page);
	line_6->setObjectName(QString::fromUtf8("line_6"));
	line_6->setGeometry(QRect(20, 290, 20, 41));
	line_6->setFrameShape(QFrame::HLine);
	line_6->setFrameShadow(QFrame::Sunken);
	QLabel* label_Tips = new QLabel(page);
	label_Tips->setObjectName(QString::fromUtf8("label_Tips"));
	label_Tips->setGeometry(QRect(50, 300, 54, 16));
	label_Tips->setStyleSheet(QString::fromUtf8("font: 10pt \"Adobe Devanagari\";"));



	label_4->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configure atomic components, go to:", nullptr));
	label_15->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configure sender-receiver interfaces, go to:", nullptr));
	label_27->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configuration mode-switch interfaces, go to:", nullptr));
	label_29->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configuration client-server interfaces, go to:", nullptr));
	label_30->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configuraion nonvolatile data interfaces, go to:", nullptr));
	label_31->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configuration parameter interfaces, go to:", nullptr));
	label_32->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configuration trigger interfaces, go to:", nullptr));
	label_33->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configuration CompuMethods, go to:", nullptr));
	label_34->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configure SwAddrMethods, go to:", nullptr));
	label_35->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "To view or configurate ARXML options, go to:", nullptr));
	label_AtomicComponents->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "AtomicComponents", nullptr));
	label_SRInterfaces->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "S-R Interfaces", nullptr));
	label_MSInterfaces->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "M-S Interfaces", nullptr));
	label_CSInterfaces->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "C-S Interfaces", nullptr));
	label_NVInterfaces->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "NV Interfaces", nullptr));
	label_ParameterInterfaces->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "Parameter Interfaces", nullptr));
	label_TriggerInterfaces->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "Trigger Interfaces", nullptr));
	label_CompuMethonds->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "CompuMethods", nullptr));
	label_SwAddrMethods->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "SwAddrMethods", nullptr));
	label_XMLOptions->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "XML Options", nullptr));
	label_Tips->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "Tips", nullptr));
	
	
	return page;
	
}

SimplePage * DefaultAUTOSARDictionaryBuilder::buildAtomicComponentsPage()
{
	SimplePage* atomicComponentsPage = new SimplePage();
	atomicComponentsPage->lineEdit->setText(QCoreApplication::translate("UI4AUTOSARDictionary", "AtomicComponent", nullptr));
	return atomicComponentsPage;
}

QWidget * DefaultAUTOSARDictionaryBuilder::buildComponentPage()
{
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	AUTOSARBean& autosarBean = util4ConfigXML->getAUTOSARInstance();
	QString componentName = QString::fromStdString(autosarBean.getAUTOSARDictionary()->getAtomicComponents()->getSwcComponent()->getNAME());
	QString componentType = QString::fromStdString(autosarBean.getAUTOSARDictionary()->getAtomicComponents()->getSwcComponent()->getKIND());
	QString internalBehaviorQualifiedName = QString::fromStdString(autosarBean.getAUTOSARDictionary()->getAtomicComponents()->getSwcComponent()->getComponentXMLOptions()->getIntervalBehaviorQualifiedName());
	QString implementationQualifiedName = QString::fromStdString(autosarBean.getAUTOSARDictionary()->getAtomicComponents()->getSwcComponent()->getComponentXMLOptions()->getImplementationQualifiedName());
	QString package = QString::fromStdString(autosarBean.getAUTOSARDictionary()->getAtomicComponents()->getSwcComponent()->getComponentXMLOptions()->getPackage());
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildReceiverPortsPage()
{

	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildSenderPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildSenderReceiverPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildModeReceiverPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildModeSenderPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildClientPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildServerPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildNvReceiverPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildNvSenderPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildNvSenderReceiverPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildParameterReceiverPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildTriggerReceiverPortsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildRunnablesPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildIRVPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildParametersPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildSRInterfacesPage()
{
	return nullptr;
}

QWidget * DefaultAUTOSARDictionaryBuilder::buildInterfacePage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildDataElementsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildMSInterfacesPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildNVInterfacesPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildCSInterfacesPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildParameterInterfacesPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildTriggerInterfacesPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildCompuMethodsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildSwAddrMethodsPage()
{
	return nullptr;
}

DetailPage * DefaultAUTOSARDictionaryBuilder::buildXMLOptionsPage()
{
	return nullptr;
}

*/
