#include "ui_AUTOSARDictionaryDlg.h"
#include "AUTOSARDictionaryDlg.h"

#include<QListWidget>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QStandardItemModel>
#include<QPushButton>
#include<QLabel>
#include<QTreeWidget>
#include<QHeaderView>
#include<QStackedWidget>
#include<QDebug>
#include <QTabWidget>
#include <QMessageBox>

#include <iostream>
#include <fstream>
#include "stdlib.h"
#include <direct.h>

#include "utils.h"
#include "tinyxml2.h"
#include "autosar_configuration_class.h"
#include "MyMainWindow.h"
#include "DictionaryMediator.h"
#include "DictionaryAddPorts.h"
#include "MappingsSWComponent.h"
#include "MediumSWC.h"
#include "Util4ConfigXML.h"

AUTOSARDictionaryDlg::AUTOSARDictionaryDlg(QWidget *parent)
	: QDialog(parent),
	ui(new Ui::UI4AUTOSARDictionary)
{
	//AUTOSARBlocksetPlugin* __AUTOSARBlocksetPlugin = new AUTOSARBlocksetPlugin();
	//connect(__AUTOSARBlocksetPlugin, &AUTOSARBlocksetPlugin::_Done, this, &AUTOSARDictionaryDlg::Preload);


	//Preload();

}

AUTOSARDictionaryDlg::~AUTOSARDictionaryDlg() {}

//获取xml全局变量，进行xml配置文件值的预加载
void AUTOSARDictionaryDlg::Preload()
{
	autosar = new AUTOSAR();

	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	string xmlConfigPath = util4ConfigXML->getWorkPath() + "/" + util4ConfigXML->getNameXmlConfiguration();
	autosar->loadFile(xmlConfigPath);
	//autosar->loadFile("C:\\Users\\ASUS\\Documents\\MWORKS\\autosar_swc_configuration.xml");

	model_name = QString::fromStdString(autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getNAME());//加了.at(0)
	//进行SRInterfaces的设置
	SRInterfaces_list = autosar->getAUTOSARDictionary().at(0)->getInterfaces()->getSRInterfaces()->getSenderReceiverInterfaces();//加了.at(0)
	if (!SRInterfaces_list.empty())
	{
		//In11s
		for (auto SRInterfaces_element : SRInterfaces_list)
		{
			umap_SRid_SRname.insert(pair<std::string, std::string>(SRInterfaces_element->getID(), SRInterfaces_element->getNAME()));
			umap_SRname_SRid.insert(pair<std::string, std::string>(SRInterfaces_element->getNAME(), SRInterfaces_element->getID()));
			SR_names.push_back(QString::fromStdString(SRInterfaces_element->getNAME()));


			vector<VariableDataPrototype*>VariableDataPrototype_list = SRInterfaces_element->getdataElements()->getVariableDataPrototypes();
			vector<string> SRDEnames;
			vector<string> SRDEids;
			//DE
			for (auto VariableDataPrototype_element : VariableDataPrototype_list)
			{
				umap_SRDEid_SRDEname.insert(pair<std::string, std::string>(VariableDataPrototype_element->getID(), VariableDataPrototype_element->getNAME()));
				umap_SRDEname_SRDEid.insert(pair<std::string, std::string>(VariableDataPrototype_element->getNAME(), VariableDataPrototype_element->getID()));
				SRDEids.push_back(VariableDataPrototype_element->getID());
				SRDEnames.push_back(VariableDataPrototype_element->getNAME());
			}
			umap_SRid_SRDEids.insert(pair<std::string, vector<string>>(SRInterfaces_element->getID(), SRDEids));
			umap_SRname_SRDEnames.insert(pair<std::string, vector<string>>(SRInterfaces_element->getNAME(), SRDEnames));
		}
	}

	//加了.at(0)
	ReceiverPortPrototypes_List = autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getReceiverPorts()->getReceiverPortPrototypes();
	SenderPortPrototypes_List = autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getSenderPorts()->getSenderPortPrototypes();
	RunnableEntity_List = autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getRunnables()->getRunnableEntities();
	VariableDataPrototypes_List = autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getIRV()->getIRVS()->getVariableDataPrototypes();//IRV
	SwAddrMethods_List = autosar->getAUTOSARDictionary().at(0)->getMethods()->getSwAddrMethods()->getSwAddrMethodPrototypes();
	get_XMLOptions = autosar->getAUTOSARDictionary().at(0)->getXMLOptions();
	//

	SR_write_flg = 0; RP_write_flg = 0; SP_write_flg = 0; Runnables_write_flg = 0; IRV_write_flg = 0; SwAM_write_flg = 0;	
	
	//测试
	//std::vector<std::string>tmp_period;
	//for (auto ReceiverPortPrototypes_ele : ReceiverPortPrototypes_List)
	//{
	//	tmp_period.push_back(ReceiverPortPrototypes_ele->getPeriod()->getValue());
	//}

	//Mappings
	get_Mappings_InportPrototype_List = autosar->getCodeMappings().at(0)->getInports()->getInportPrototypes();//.at(0)
	for (auto get_Mappings_InportPrototype_element : get_Mappings_InportPrototype_List)
	{
		umap_mappings_Inports_Source_RPrefID.insert(pair<std::string, std::string>(get_Mappings_InportPrototype_element->getSource()->getValue(), get_Mappings_InportPrototype_element->getRECEIVED_PORT_REF_ID()));
	}
	get_Mappings_OutportPrototype_List = autosar->getCodeMappings().at(0)->getOutports()->getOutportPrototypes();//.at(0)
	for (auto get_Mappings_OutportPrototype_element : get_Mappings_OutportPrototype_List)
	{
		umap_mappings_Outports_Source_SPrefID.insert(pair<std::string, std::string>(get_Mappings_OutportPrototype_element->getSource()->getValue(), get_Mappings_OutportPrototype_element->getSENDER_PORT_REF_ID()));
	}
	get_Mappings_DataTransferPrototype_List = autosar->getCodeMappings().at(0)->getDataTransfers()->getDataTransferPrototypes();//.at(0)
	for (auto get_Mappings_DataTransferPrototype_element : get_Mappings_DataTransferPrototype_List)
	{
		umap_mappings_DataTransfers_Source_IRVrefID.insert(pair<std::string, std::string>(get_Mappings_DataTransferPrototype_element->getSource()->getValue(), get_Mappings_DataTransferPrototype_element->getIRV_REF_ID()));
	}
	
	SetUpUI();

	InitConnections();

	XML_LoadAll();

	receive_Access_Entities();
}

void AUTOSARDictionaryDlg::receive_Access_Entities()
{
	RunnableEntity_nameConnectComClass_list_list = MediumSWC::getInstance().get_RunnableEntity_nameConnectComClass_list_list();
	RunnableEntity_isInDirection_list_list = MediumSWC::getInstance().get_RunnableEntity_isInDirection_list_list();

	//保证该函数执行后，才进行LoadAll()
	emit receive_Access_Entities_Done();
}

//UI初始化
void AUTOSARDictionaryDlg::SetUpUI()
{
	ui->setupUi(this);
	//把默认的"?"改为“最小化”、“最大化”
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

	menuTreeWidget_Dictionary = new QTreeWidget(this);//// 创建左侧菜单栏
	menuTreeWidget_Dictionary->setColumnCount(1);
	menuTreeWidget_Dictionary->header()->setHidden(true);// 隐藏QTreeWidget的列标题
	menuTreeWidget_Dictionary->setFixedWidth(220);
	QVBoxLayout *mainLayout = new QVBoxLayout(this);
	mainLayout->setContentsMargins(0, 0, 0, 0);
	mainLayout->addWidget(menuTreeWidget_Dictionary);
	mainLayout->setStretch(0, 1);// 设置布局管理器的伸展因子，以确保左侧菜单栏的高度始终与窗口高度相同

	QTreeWidgetItem *rootItem_CIAUTOSAR = new QTreeWidgetItem(menuTreeWidget_Dictionary);// 添加根节点
	rootItem_CIAUTOSAR->setText(0, "AUTOSAR");
	QIcon rootIcon_CIAUTOSAR(":/images/images/CIAUTOSAR.jpg");
	rootItem_CIAUTOSAR->setIcon(0, rootIcon_CIAUTOSAR);

	//AtomicComponents
	QTreeWidgetItem *item1_AtomicComponents = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_AtomicComponents->setText(0, "AtomicComponents");
	QIcon Icon_AtomicComponents(":/images/images/AtomicComponents.jpg");
	item1_AtomicComponents->setIcon(0, Icon_AtomicComponents);
	//test
	QTreeWidgetItem *item2_test = new QTreeWidgetItem(item1_AtomicComponents);
	item2_test->setText(0, model_name);
	QIcon Icon_test(":/images/images/test.jpg");
	item2_test->setIcon(0, Icon_test);

	//ReceiverPorts
	QTreeWidgetItem *item3_ReceiverPorts = new QTreeWidgetItem(item2_test);
	item3_ReceiverPorts->setText(0, "ReceiverPorts");
	QIcon Icon_ReceiverPorts(":/images/images/ReceiverPorts.jpg");
	item3_ReceiverPorts->setIcon(0, Icon_ReceiverPorts);
	//SenderPorts
	QTreeWidgetItem *item3_SenderPorts = new QTreeWidgetItem(item2_test);
	item3_SenderPorts->setText(0, "SenderPorts");
	QIcon Icon_SenderPorts(":/images/images/SenderPorts.jpg");
	item3_SenderPorts->setIcon(0, Icon_SenderPorts);
	//SenderReceiverPorts
	QTreeWidgetItem *item3_SenderReceiverPorts = new QTreeWidgetItem(item2_test);
	item3_SenderReceiverPorts->setText(0, "SenderReceiverPorts");
	QIcon Icon_SenderReceiverPorts(":/images/images/SenderReceiverPorts.jpg");
	item3_SenderReceiverPorts->setIcon(0, Icon_SenderReceiverPorts);
	//ModeReceiverPorts
	QTreeWidgetItem *item3_ModeReceiverPorts = new QTreeWidgetItem(item2_test);
	item3_ModeReceiverPorts->setText(0, "ModeReceiverPorts");
	QIcon Icon_ModeReceiverPorts(":/images/images/ModeReceiverPorts.jpg");
	item3_ModeReceiverPorts->setIcon(0, Icon_ModeReceiverPorts);
	//ModeSenderPorts
	QTreeWidgetItem *item3_ModeSenderPorts = new QTreeWidgetItem(item2_test);
	item3_ModeSenderPorts->setText(0, "ModeSenderPorts");
	QIcon Icon_ModeSenderPorts(":/images/images/ModeSenderPorts.jpg");
	item3_ModeSenderPorts->setIcon(0, Icon_ModeSenderPorts);
	//ClientPorts
	QTreeWidgetItem *item3_ClientPorts = new QTreeWidgetItem(item2_test);
	item3_ClientPorts->setText(0, "ClientPorts");
	QIcon Icon_ClientPorts(":/images/images/ClientPorts.jpg");
	item3_ClientPorts->setIcon(0, Icon_ClientPorts);
	//ServerPorts
	QTreeWidgetItem *item3_ServerPorts = new QTreeWidgetItem(item2_test);
	item3_ServerPorts->setText(0, "ServerPorts");
	QIcon Icon_ServerPorts(":/images/images/ServerPorts.jpg");
	item3_ServerPorts->setIcon(0, Icon_ServerPorts);
	//NvReceiverPorts
	QTreeWidgetItem *item3_NvReceiverPorts = new QTreeWidgetItem(item2_test);
	item3_NvReceiverPorts->setText(0, "NvReceiverPorts");
	QIcon Icon_NvReceiverPorts(":/images/images/NvReceiverPorts.jpg");
	item3_NvReceiverPorts->setIcon(0, Icon_NvReceiverPorts);
	//NvSenderPorts
	QTreeWidgetItem *item3_NvSenderPorts = new QTreeWidgetItem(item2_test);
	item3_NvSenderPorts->setText(0, "NvSenderPorts");
	QIcon Icon_NvSenderPorts(":/images/images/NvSenderPorts.jpg");
	item3_NvSenderPorts->setIcon(0, Icon_NvSenderPorts);
	//NvSenderReceiverPorts
	QTreeWidgetItem *item3_NvSenderReceiverPorts = new QTreeWidgetItem(item2_test);
	item3_NvSenderReceiverPorts->setText(0, "NvSenderReceiverPorts");
	QIcon Icon_NvSenderReceiverPorts(":/images/images/NvSenderReceiverPorts.jpg");
	item3_NvSenderReceiverPorts->setIcon(0, Icon_NvSenderReceiverPorts);
	//ParameterReceiverPorts
	QTreeWidgetItem *item3_ParameterReceiverPorts = new QTreeWidgetItem(item2_test);
	item3_ParameterReceiverPorts->setText(0, "ParameterReceiverPorts");
	QIcon Icon_ParameterReceiverPorts(":/images/images/ParameterReceiverPorts.jpg");
	item3_ParameterReceiverPorts->setIcon(0, Icon_ParameterReceiverPorts);
	//TriggerReceiverPorts
	QTreeWidgetItem *item3_TriggerReceiverPorts = new QTreeWidgetItem(item2_test);
	item3_TriggerReceiverPorts->setText(0, "TriggerReceiverPorts");
	QIcon Icon_TriggerReceiverPorts(":/images/images/TriggerReceiverPorts.jpg");
	item3_TriggerReceiverPorts->setIcon(0, Icon_TriggerReceiverPorts);
	//Runnables
	QTreeWidgetItem *item3_Runnables = new QTreeWidgetItem(item2_test);
	item3_Runnables->setText(0, "Runnables");
	QIcon Icon_Runnables(":/images/images/Runnables.jpg");
	item3_Runnables->setIcon(0, Icon_Runnables);
	//IRV
	QTreeWidgetItem *item3_IRV = new QTreeWidgetItem(item2_test);
	item3_IRV->setText(0, "IRV");
	QIcon Icon_IRV(":/images/images/IRV.jpg");
	item3_IRV->setIcon(0, Icon_IRV);
	//Parameters
	QTreeWidgetItem *item3_Parameters = new QTreeWidgetItem(item2_test);
	item3_Parameters->setText(0, "Parameters");
	QIcon Icon_Parameters(":/images/images/Parameters.jpg");
	item3_Parameters->setIcon(0, Icon_Parameters);

	//S-R Interfaces
	item1_SRInterfaces = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_SRInterfaces->setText(0, "S-R Interfaces");
	QIcon Icon_SRInterfaces(":/images/images/SRInterface.jpg");
	item1_SRInterfaces->setIcon(0, Icon_SRInterfaces);
	//In1_1s
	QTreeWidgetItem *item1_In1_1s = new QTreeWidgetItem(item1_SRInterfaces);
	item1_In1_1s->setText(0, "In1_1s");
	QIcon Icon_In1_1s(":/images/images/In11s.jpg");
	item1_In1_1s->setIcon(0, Icon_In1_1s);
	//In1_1s_DataElements
	QTreeWidgetItem *item2_In1_1s_DataElements = new QTreeWidgetItem(item1_In1_1s);
	item2_In1_1s_DataElements->setText(0, "DataElements(In1_1s)");
	QIcon Icon_In1_1s_DataElements(":/images/images/DataElement.jpg");
	item2_In1_1s_DataElements->setIcon(0, Icon_In1_1s_DataElements);
	//In2_2s
	QTreeWidgetItem *item1_In2_2s = new QTreeWidgetItem(item1_SRInterfaces);
	item1_In2_2s->setText(0, "In2_2s");
	QIcon Icon_In2_2s(":/images/images/In11s.jpg");
	item1_In2_2s->setIcon(0, Icon_In2_2s);
	//In2_2s_DataElements
	QTreeWidgetItem *item2_In2_2s_DataElements = new QTreeWidgetItem(item1_In2_2s);
	item2_In2_2s_DataElements->setText(0, "DataElements(In2_2s)");
	QIcon Icon_In2_2s_DataElements(":/images/images/DataElement.jpg");
	item2_In2_2s_DataElements->setIcon(0, Icon_In2_2s_DataElements);
	//Out1
	QTreeWidgetItem *item1_Out1 = new QTreeWidgetItem(item1_SRInterfaces);
	item1_Out1->setText(0, "Out1");
	QIcon Icon_Out1(":/images/images/In11s.jpg");
	item1_Out1->setIcon(0, Icon_Out1);
	//Out1_DataElements
	QTreeWidgetItem *item2_Out1_DataElements = new QTreeWidgetItem(item1_Out1);
	item2_Out1_DataElements->setText(0, "DataElements(Out1)");
	QIcon Icon_Out1_DataElements(":/images/images/DataElement.jpg");
	item2_Out1_DataElements->setIcon(0, Icon_Out1_DataElements);
	//Out2
	QTreeWidgetItem *item1_Out2 = new QTreeWidgetItem(item1_SRInterfaces);
	item1_Out2->setText(0, "Out2");
	QIcon Icon_Out2(":/images/images/In11s.jpg");
	item1_Out2->setIcon(0, Icon_Out2);
	//Out2_DataElements
	QTreeWidgetItem *item2_Out2_DataElements = new QTreeWidgetItem(item1_Out2);
	item2_Out2_DataElements->setText(0, "DataElements(Out2)");
	QIcon Icon_Out2_DataElements(":/images/images/DataElement.jpg");
	item2_Out2_DataElements->setIcon(0, Icon_Out2_DataElements);

	//M-S Interfaces
	QTreeWidgetItem *item1_MSInterfaces = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_MSInterfaces->setText(0, "M-S Interfaces");
	QIcon Icon_MSInterfaces(":/images/images/SRInterface.jpg");
	item1_MSInterfaces->setIcon(0, Icon_MSInterfaces);
	//NV Interfaces
	QTreeWidgetItem *item1_NVInterfaces = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_NVInterfaces->setText(0, "NV Interfaces");
	QIcon Icon_NVInterfaces(":/images/images/SRInterface.jpg");
	item1_NVInterfaces->setIcon(0, Icon_NVInterfaces);
	//C-S Interfaces
	QTreeWidgetItem *item1_CSInterfaces = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_CSInterfaces->setText(0, "C-S Interfaces");
	QIcon Icon_CSInterfaces(":/images/images/SRInterface.jpg");
	item1_CSInterfaces->setIcon(0, Icon_CSInterfaces);
	//Parameter Interfaces
	QTreeWidgetItem *item1_ParameterInterfaces = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_ParameterInterfaces->setText(0, "Parameter Interfaces");
	QIcon Icon_ParameterInterfaces(":/images/images/SRInterface.jpg");
	item1_ParameterInterfaces->setIcon(0, Icon_ParameterInterfaces);
	//Trigger Inteerfaces
	QTreeWidgetItem *item1_TriggerInterfaces = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_TriggerInterfaces->setText(0, "Trigger Interfaces");
	QIcon Icon_TriggerInterfaces(":/images/images/SRInterface.jpg");
	item1_TriggerInterfaces->setIcon(0, Icon_TriggerInterfaces);
	//CompuMethods
	QTreeWidgetItem *item1_CompuMethods = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_CompuMethods->setText(0, "CompuMethods");
	QIcon Icon_CompuMethods(":/images/images/CompuMethods.jpg");
	item1_CompuMethods->setIcon(0, Icon_CompuMethods);
	//SwAddrMethods
	QTreeWidgetItem *item1_SwAddrMethods = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_SwAddrMethods->setText(0, "SwAddrMethods");
	QIcon Icon_SwAddrMethods(":/images/images/SwAddrMethods.jpg");
	item1_SwAddrMethods->setIcon(0, Icon_SwAddrMethods);
	//XMLOptions
	QTreeWidgetItem *item1_XMLOptions = new QTreeWidgetItem(rootItem_CIAUTOSAR);
	item1_XMLOptions->setText(0, "XML Options");
	QIcon Icon_XMLOptions(":/images/images/XMLOptions.jpg");
	item1_XMLOptions->setIcon(0, Icon_XMLOptions);

	//翻页
	ui->stackedWidget->setCurrentIndex(0);

	rootItem_CIAUTOSAR->setExpanded(true);//展开根目录
}
//初始化信号发射器
void AUTOSARDictionaryDlg::InitConnections()
{

	//目录与换页
	connect(menuTreeWidget_Dictionary, SIGNAL(itemClicked(QTreeWidgetItem*, int)), this, SLOT(DirectoryClicked(QTreeWidgetItem*)));

	//点击表格某行，下面显示对应表格
	connect(ui->tableWidget_RP, &QTableWidget::itemClicked, this, &AUTOSARDictionaryDlg::choose_below_table_RP);

	connect(ui->tableWidget_SP, &QTableWidget::itemClicked, this, &AUTOSARDictionaryDlg::choose_below_table_SP);

	connect(ui->tableWidget_Runnables, &QTableWidget::itemClicked, this, &AUTOSARDictionaryDlg::choose_below_table_Runnables);

	//接收模型信息
	connect(&MediumSWC::getInstance(), &MediumSWC::medium_send_plugin_lists, this, &AUTOSARDictionaryDlg::receive_Access_Entities);
}

//整体xml填入表格
void AUTOSARDictionaryDlg::XML_LoadAll()
{
	if (!SRInterfaces_list.empty()) XML_LoadinTables_SRInterfaces();
	if (!SwAddrMethods_List.empty()) XML_LoadinTables_SwAddrMethods();
	if (!ReceiverPortPrototypes_List.empty()) XML_LoadinTables_ReceiverPorts();
	if (!SenderPortPrototypes_List.empty()) XML_LoadinTables_SenderPorts();
	if (!RunnableEntity_List.empty()) XML_LoadinTables_Runnables();
	if (!VariableDataPrototypes_List.empty()) XML_LoadinTables_IRV();
}
//TODO 这个文件目前还没有做吗
void AUTOSARDictionaryDlg::XML_LoadinTables_XMLOptions()
{
	std::string get_XML_Options_Source = get_XMLOptions->getviewAndEditOptions()->getXML_OPTIONS_SOURCE();
	ui->comboBox_XML_Options_Source->addItem(QString::fromStdString(get_XML_Options_Source));
	std::string get_Exported_XML_File_Packaging = get_XMLOptions->getPackagingOption()->getEXPORTED_XML_FILE_PACKAGING();
	ui->comboBox_Exported_XML_File_Packaging->addItem(QString::fromStdString(get_Exported_XML_File_Packaging));
	std::string get_DataType_Package = get_XMLOptions->getPackagePaths()->getDATATYPE_PACKAGE();
	ui->lineEdit_DataType_Package->setText(QString::fromStdString(get_DataType_Package));
	std::string get_Interface_Package = get_XMLOptions->getPackagePaths()->getINTERFACE_PACKAGE();
	ui->lineEdit_Interface_Package->setText(QString::fromStdString(get_Interface_Package));

	std::string get_ApplicationDataType_Package = get_XMLOptions->getAdditionalPackages()->getAPPLICATION_DATATYPE_PACKAGE();
	ui->lineEdit_ApplicationDataType_Package->setText(QString::fromStdString(get_ApplicationDataType_Package));
	std::string get_SwBaseType_Package = get_XMLOptions->getAdditionalPackages()->getSWBASETYPE_PACKAGE();
	ui->lineEdit_SwBaseType_Package->setText(QString::fromStdString(get_SwBaseType_Package));
	
}

//根据xml改写初始前端表格，SRInterface
void AUTOSARDictionaryDlg::XML_LoadinTables_SRInterfaces()
{
	//表格列标题
	ui->tableWidget_SR->setColumnCount(3);
	QStringList SR_tableHeaderList;
	SR_tableHeaderList << "Name" << "IsService" << "Exported XML File";
	ui->tableWidget_SR->setHorizontalHeaderLabels(SR_tableHeaderList);

	int row_get_SR = 0;
	for (auto SRInterfaces_element : SRInterfaces_list)//行遍历
	{
		//SRInterfaces
		//新建行
		if (ui->tableWidget_SR->rowCount() == row_get_SR) ui->tableWidget_SR->insertRow(row_get_SR);

		//逐列,Name
		QString xml_SR_name = QString::fromStdString(SRInterfaces_element->getNAME());//string->QString，获取
		QTableWidgetItem *item_SR_name = new QTableWidgetItem(xml_SR_name);//转成单元格
		item_SR_name->setTextAlignment(Qt::AlignCenter);//居中
		ui->tableWidget_SR->setItem(row_get_SR, 0, item_SR_name);//填表

		//逐列,IsService
		QString xml_SR_isService = QString::fromStdString(SRInterfaces_element->getIS_SERVICE());//string->QString
		QComboBox* comboBox_SR_isService = new QComboBox();
		comboBox_SR_isService->addItem("false");
		comboBox_SR_isService->addItem("true");
		comboBox_SR_isService->setCurrentText(xml_SR_isService);//选择当前呈现
		ui->tableWidget_SR->setCellWidget(row_get_SR, 1, comboBox_SR_isService);

		//逐列,Exported XML File
		QString xml_SR_package = QString::fromStdString("$ModelName_interface.arxml ");//string->QString
		QTableWidgetItem *item_SR_package = new QTableWidgetItem(xml_SR_package);
		item_SR_package->setTextAlignment(Qt::AlignCenter);
		ui->tableWidget_SR->setItem(row_get_SR, 2, item_SR_package);

		DataElements* get_DataElements = SRInterfaces_element->getdataElements();
		vector<VariableDataPrototype*> get_variableDataPrototypeList = get_DataElements->getVariableDataPrototypes();


		if (row_get_SR == 0) XML_LoadinTables_SRInterface_element(get_variableDataPrototypeList, ui->tableWidget_In11de); //TODO这一块不应该是写死的
		else if (row_get_SR == 1) XML_LoadinTables_SRInterface_element(get_variableDataPrototypeList, ui->tableWidget_In22de);
		else if (row_get_SR == 2) XML_LoadinTables_SRInterface_element(get_variableDataPrototypeList, ui->tableWidget_out1de);
		else if (row_get_SR == 3) XML_LoadinTables_SRInterface_element(get_variableDataPrototypeList, ui->tableWidget_out2de);
		else return;

		row_get_SR++;
	}//end SRInterfaces
}//end XML_LoadinTables_SRInterface

//根据xml改写初始前端表格，SRInterface_In1des、In22de、out1de、out2de、New
void AUTOSARDictionaryDlg::XML_LoadinTables_SRInterface_element(vector<VariableDataPrototype*> get_variableDataPrototypeList, QTableWidget* tableWidget_SRInterface_element)
{
	tableWidget_SRInterface_element->setColumnCount(4);
	QStringList SRInterface_element_tableHeaderList;
	SRInterface_element_tableHeaderList << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
	tableWidget_SRInterface_element->setHorizontalHeaderLabels(SRInterface_element_tableHeaderList);

	int row_get_VDP = 0;
	for (auto get_VariableDataPrototype : get_variableDataPrototypeList)
	{
		if (tableWidget_SRInterface_element->rowCount() == row_get_VDP) tableWidget_SRInterface_element->insertRow(row_get_VDP);

		QString xml_VDP_Name = QString::fromStdString(get_VariableDataPrototype->getNAME());
		QTableWidgetItem *item_VDP_Name = new QTableWidgetItem(xml_VDP_Name);//转成单元格
		item_VDP_Name->setTextAlignment(Qt::AlignCenter);//居中
		tableWidget_SRInterface_element->setItem(row_get_VDP, 0, item_VDP_Name);//填表

		SwCalibrationAccess* get_SwCalibrationAccess = get_VariableDataPrototype->getSwCalibrationAccess();
		QString xml_SwCalibrationAccess_Value = QString::fromStdString(get_SwCalibrationAccess->getValue());
		QComboBox* comboBox_SwCalibrationAccess_Value = new QComboBox();
		comboBox_SwCalibrationAccess_Value->addItem("ReadOnly");
		comboBox_SwCalibrationAccess_Value->addItem("ReadWrite");
		comboBox_SwCalibrationAccess_Value->addItem("NotAccessible");
		comboBox_SwCalibrationAccess_Value->setCurrentText(xml_SwCalibrationAccess_Value);//选择当前呈现
		tableWidget_SRInterface_element->setCellWidget(row_get_VDP, 1, comboBox_SwCalibrationAccess_Value);//填表

		SwAddrMethod* get_SwAddrMethod = get_VariableDataPrototype->getSwAddrMethod();
		QString xml_SwAddrMethod_Value = QString::fromStdString(get_SwAddrMethod->getValue());
		QComboBox* comboBox_SwAddrMethod_Value = new QComboBox();
		comboBox_SwAddrMethod_Value->addItem("None");
		comboBox_SwAddrMethod_Value->addItem("CONST");
		comboBox_SwAddrMethod_Value->addItem("VAR");
		comboBox_SwAddrMethod_Value->setCurrentText(xml_SwAddrMethod_Value);//选择当前呈现
		tableWidget_SRInterface_element->setCellWidget(row_get_VDP, 3, comboBox_SwAddrMethod_Value);//填表

		row_get_VDP++;
	}
}

//根据xml改写初始前端表格，ReceiverPorts
void AUTOSARDictionaryDlg::XML_LoadinTables_ReceiverPorts()
{
	//表格列标题
	ui->tableWidget_RP->setColumnCount(2);
	QStringList tableHeaderList; tableHeaderList << "Name" << "Interface";
	ui->tableWidget_RP->setHorizontalHeaderLabels(tableHeaderList);

	int row_get = 0;
	for (auto ReceiverPortPrototypes_element : ReceiverPortPrototypes_List)//行遍历
	{
		//新建行
		if (ui->tableWidget_RP->rowCount() == row_get) ui->tableWidget_RP->insertRow(row_get);

		//逐列,Name
		QString xml_RP_name = QString::fromStdString(ReceiverPortPrototypes_element->getNAME());//string->QString，获取
		QTableWidgetItem *item_RP_name = new QTableWidgetItem(xml_RP_name);//转成单元格
		item_RP_name->setTextAlignment(Qt::AlignCenter);//居中
		ui->tableWidget_RP->setItem(row_get, 0, item_RP_name);//填表

		//逐列,Interfaces_ref_ID->SRInterfaces
		QString xml_SW_sectionType = QString::fromStdString(umap_SRid_SRname[ReceiverPortPrototypes_element->getINTERFACE_REF_ID()]);//string->QString
		QComboBox* comboBox_Load = new QComboBox();
		for (auto SR_name : SR_names) comboBox_Load->addItem(SR_name);
		comboBox_Load->setCurrentText(xml_SW_sectionType);//选择当前呈现
		ui->tableWidget_RP->setCellWidget(row_get, 1, comboBox_Load);

		NonqueuedReceiverComSpecs_list = ReceiverPortPrototypes_element->getReceiverPortSpecs()->getNonqueuedReceiverComSpecs();
		int row_get_below = 0;

		for (auto NonqueuedReceiverComSpecs_element : NonqueuedReceiverComSpecs_list)//行遍历
		{
			QWidget* widget_New = new QWidget(); //widget_New表示页面，因为每一个Interface都表示一个页面
			QTableWidget* tableWidget_New_below = new QTableWidget();
			tableWidget_New_below->setColumnCount(4);
			QStringList tableHeaderList_below; tableHeaderList_below << "DataElement" << "AliveRimeout" << "HandleNeverReceived" << "InitValue";
			tableWidget_New_below->setHorizontalHeaderLabels(tableHeaderList_below);
			QVBoxLayout* layout_New = new QVBoxLayout();
			layout_New->addWidget(tableWidget_New_below);
			widget_New->setLayout(layout_New);
			ui->stackedWidget_RP->addWidget(widget_New);
			int index_New_below = ui->stackedWidget_RP->indexOf(widget_New);//TODO不清楚其默认有两页为何
			umap_stackbelowID_table_RP.insert(pair<int, QTableWidget*>(index_New_below, tableWidget_New_below));

			//新建行
			if (tableWidget_New_below->rowCount() == row_get_below) tableWidget_New_below->insertRow(row_get_below);

			//逐列,ref_ID
			QString xml_RP_element_ref_ID = QString::fromStdString(umap_SRDEid_SRDEname[NonqueuedReceiverComSpecs_element->getELEMENT_REF_ID()]);//string->QString
			QTableWidgetItem *item_RP_element_ref_ID = new QTableWidgetItem(xml_RP_element_ref_ID);//转成单元格
			item_RP_element_ref_ID->setTextAlignment(Qt::AlignCenter);//居中
			tableWidget_New_below->setItem(row_get_below, 0, item_RP_element_ref_ID);//填表

			//逐列,AliveTimeout
			QString xml_RP_AliveTimeout = QString::fromStdString(NonqueuedReceiverComSpecs_element->getAliveTimeout()->getValue());//string->QString，获取
			QTableWidgetItem *item_RP_AliveTimeout = new QTableWidgetItem(xml_RP_AliveTimeout);//转成单元格
			item_RP_AliveTimeout->setTextAlignment(Qt::AlignCenter);//居中
			tableWidget_New_below->setItem(row_get_below, 1, item_RP_AliveTimeout);//填表

			//逐列,HandleNeverReceived
			QString xml_RP_HandleNeverReceived = QString::fromStdString(NonqueuedReceiverComSpecs_element->getHandleNeverReceived()->getValue());//string->QString，获取
			QComboBox* comboBox_RP_HandleNeverReceived = new QComboBox();
			comboBox_RP_HandleNeverReceived->addItem("false");
			comboBox_RP_HandleNeverReceived->addItem("true");
			comboBox_RP_HandleNeverReceived->setCurrentText(xml_RP_HandleNeverReceived);//选择当前呈现
			tableWidget_New_below->setCellWidget(row_get_below, 2, comboBox_RP_HandleNeverReceived);

			//逐列,InitValue
			//QString xml_RP_InitValue = QString::fromStdString(NonqueuedReceiverComSpecs_element->getInitValue()->getValue());//string->QString，获取
			QString xml_RP_InitValue = QString::fromStdString(NonqueuedReceiverComSpecs_element->getInitValue()->getNUMERICALVALUESPECIFICATION()->getVALUE()->getValue());//
			QTableWidgetItem *item_RP_InitValue = new QTableWidgetItem(xml_RP_InitValue);//转成单元格
			item_RP_InitValue->setTextAlignment(Qt::AlignCenter);//居中
			tableWidget_New_below->setItem(row_get_below, 3, item_RP_InitValue);//填表

			row_get_below++;
		}//end ReceiverPorts_below
		row_get++;
	}//end ReceiverPorts
}

void AUTOSARDictionaryDlg::choose_below_table_RP(QTableWidgetItem * item)
{
	chosen_row = item->row();
	//stackedWidget默认生成2页，从后面开始用新建的页
	if (clickedText == "ReceiverPorts") ui->stackedWidget_RP->setCurrentIndex(chosen_row + 2);
}

//根据RP上面的表格，填写下面的表格
void AUTOSARDictionaryDlg::AddTable_RP_below()
{
	int row_above = ui->tableWidget_RP->rowCount();	//上面的行数
	int stack_count = ui->stackedWidget_RP->count();  //下面的行数
	for (int i = stack_count - 2; i < row_above; i++)
	{
		QWidget* widget_New = new QWidget();
		QTableWidget* tableWidget_New_below = new QTableWidget();
		tableWidget_New_below->setColumnCount(4);
		QStringList tableHeaderList_below; tableHeaderList_below << "DataElement" << "AliveRimeout" << "HandleNeverReceived" << "InitValue";
		tableWidget_New_below->setHorizontalHeaderLabels(tableHeaderList_below);
		QVBoxLayout* layout_New = new QVBoxLayout();
		layout_New->addWidget(tableWidget_New_below);
		widget_New->setLayout(layout_New);
		ui->stackedWidget_RP->addWidget(widget_New);
		int index_New_below = ui->stackedWidget_RP->indexOf(widget_New);
		umap_stackbelowID_table_RP.insert(pair<int, QTableWidget*>(index_New_below, tableWidget_New_below));

		int row_get_below = 0;
		for (auto NonqueuedReceiverComSpecs_element : NonqueuedReceiverComSpecs_list)    //TODO,感觉这个不对，因为一个PORT只对应一个Elements
		{
			if (tableWidget_New_below->rowCount() == row_get_below) tableWidget_New_below->insertRow(row_get_below);
			//DataElement
			QComboBox* combox_above_SRname = qobject_cast<QComboBox*>(ui->tableWidget_RP->cellWidget(i, 1));
			std::string above_SRname = combox_above_SRname->currentText().toStdString();
			if (umap_SRname_SRDEnames.find(above_SRname) != umap_SRname_SRDEnames.end() && !umap_SRname_SRDEnames[above_SRname].empty())
			{
				QString add_RP_below_DataElement = QString::fromStdString(umap_SRname_SRDEnames[above_SRname][0]);
				QTableWidgetItem *item_add_RP_below_DataElement = new QTableWidgetItem(add_RP_below_DataElement);//转成单元格
				item_add_RP_below_DataElement->setTextAlignment(Qt::AlignCenter);
				tableWidget_New_below->setItem(row_get_below, 0, item_add_RP_below_DataElement);
			}
			//AliveRimeout
			QString add_RP_below_AliveRimeout = "0";
			QTableWidgetItem *item_add_RP_below_AliveRimeout = new QTableWidgetItem(add_RP_below_AliveRimeout);//转成单元格
			item_add_RP_below_AliveRimeout->setTextAlignment(Qt::AlignCenter);
			tableWidget_New_below->setItem(row_get_below, 1, item_add_RP_below_AliveRimeout);
			//HandleNeverReceived
			QComboBox* comboBox_add_RP_below_HandleNeverReceived = new QComboBox();
			comboBox_add_RP_below_HandleNeverReceived->addItem("false");
			comboBox_add_RP_below_HandleNeverReceived->addItem("true");
			comboBox_add_RP_below_HandleNeverReceived->setCurrentText("false");//选择当前呈现
			tableWidget_New_below->setCellWidget(row_get_below, 2, comboBox_add_RP_below_HandleNeverReceived);
			//InitValue
			QString add_RP_below_InitValue = "0";
			QTableWidgetItem *item_add_RP_below_InitValue = new QTableWidgetItem(add_RP_below_InitValue);//转成单元格
			item_add_RP_below_InitValue->setTextAlignment(Qt::AlignCenter);
			tableWidget_New_below->setItem(row_get_below, 3, item_add_RP_below_InitValue);

			row_get_below++;
		}
	}
}

//根据xml改写初始前端表格，SenderPorts
void AUTOSARDictionaryDlg::XML_LoadinTables_SenderPorts()
{
	//表格列标题
	ui->tableWidget_SP->setColumnCount(2);
	QStringList tableHeaderList; tableHeaderList << "Name" << "Interface";
	ui->tableWidget_SP->setHorizontalHeaderLabels(tableHeaderList);

	int row_get = 0;
	for (auto SenderPortPrototypes_element : SenderPortPrototypes_List)//行遍历
	{
		//新建行
		if (ui->tableWidget_SP->rowCount() == row_get) ui->tableWidget_SP->insertRow(row_get);

		//逐列,Name
		QString xml_RP_name = QString::fromStdString(SenderPortPrototypes_element->getNAME());//string->QString，获取
		QTableWidgetItem *item_RP_name = new QTableWidgetItem(xml_RP_name);//转成单元格
		item_RP_name->setTextAlignment(Qt::AlignCenter);//居中
		ui->tableWidget_SP->setItem(row_get, 0, item_RP_name);//填表

		//逐列,Interfaces_ref_ID->SRInterfaces
		QString xml_SW_sectionType = QString::fromStdString(umap_SRid_SRname[SenderPortPrototypes_element->getINTERFACE_REF_ID()]);//string->QString
		QComboBox* comboBox_Load = new QComboBox();
		for (auto SR_name : SR_names) comboBox_Load->addItem(SR_name);
		comboBox_Load->setCurrentText(xml_SW_sectionType);//选择当前呈现
		ui->tableWidget_SP->setCellWidget(row_get, 1, comboBox_Load);

		NonqueuedSenderComSpecs_list = SenderPortPrototypes_element->getSenderPortSpecs()->getNonqueuedSenderComSpecs();

		int row_get_below = 0;

		for (auto NonqueuedSenderComSpecs_element : NonqueuedSenderComSpecs_list)//行遍历
		{
			QWidget* widget_New = new QWidget();
			QTableWidget* tableWidget_New_below = new QTableWidget();
			tableWidget_New_below->setColumnCount(2);
			QStringList tableHeaderList_below; tableHeaderList_below << "DataElement" << "InitValue";
			tableWidget_New_below->setHorizontalHeaderLabels(tableHeaderList_below);
			QVBoxLayout* layout_New = new QVBoxLayout();
			layout_New->addWidget(tableWidget_New_below);
			widget_New->setLayout(layout_New);
			ui->stackedWidget_SP->addWidget(widget_New);
			int index_New_below = ui->stackedWidget_SP->indexOf(widget_New);
			umap_stackbelowID_table_SP.insert(pair<int, QTableWidget*>(index_New_below, tableWidget_New_below));

			//新建行
			if (tableWidget_New_below->rowCount() == row_get_below) tableWidget_New_below->insertRow(row_get_below);

			//逐列,ref_ID
			QString xml_RP_element_ref_ID = QString::fromStdString(umap_SRDEid_SRDEname[NonqueuedSenderComSpecs_element->getELEMENT_REF_ID()]);//string->QString
			QTableWidgetItem *item_RP_element_ref_ID = new QTableWidgetItem(xml_RP_element_ref_ID);//转成单元格
			item_RP_element_ref_ID->setTextAlignment(Qt::AlignCenter);//居中
			tableWidget_New_below->setItem(row_get_below, 0, item_RP_element_ref_ID);//填表

			//逐列,InitValue
			//QString xml_RP_InitValue = QString::fromStdString(NonqueuedSenderComSpecs_element->getInitValue()->getValue());//string->QString，获取
			QString xml_RP_InitValue = QString::fromStdString(NonqueuedSenderComSpecs_element->getInitValue()->getNUMERICALVALUESPECIFICATION()->getVALUE()->getValue());
			QTableWidgetItem *item_RP_InitValue = new QTableWidgetItem(xml_RP_InitValue);//转成单元格
			item_RP_InitValue->setTextAlignment(Qt::AlignCenter);//居中
			tableWidget_New_below->setItem(row_get_below, 1, item_RP_InitValue);//填表

			row_get_below++;
		}//end SenderPorts_below
		row_get++;
	}//end SenderPorts
}

void AUTOSARDictionaryDlg::choose_below_table_SP(QTableWidgetItem * item)
{
	chosen_row = item->row();
	if (clickedText == "SenderPorts") ui->stackedWidget_SP->setCurrentIndex(chosen_row + 2);
}

//根据SP上面的表格，填写下面的表格
void AUTOSARDictionaryDlg::AddTable_SP_below()
{
	int row_above = ui->tableWidget_SP->rowCount();
	int stack_count = ui->stackedWidget_SP->count();

	for (int i = stack_count - 2; i < row_above; i++)
	{
		QWidget* widget_New = new QWidget();
		QTableWidget* tableWidget_New_below = new QTableWidget();
		tableWidget_New_below->setColumnCount(2);
		QStringList tableHeaderList_below; tableHeaderList_below << "DataElement" << "InitValue";
		tableWidget_New_below->setHorizontalHeaderLabels(tableHeaderList_below);
		QVBoxLayout* layout_New = new QVBoxLayout();
		layout_New->addWidget(tableWidget_New_below);
		widget_New->setLayout(layout_New);
		ui->stackedWidget_SP->addWidget(widget_New);
		int index_New_below = ui->stackedWidget_SP->indexOf(widget_New);
		umap_stackbelowID_table_SP.insert(pair<int, QTableWidget*>(index_New_below, tableWidget_New_below));

		int row_get_below = 0;
		for (auto NonqueuedSenderComSpecs_element : NonqueuedSenderComSpecs_list)//行遍历
		{
			if (tableWidget_New_below->rowCount() == row_get_below) tableWidget_New_below->insertRow(row_get_below);

			//DataElement
			QComboBox* combox_above_SRname = qobject_cast<QComboBox*>(ui->tableWidget_SP->cellWidget(i, 1));
			std::string above_SRname = combox_above_SRname->currentText().toStdString();
			if (umap_SRname_SRDEnames.find(above_SRname) != umap_SRname_SRDEnames.end() && !umap_SRname_SRDEnames[above_SRname].empty())
			{
				QString add_RP_below_DataElement = QString::fromStdString(umap_SRname_SRDEnames[above_SRname][0]);
				QTableWidgetItem *item_add_RP_below_DataElement = new QTableWidgetItem(add_RP_below_DataElement);//转成单元格
				item_add_RP_below_DataElement->setTextAlignment(Qt::AlignCenter);
				tableWidget_New_below->setItem(row_get_below, 0, item_add_RP_below_DataElement);
			}
			//InitValue
			QString add_RP_below_InitValue = "0";
			QTableWidgetItem *item_add_RP_below_InitValue = new QTableWidgetItem(add_RP_below_InitValue);//转成单元格
			item_add_RP_below_InitValue->setTextAlignment(Qt::AlignCenter);
			tableWidget_New_below->setItem(row_get_below, 1, item_add_RP_below_InitValue);

			row_get_below++;
		}
	}
}

//根据xml改写初始前端表格，Runnables
void AUTOSARDictionaryDlg::XML_LoadinTables_Runnables()
{
	//表格列标题
	ui->tableWidget_Runnables->setColumnCount(3);
	QStringList tableHeaderList; tableHeaderList << "Name" << "symbol" << "canBelnvokedConcurrently";
	ui->tableWidget_Runnables->setHorizontalHeaderLabels(tableHeaderList);

	int row_get = 0;//行遍历
	if (RunnableEntity_List.empty()) return;
	for (auto RunnableEntity_element : RunnableEntity_List)
	{
		//新建行
		if (ui->tableWidget_Runnables->rowCount() == row_get) ui->tableWidget_Runnables->insertRow(row_get);

		//逐列,Name
		QString xml_Runnables_name = QString::fromStdString(RunnableEntity_element->getNAME());//string->QString，获取
		QTableWidgetItem *item_Runnables_name = new QTableWidgetItem(xml_Runnables_name);//转成单元格
		item_Runnables_name->setTextAlignment(Qt::AlignCenter);//居中
		ui->tableWidget_Runnables->setItem(row_get, 0, item_Runnables_name);//填表

		//逐列,symbol
		QString xml_Runnalbes_symbol = QString::fromStdString(RunnableEntity_element->getSymbol()->getValue());//string->QString，获取
		QTableWidgetItem *item_Runnalbes_symbol = new QTableWidgetItem(xml_Runnalbes_symbol);//转成单元格
		item_Runnalbes_symbol->setTextAlignment(Qt::AlignCenter);//居中
		ui->tableWidget_Runnables->setItem(row_get, 1, item_Runnalbes_symbol);//填表

		//逐列,CanBeInvokedConcurrently
		QString xml_Runnables_CanBeInvokedConcurrently = QString::fromStdString(RunnableEntity_element->getCanBeInvokedConcurrently()->getValue());//string->QString
		QComboBox* comboBox_Load = new QComboBox();
		comboBox_Load->addItem("false"); comboBox_Load->addItem("true");
		comboBox_Load->setCurrentText(xml_Runnables_CanBeInvokedConcurrently);//选择当前呈现
		ui->tableWidget_Runnables->setCellWidget(row_get, 2, comboBox_Load);

		if (RunnableEntity_element == nullptr || RunnableEntity_element->getEvents() == nullptr)//ID=3时events为空
		{
			QWidget* widget_New = new QWidget();
			QTableWidget* tableWidget_New_below = new QTableWidget();
			tableWidget_New_below->setColumnCount(2);
			QStringList tableHeaderList_below; tableHeaderList_below << "Event Type" << "Event Name";
			tableWidget_New_below->setHorizontalHeaderLabels(tableHeaderList_below);
			QVBoxLayout* layout_New = new QVBoxLayout();
			layout_New->addWidget(tableWidget_New_below);
			widget_New->setLayout(layout_New);
			ui->stackedWidget_Runnables->addWidget(widget_New);
			int index_New_below = ui->stackedWidget_Runnables->indexOf(widget_New);
			umap_stackbelowID_table_Runnables.insert(pair<int, QTableWidget*>(index_New_below, tableWidget_New_below));
			return;
		}
		vector<EventPrototype*>get_EventPrototype_List = RunnableEntity_element->getEvents()->getEventPrototypes();

		int row_get_below = 0;

		for (auto get_EventPrototype_element : get_EventPrototype_List)
		{
			QWidget* widget_New = new QWidget();
			QTableWidget* tableWidget_New_below = new QTableWidget();
			tableWidget_New_below->setColumnCount(2);
			QStringList tableHeaderList_below; tableHeaderList_below << "Event Type" << "Event Name";
			tableWidget_New_below->setHorizontalHeaderLabels(tableHeaderList_below);
			QVBoxLayout* layout_New = new QVBoxLayout();
			layout_New->addWidget(tableWidget_New_below);
			widget_New->setLayout(layout_New);
			ui->stackedWidget_Runnables->addWidget(widget_New);
			int index_New_below = ui->stackedWidget_Runnables->indexOf(widget_New);
			umap_stackbelowID_table_Runnables.insert(pair<int, QTableWidget*>(index_New_below, tableWidget_New_below));

			//新建行
			if (tableWidget_New_below->rowCount() == row_get_below) tableWidget_New_below->insertRow(row_get_below);

			//逐列,Event Type
			QString xml_RP_element_ref_ID = QString::fromStdString(get_EventPrototype_element->getEventType()->getValue());//string->QString
			QComboBox* comboBox_Load = new QComboBox();
			comboBox_Load->addItem("TimingEvent"); comboBox_Load->addItem("DataReceivedEvent"); comboBox_Load->addItem("ModeSwitchEvent");
			comboBox_Load->addItem("OperationInvokedEvent"); comboBox_Load->addItem("InitEvent"); comboBox_Load->addItem("DataReceiveErrorEvent");
			comboBox_Load->addItem("ExternalTriggerOccurredEvent");
			comboBox_Load->setCurrentText(xml_RP_element_ref_ID);//选择当前呈现
			tableWidget_New_below->setCellWidget(row_get_below, 0, comboBox_Load);

			//逐列,Event Name
			QString xml_RP_InitValue = QString::fromStdString(get_EventPrototype_element->getEventName()->getValue());//string->QString，获取
			QTableWidgetItem *item_RP_InitValue = new QTableWidgetItem(xml_RP_InitValue);//转成单元格
			item_RP_InitValue->setTextAlignment(Qt::AlignCenter);//居中
			tableWidget_New_below->setItem(row_get_below, 1, item_RP_InitValue);//填表

			row_get_below++;
		}//end get_EventPrototype_List
		row_get++;
	}//end RunnableEntity_List	
}

void AUTOSARDictionaryDlg::choose_below_table_Runnables(QTableWidgetItem * item)
{
	chosen_row = item->row();
	qDebug() << "chosen_row" << chosen_row;
	if (clickedText == "Runnables") ui->stackedWidget_Runnables->setCurrentIndex(chosen_row + 2);  //TODO为什么要加2
	connect(umap_stackbelowID_table_Runnables[chosen_row + 2], &QTableWidget::itemClicked, this, &AUTOSARDictionaryDlg::click_below_table_Runnables);
	connect(ui->AddButton_Runnables, &QPushButton::clicked, this, &AUTOSARDictionaryDlg::on_AddButton_Runnables_clicked);
	connect(ui->DeleteButton_Runnables, &QPushButton::clicked, this, &AUTOSARDictionaryDlg::on_DeleteButton_Runnables_clicked);

}

void AUTOSARDictionaryDlg::on_AddButton_Runnables_clicked()
{
	QTableWidget* table_Runnables_below_chosen = umap_stackbelowID_table_Runnables[chosen_row + 2];
	int cur_rowcount = table_Runnables_below_chosen->rowCount();
	QString new_name = QString::fromStdString("Event_New");
	set<QString>Runnables_names_set;
	for (int i = 0; i < cur_rowcount; i++)
	{
		QString Runnables_name = table_Runnables_below_chosen->item(i, 1)->text();//TODO，这个变量名字起的不好，其实是EventName
		Runnables_names_set.insert(Runnables_name);
	}
	if (Runnables_names_set.find(new_name) != Runnables_names_set.end())
	{
		return;
	}
	Runnables_names_set.insert(new_name);
	table_Runnables_below_chosen->insertRow(cur_rowcount);

	//逐列,Event Type
	QComboBox* comboBox_Load = new QComboBox();
	comboBox_Load->addItem("TimingEvent"); comboBox_Load->addItem("DataReceivedEvent"); comboBox_Load->addItem("ModeSwitchEvent");
	comboBox_Load->addItem("OperationInvokedEvent"); comboBox_Load->addItem("InitEvent"); comboBox_Load->addItem("DataReceiveErrorEvent");
	comboBox_Load->addItem("ExternalTriggerOccurredEvent");
	comboBox_Load->setCurrentIndex(0);
	table_Runnables_below_chosen->setCellWidget(cur_rowcount, 0, comboBox_Load);

	//逐列,Event Name
	QString xml_RP_InitValue = new_name;
	QTableWidgetItem *item_RP_InitValue = new QTableWidgetItem(xml_RP_InitValue);//转成单元格
	item_RP_InitValue->setTextAlignment(Qt::AlignCenter);//居中
	table_Runnables_below_chosen->setItem(cur_rowcount, 1, item_RP_InitValue);//填表
}

void AUTOSARDictionaryDlg::click_below_table_Runnables(QTableWidgetItem *item)
{
	button_flg_Runnables = 1;
	chosen_row_Runnables_below = item->row();
	qDebug() << "chosen_row_Runnables_below" << chosen_row_Runnables_below;
}

void AUTOSARDictionaryDlg::on_DeleteButton_Runnables_clicked()
{
	if (button_flg_Runnables)
	{
		if (chosen_row_Runnables_below >= 0)
		{
			umap_stackbelowID_table_Runnables[chosen_row + 2]->removeRow(chosen_row_Runnables_below);
			chosen_row_Runnables_below = -1;
		}
	}
	else Empty_Button_Warning();
}

//根据Runnables上面的表格，填写下面的表格
void AUTOSARDictionaryDlg::AddTable_Runnables_below()
{
	int row_above = ui->tableWidget_Runnables->rowCount();
	int stack_count = ui->stackedWidget_Runnables->count();

	for (int i = stack_count - 2; i < row_above; i++)
	{
		QWidget* widget_New = new QWidget();
		QTableWidget* tableWidget_New_below = new QTableWidget();
		tableWidget_New_below->setColumnCount(2);
		QStringList tableHeaderList_below; tableHeaderList_below << "Event Type" << "Event Name";
		tableWidget_New_below->setHorizontalHeaderLabels(tableHeaderList_below);
		QVBoxLayout* layout_New = new QVBoxLayout();
		layout_New->addWidget(tableWidget_New_below);
		widget_New->setLayout(layout_New);
		ui->stackedWidget_Runnables->addWidget(widget_New);
		int index_New_below = ui->stackedWidget_Runnables->indexOf(widget_New);
		umap_stackbelowID_table_Runnables.insert(pair<int, QTableWidget*>(index_New_below, tableWidget_New_below));
	}
}

//根据xml改写初始前端表格，IRV
void AUTOSARDictionaryDlg::XML_LoadinTables_IRV()
{
	//表格列标题
	ui->tableWidget_IRV->setColumnCount(4);
	QStringList SW_tableHeaderList; SW_tableHeaderList << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
	ui->tableWidget_IRV->setHorizontalHeaderLabels(SW_tableHeaderList);

	int row_get_SW = 0;
	for (auto VariableDataPrototypes_element : VariableDataPrototypes_List)//行遍历
	{
		//新建行
		if (ui->tableWidget_IRV->rowCount() == row_get_SW) ui->tableWidget_IRV->insertRow(row_get_SW);

		//逐列,Name
		QString xml_name = QString::fromStdString(VariableDataPrototypes_element->getNAME());//string->QString，获取
		QTableWidgetItem *item_name = new QTableWidgetItem(xml_name);//转成单元格
		item_name->setTextAlignment(Qt::AlignCenter);//居中
		ui->tableWidget_IRV->setItem(row_get_SW, 0, item_name);//填表

		//逐列,SwCalibrationAccess
		QString xml_IRV_SwCalibrationAccess = QString::fromStdString(VariableDataPrototypes_element->getSwCalibrationAccess()->getValue());//string->QString，获取
		QComboBox* comboBox_IRV_SwCalibrationAccess = new QComboBox();
		comboBox_IRV_SwCalibrationAccess->addItem("ReadOnly");
		comboBox_IRV_SwCalibrationAccess->addItem("ReadWrite");
		comboBox_IRV_SwCalibrationAccess->addItem("NotAccessible");
		comboBox_IRV_SwCalibrationAccess->setCurrentText(xml_IRV_SwCalibrationAccess);//选择当前呈现
		ui->tableWidget_IRV->setCellWidget(row_get_SW, 1, comboBox_IRV_SwCalibrationAccess);

		//逐列,SwAddrMethod
		QString xml_SW_sectionType = QString::fromStdString(VariableDataPrototypes_element->getSwAddrMethod()->getValue());//string->QString
		QComboBox* comboBox_SW_sectionType = new QComboBox();
		comboBox_SW_sectionType->addItem("None");
		comboBox_SW_sectionType->addItem("CONST");
		comboBox_SW_sectionType->addItem("Var");
		comboBox_SW_sectionType->setCurrentText(xml_SW_sectionType);//选择当前呈现
		ui->tableWidget_IRV->setCellWidget(row_get_SW, 3, comboBox_SW_sectionType);

		row_get_SW++;
	}//end IRV
}

//根据xml改写初始前端表格，SwAddrMethods
void AUTOSARDictionaryDlg::XML_LoadinTables_SwAddrMethods()
{
	//表格列标题
	ui->tableWidget_SW->setColumnCount(2);
	QStringList SW_tableHeaderList; SW_tableHeaderList << "Name" << "SectionType";
	ui->tableWidget_SW->setHorizontalHeaderLabels(SW_tableHeaderList);

	int row_get_SW = 0;
	for (auto SwAddrMethod_element : SwAddrMethods_List)//行遍历
	{
		//新建行
		if (ui->tableWidget_SW->rowCount() == row_get_SW) ui->tableWidget_SW->insertRow(row_get_SW);

		//逐列,Name
		QString xml_SW_name = QString::fromStdString(SwAddrMethod_element->getNAME());//string->QString，获取
		QTableWidgetItem *item_SW_name = new QTableWidgetItem(xml_SW_name);//转成单元格
		item_SW_name->setTextAlignment(Qt::AlignCenter);//居中
		ui->tableWidget_SW->setItem(row_get_SW, 0, item_SW_name);//填表

		//逐列,Section_type
		QString xml_SW_sectionType = QString::fromStdString(SwAddrMethod_element->getSECTION_TYPE());//string->QString
		QComboBox* comboBox_SW_sectionType = new QComboBox();
		comboBox_SW_sectionType->addItem("CalibrationVariables");
		comboBox_SW_sectionType->addItem("Calprm");
		comboBox_SW_sectionType->addItem("Code");
		comboBox_SW_sectionType->addItem("ConfigData");
		comboBox_SW_sectionType->addItem("Const");
		comboBox_SW_sectionType->addItem("ExcludeFromFlash");
		comboBox_SW_sectionType->addItem("Var");
		comboBox_SW_sectionType->setCurrentText(xml_SW_sectionType);//选择当前呈现
		ui->tableWidget_SW->setCellWidget(row_get_SW, 1, comboBox_SW_sectionType);

		row_get_SW++;
	}//end SwAddrMethods
}

//在表格中新加一行
void AUTOSARDictionaryDlg::ReceiveAddTableData(QVector<QString>& ReceivedAddData)
{
	myReceivedAddData = ReceivedAddData;

	QString newElement = ReceivedAddData.isEmpty() ? "" : ReceivedAddData.first();

	//改为遍历表格第一列，如果重复则返回
	set<QString> qset;
	for (int i = 0; i < tableWidget_here->rowCount(); i++)
	{
		qset.insert(tableWidget_here->item(i, 0)->text());
	}
	if (qset.find(ReceivedAddData[0]) != qset.end()) return;
	qset.insert(ReceivedAddData[0]);

	//表格新建一行
	int newRow = tableWidget_here->rowCount();
	tableWidget_here->insertRow(newRow);

	if (clickedText == "S-R Interfaces") AddDirectoryTable_SRInterfaces(); //，如果添加的是Interface添加左侧的树状的目录

	//填写表格新行
	for (int col = 0; col < ReceivedAddData.size(); ++col)
	{
		qDebug() << "ReceivedAddData" << ReceivedAddData[col];
		QTableWidgetItem* newItem = new QTableWidgetItem(ReceivedAddData[col]);

		newItem->setTextAlignment(Qt::AlignCenter);
		tableWidget_here->setItem(newRow, col, newItem);

		if (clickedText == "S-R Interfaces")
		{
			if (col == 1)//下拉框
			{
				QComboBox* comboBox_SR = new QComboBox();
				comboBox_SR->addItem("false");
				comboBox_SR->addItem("true");
				tableWidget_here->setCellWidget(newRow, col, comboBox_SR);
				comboBox_SR->setCurrentText(ReceivedAddData[col]);
			}
			if (col == 2)
			{
				tableWidget_here->item(newRow, col)->setText("$ModelName_interface.arxml");
			}
		}
		else if (clickedText == "DataElements(In1_1s)" || clickedText == "DataElements(In2_2s)" || clickedText == "DataElements(Out1)" || clickedText == "DataElements(Out2)")
		{
			if (col == 1)//下拉框
			{
				QComboBox* comboBox_SwCalibrationAccess_Value = new QComboBox();
				comboBox_SwCalibrationAccess_Value->addItem("ReadOnly");
				comboBox_SwCalibrationAccess_Value->addItem("ReadWrite");
				comboBox_SwCalibrationAccess_Value->addItem("NotAccessible");
				tableWidget_here->setCellWidget(newRow, col, comboBox_SwCalibrationAccess_Value);
				comboBox_SwCalibrationAccess_Value->setCurrentText(ReceivedAddData[col]);
			}
			if (col == 3)
			{
				QComboBox* comboBox_SR = new QComboBox();
				comboBox_SR->addItem("None");
				comboBox_SR->addItem("CONST");
				comboBox_SR->addItem("VAR");
				tableWidget_here->setCellWidget(newRow, col, comboBox_SR);
				comboBox_SR->setCurrentText(ReceivedAddData[col]);
			}
		}
		//New
		else if (umap_table_stackID.find(clickedText) != umap_table_stackID.end())
		{
			if (col == 1)//下拉框
			{
				QComboBox* comboBox_SwCalibrationAccess_Value = new QComboBox();
				comboBox_SwCalibrationAccess_Value->addItem("ReadOnly");
				comboBox_SwCalibrationAccess_Value->addItem("ReadWrite");
				comboBox_SwCalibrationAccess_Value->addItem("NotAccessible");
				tableWidget_here->setCellWidget(newRow, col, comboBox_SwCalibrationAccess_Value);
				comboBox_SwCalibrationAccess_Value->setCurrentText(ReceivedAddData[col]);
			}
			if (col == 3)
			{
				QComboBox* comboBox_SR = new QComboBox();
				comboBox_SR->addItem("None");
				comboBox_SR->addItem("CONST");
				comboBox_SR->addItem("VAR");
				tableWidget_here->setCellWidget(newRow, col, comboBox_SR);
				comboBox_SR->setCurrentText(ReceivedAddData[col]);
			}
		}
		else if (clickedText == "SwAddrMethods")
		{
			if (col == 1)
			{
				QComboBox* comboBox_SW_sectionType = new QComboBox();
				comboBox_SW_sectionType->addItem("CalibrationVariables");
				comboBox_SW_sectionType->addItem("Calprm");
				comboBox_SW_sectionType->addItem("Code");
				comboBox_SW_sectionType->addItem("ConfigData");
				comboBox_SW_sectionType->addItem("Const");
				comboBox_SW_sectionType->addItem("ExcludeFromFlash");
				comboBox_SW_sectionType->addItem("Var");
				tableWidget_here->setCellWidget(newRow, col, comboBox_SW_sectionType);
				comboBox_SW_sectionType->setCurrentText(ReceivedAddData[col]);//选择当前呈现
			}
		}
		else if (clickedText == "ReceiverPorts" || clickedText == "SenderPorts")
		{
			if (col == 1)
			{
				QComboBox* comboBox_addLine = new QComboBox();
				for (auto SR_name : SR_names) comboBox_addLine->addItem(SR_name);
				tableWidget_here->setCellWidget(newRow, col, comboBox_addLine);
				comboBox_addLine->setCurrentText(ReceivedAddData[col]);
			}
		}
		else if (clickedText == "Runnables")
		{
			if (col == 2)
			{
				QComboBox* comboBox_addLine = new QComboBox();
				comboBox_addLine->addItem("false");
				comboBox_addLine->addItem("true");
				tableWidget_here->setCellWidget(newRow, col, comboBox_addLine);
				comboBox_addLine->setCurrentText(ReceivedAddData[col]);
			}
		}
		else if (clickedText == "IRV")
		{
			if (col == 1)
			{
				QComboBox* comboBox_addLine = new QComboBox();
				comboBox_addLine->addItem("ReadOnly");
				comboBox_addLine->addItem("ReadWrite");
				comboBox_addLine->addItem("NotAccessible");
				tableWidget_here->setCellWidget(newRow, 1, comboBox_addLine);
				comboBox_addLine->setCurrentText(ReceivedAddData[1]);
			}
			if (col == 3)
			{
				QComboBox* comboBox_addLine2 = new QComboBox();
				comboBox_addLine2->addItem("None");
				comboBox_addLine2->addItem("CONST");
				comboBox_addLine2->addItem("Var");
				tableWidget_here->setCellWidget(newRow, 3, comboBox_addLine2);
				comboBox_addLine2->setCurrentText(ReceivedAddData[3]);
			}
		}

	}//end for
	if (clickedText == "ReceiverPorts") AddTable_RP_below();
	if (clickedText == "SenderPorts") AddTable_SP_below();
	if (clickedText == "Runnables") AddTable_Runnables_below();
}

//新增行后，新增目录和子目录、填写子目录表格
void AUTOSARDictionaryDlg::AddDirectoryTable_SRInterfaces()
{
	//新建目录
	QTreeWidgetItem *item1_New = new QTreeWidgetItem(item1_SRInterfaces);
	item1_New->setText(0, myReceivedAddData[0]);
	QIcon Icon_New(":/images/images/In11s.jpg"); item1_New->setIcon(0, Icon_New);
	//stackUI
	QWidget* widget_New = new QWidget();
	QLineEdit* lineEdit_New = new QLineEdit();
	QVBoxLayout* layout_New = new QVBoxLayout();
	layout_New->addWidget(lineEdit_New);
	ui->stackedWidget->addWidget(widget_New);
	int index_New = ui->stackedWidget->indexOf(widget_New);
	//map记录
	umap_stackID_lineEdit.insert(pair<int, QLineEdit*>(index_New, lineEdit_New));
	umap_stackID_text.insert(pair<int, QString>(index_New, myReceivedAddData[0]));//New
	umap_table_stackID.insert(pair<QString, int>(myReceivedAddData[0], index_New));
	qDebug() << "index_New" << index_New;
	qDebug() << "umap_stackID_lineEdit" << umap_stackID_lineEdit[index_New];
	qDebug() << "umap_stackID_text" << umap_stackID_text[index_New];

	//新建子目录
	QTreeWidgetItem *item2_New_DataElements = new QTreeWidgetItem(item1_New);
	QString DataElements_Name = QString::fromStdString("DataElements(" + myReceivedAddData[0].toStdString() + ")");//DataElement(New)
	item2_New_DataElements->setText(0, DataElements_Name);
	QIcon Icon_New_DataElements(":/images/images/DataElement.jpg"); item2_New_DataElements->setIcon(0, Icon_New_DataElements);
	//stackUI
	QWidget* widget_New_DataElements = new QWidget();
	QTableWidget* tableWidget_New = new QTableWidget();
	QVBoxLayout* layout_New_DataElements = new QVBoxLayout();
	layout_New_DataElements->addWidget(tableWidget_New);
	widget_New_DataElements->setLayout(layout_New_DataElements);
	ui->stackedWidget->addWidget(widget_New_DataElements);
	int index_New_DataElements = ui->stackedWidget->indexOf(widget_New_DataElements);
	//map记录
	umap_stackID_table.insert(pair<int, QTableWidget*>(index_New_DataElements, tableWidget_New));
	umap_stackID_text.insert(pair<int, QString>(index_New_DataElements, DataElements_Name));

	//前端填表
	//表格列标题
	tableWidget_New->setColumnCount(4);
	QStringList SR_New_tableHeaderList;
	SR_New_tableHeaderList << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
	tableWidget_New->setHorizontalHeaderLabels(SR_New_tableHeaderList);
	int row_New = 0;
	if (myReceivedAddData[2].toInt() >= 0) row_New = myReceivedAddData[2].toInt();//避免输入非数字
	for (int i = 0; i < row_New; i++)//行遍历
	{
		//新建行
		if (tableWidget_New->rowCount() == i) tableWidget_New->insertRow(i);
		//逐列
		QString name_New = QString::fromStdString("DataElement" + to_string(i + 1) + "(" + myReceivedAddData[0].toStdString() + ")");//DataElement1(New)
		QTableWidgetItem *item_New_name = new QTableWidgetItem(name_New);//转成单元格
		item_New_name->setTextAlignment(Qt::AlignCenter);//居中
		tableWidget_New->setItem(i, 0, item_New_name);//填表

		QComboBox* comboBox_SRNew_SwCalibrationAccess = new QComboBox();
		comboBox_SRNew_SwCalibrationAccess->addItem("ReadOnly");
		comboBox_SRNew_SwCalibrationAccess->addItem("ReadWrite");
		comboBox_SRNew_SwCalibrationAccess->addItem("NotAccessible");
		comboBox_SRNew_SwCalibrationAccess->setCurrentIndex(0);//选择当前呈现
		tableWidget_New->setCellWidget(i, 1, comboBox_SRNew_SwCalibrationAccess);

		QComboBox* comboBox_SRNew_SwAddrMethod = new QComboBox();
		comboBox_SRNew_SwAddrMethod->addItem("None");
		comboBox_SRNew_SwAddrMethod->addItem("CONST");
		comboBox_SRNew_SwAddrMethod->addItem("VAR");
		comboBox_SRNew_SwAddrMethod->setCurrentIndex(0);//选择当前呈现
		tableWidget_New->setCellWidget(i, 3, comboBox_SRNew_SwAddrMethod);
	}
	umap_table_stackID.insert(pair<QString, int>(DataElements_Name, index_New + 1));
}

//整体写入xml
void AUTOSARDictionaryDlg::XML_WriteAll()
{
	//需要补充逻辑：判断哪些需要写入xml
	if(SR_write_flg) XML_Write_SRInterfaces();
	if(SwAM_write_flg) XML_Write_SwAddrMethods();
	if(RP_write_flg) XML_Write_ReceiverPorts();
	if(SP_write_flg) XML_Write_SenderPorts();
	if(Runnables_write_flg) XML_Write_Runnables(1, 4);
	if(IRV_write_flg) XML_Write_IRV();
}

//根据前端表格改写xml，SRInterface
void AUTOSARDictionaryDlg::XML_Write_SRInterfaces()
{
	//目标size
	int row_set_table = ui->tableWidget_SR->rowCount();

	//代替直接resize
	vector<SenderReceiverInterface*>set_SenderReceiverInterface_List;

	for (int i = 0; i < row_set_table; i++)
	{
		set_SenderReceiverInterface_List.push_back(new SenderReceiverInterface());
	}

	//遍历整个list并setName
	int id_index_SRInterfaces_element_top = 0;//ID1234,宁缺毋滥
	int id_index_SRInterfaces_element = 4;//ID编号5...
	int row_set_SR = 0;
	for (auto set_SRInterfaces_element : set_SenderReceiverInterface_List)
	{
		//根据表格改变类的成员变量
		//最外层1，SRInterfaces
		//ID
		std::string id_SRInterfaces = "id_S-R-Interfaces_" + std::to_string(row_set_SR + 1);//ID:id_S_R_Interfaces1
		set_SRInterfaces_element->setID(id_SRInterfaces);
		//Name
		QString item_name = ui->tableWidget_SR->item(row_set_SR, 0)->text();
		std::string item_name_str = item_name.toStdString();//QString->string
		set_SRInterfaces_element->setNAME(item_name_str);
		//isService
		QComboBox* comboBox_isService = qobject_cast<QComboBox*>(ui->tableWidget_SR->cellWidget(row_set_SR, 1));
		QString item_isService = comboBox_isService->currentText();
		std::string item_isService_str = item_isService.toStdString();
		set_SRInterfaces_element->setIS_SERVICE(item_isService_str);

		if (row_set_SR == 0) XML_Write_SRInterface_element(id_index_SRInterfaces_element_top, id_index_SRInterfaces_element, set_SRInterfaces_element, ui->tableWidget_In11de);
		else if (row_set_SR == 1) XML_Write_SRInterface_element(id_index_SRInterfaces_element_top, id_index_SRInterfaces_element, set_SRInterfaces_element, ui->tableWidget_In22de);
		else if (row_set_SR == 2) XML_Write_SRInterface_element(id_index_SRInterfaces_element_top, id_index_SRInterfaces_element, set_SRInterfaces_element, ui->tableWidget_out1de);
		else if (row_set_SR == 3) XML_Write_SRInterface_element(id_index_SRInterfaces_element_top, id_index_SRInterfaces_element, set_SRInterfaces_element, ui->tableWidget_out2de);
		else
		{
			int index_here = 34 + 2 * (row_set_SR - 3);
			if (umap_stackID_table[index_here])
				XML_Write_SRInterface_element(id_index_SRInterfaces_element_top, id_index_SRInterfaces_element, set_SRInterfaces_element, umap_stackID_table[index_here]);
		}
		row_set_SR++;
	}
	autosar->getAUTOSARDictionary().at(0)->getInterfaces()->getSRInterfaces()->setSenderReceiverInterfaces(set_SenderReceiverInterface_List);//
}

////根据前端表格改写xml，SRInterface_In1des、In22de、out1de、out2de、New
void AUTOSARDictionaryDlg::XML_Write_SRInterface_element(int& id_index_SRInterfaces_element_top, int& id_index_SRInterfaces_element, SenderReceiverInterface* SenderReceiverInterface_element, QTableWidget* tableWidget_SRInterface_element)
{
	int row_set_SR_element_table = tableWidget_SRInterface_element->rowCount();
	vector<VariableDataPrototype*> set_variableDataPrototypeList;
	DataElements* set_DataElements = new DataElements();

	for (int row_set_VDP = 0; row_set_VDP < row_set_SR_element_table; row_set_VDP++)
	{
		SwAddrMethod* set_SwAddrMethod = new SwAddrMethod();
		QComboBox* comboBox_SwAddrMethod = qobject_cast<QComboBox*>(tableWidget_SRInterface_element->cellWidget(row_set_VDP, 3));
		std::string item_comboBox_SwAddrMethod = comboBox_SwAddrMethod->currentText().toStdString();
		set_SwAddrMethod->setValue(item_comboBox_SwAddrMethod);

		SwCalibrationAccess* set_SwCalibrationAccess = new SwCalibrationAccess();
		QComboBox* comboBox_SwCalibrationAccess = qobject_cast<QComboBox*>(tableWidget_SRInterface_element->cellWidget(row_set_VDP, 1));
		std::string item_SwCalibrationAccess_Value = comboBox_SwCalibrationAccess->currentText().toStdString();
		set_SwCalibrationAccess->setValue(item_SwCalibrationAccess_Value);

		VariableDataPrototype* set_VariableDataPrototype = new VariableDataPrototype();

		//VariableDataPrototype，ID顺序！！！	
		std::string item_VariableDataPrototype_ID;
		if (row_set_VDP == 0 && id_index_SRInterfaces_element_top < 4)
		{
			id_index_SRInterfaces_element_top++;
			item_VariableDataPrototype_ID = "id_DataElements_" + std::to_string(id_index_SRInterfaces_element_top);//赋值，宁缺毋滥
		}
		else
		{
			id_index_SRInterfaces_element++;
			item_VariableDataPrototype_ID = "id_DataElements_" + std::to_string(id_index_SRInterfaces_element);//赋值
		}
		set_VariableDataPrototype->setID(item_VariableDataPrototype_ID);//设置
		//VariableDataPrototype，Name
		std::string item_VariableDataPrototype_Name = tableWidget_SRInterface_element->item(row_set_VDP, 0)->text().toStdString();//赋值
		set_VariableDataPrototype->setNAME(item_VariableDataPrototype_Name);
		//VariableDataPrototype，SwAddrMethod
		set_VariableDataPrototype->setSwAddrMethod(set_SwAddrMethod);
		//VariableDataPrototype，SwCalibrationAccess
		set_VariableDataPrototype->setSwCalibrationAccess(set_SwCalibrationAccess);//添加
		//set_variableDataPrototypeList，VariableDataPrototype
		set_variableDataPrototypeList.push_back(set_VariableDataPrototype);

	}//end get_variableDataPrototypeList
	//DataElements，set_variableDataPrototypeList
	set_DataElements->setVariableDataPrototypes(set_variableDataPrototypeList);
	//SRInterfaces_element，DataElements
	SenderReceiverInterface_element->setDataElements(set_DataElements);
}

void AUTOSARDictionaryDlg::XML_Write_ReceiverPorts()
{
	int row_set_table = ui->tableWidget_RP->rowCount();

	vector< ReceiverPortPrototype*>set_ReceiverPortPrototype_List;

	for (int i = 0; i < row_set_table; i++)
	{
		set_ReceiverPortPrototype_List.push_back(new ReceiverPortPrototype());
	}	

	int row_set = 0;
	for (auto set_ReceiverPortPrototypes_element : set_ReceiverPortPrototype_List)
	{
		//根据表格改变类的成员变量
		//Name
		QString item_name = ui->tableWidget_RP->item(row_set, 0)->text();
		std::string item_name_str = item_name.toStdString();//QString->string
		set_ReceiverPortPrototypes_element->setNAME(item_name_str);
		//Interfaces_ref_ID
		QComboBox* comboBox_Interfaces_ref_ID = qobject_cast<QComboBox*>(ui->tableWidget_RP->cellWidget(row_set, 1));
		std::string item_comboBox_Interfaces_ref_ID = comboBox_Interfaces_ref_ID->currentText().toStdString();
		set_ReceiverPortPrototypes_element->setINTERFACE_REF_ID(umap_SRname_SRid[item_comboBox_Interfaces_ref_ID]);
		//RP_ID
		std::string id_RP = "id_ReceiverPorts_" + std::to_string(row_set + 1);
		set_ReceiverPortPrototypes_element->setID(id_RP);
		//Period
		//Period* set_Period = new Period();
		//set_Period->setValue("111");
		//set_ReceiverPortPrototypes_element->setPeriod(set_Period);
		//ReceiverPortSpecs
		ReceiverPortSpecs* set_ReceiverPortSpecs = new ReceiverPortSpecs();
		vector<NonqueuedReceiverComSpec*> set_NonqueuedReceiverComSpecs_list;
		set_NonqueuedReceiverComSpecs_list.push_back(new NonqueuedReceiverComSpec());

		int row_set_below = 0;
		for (auto set_NonqueuedReceiverComSpecs_element : set_NonqueuedReceiverComSpecs_list)
		{
			//element_ref_id
			std::string item_above_SRname = umap_stackbelowID_table_RP[row_set + 2]->item(row_set_below, 0)->text().toStdString();
			std::string set_below_SRDEid = umap_SRDEname_SRDEid[item_above_SRname];
			set_NonqueuedReceiverComSpecs_element->setELEMENT_REF_ID(set_below_SRDEid);
			//AliveTimeout
			AliveTimeout* set_AliveTimeout = new AliveTimeout();
			std::string item_below_AliveTimeout = umap_stackbelowID_table_RP[row_set + 2]->item(row_set_below, 1)->text().toStdString();
			set_AliveTimeout->setValue(item_below_AliveTimeout);
			set_NonqueuedReceiverComSpecs_element->setAliveTimeout(set_AliveTimeout);
			//HandleNeverReceived
			HandleNeverReceived* set_HandleNeverReceived = new HandleNeverReceived();
			QComboBox* comboBox_HandleNeverReceived = qobject_cast<QComboBox*>(umap_stackbelowID_table_RP[row_set + 2]->cellWidget(row_set_below, 2));
			std::string item_comboBox_HandleNeverReceived = comboBox_HandleNeverReceived->currentText().toStdString();
			set_HandleNeverReceived->setValue(item_comboBox_HandleNeverReceived);
			set_NonqueuedReceiverComSpecs_element->setHandleNeverReceived(set_HandleNeverReceived);
			//InitValue
			InitValue* set_InitValue = new InitValue();
			std::string item_below_InitValue = umap_stackbelowID_table_RP[row_set + 2]->item(row_set_below, 3)->text().toStdString();
			//set_InitValue->setValue(item_below_InitValue);
			//InitValue新增新标签
			VALUE* set_VALUE = new VALUE();
			set_VALUE->setValue(item_below_InitValue);
			NUMERICALVALUESPECIFICATION* set_NUMERICALVALUESPECIFICATION = new NUMERICALVALUESPECIFICATION();
			set_NUMERICALVALUESPECIFICATION->setVALUE(set_VALUE);
			set_InitValue->setNUMERICALVALUESPECIFICATION(set_NUMERICALVALUESPECIFICATION);//

			set_NonqueuedReceiverComSpecs_element->setInitValue(set_InitValue);
			row_set_below++;
		}
		set_ReceiverPortSpecs->setNonqueuedReceiverComSpecs(set_NonqueuedReceiverComSpecs_list);
		set_ReceiverPortPrototypes_element->setReceiverPortSpecs(set_ReceiverPortSpecs);

		row_set++;
	}
	autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getReceiverPorts()->setReceiverPortPrototypes(set_ReceiverPortPrototype_List);
}

void AUTOSARDictionaryDlg::XML_Write_SenderPorts()
{
	int row_set_table = ui->tableWidget_SP->rowCount();

	vector<SenderPortPrototype*>set_SenderPortPrototype_List;

	for (int i = 0; i < row_set_table; i++)
	{
		set_SenderPortPrototype_List.push_back(new SenderPortPrototype());
	}

	int row_set = 0;
	for (auto set_SenderPortPrototypes_element : set_SenderPortPrototype_List)
	{
		//根据表格改变类的成员变量
		//Name
		QString item_name = ui->tableWidget_SP->item(row_set, 0)->text();
		std::string item_name_str = item_name.toStdString();//QString->string
		set_SenderPortPrototypes_element->setNAME(item_name_str);
		//Interfaces_ref_ID
		QComboBox* comboBox_Interfaces_ref_ID = qobject_cast<QComboBox*>(ui->tableWidget_SP->cellWidget(row_set, 1));
		std::string item_comboBox_Interfaces_ref_ID = comboBox_Interfaces_ref_ID->currentText().toStdString();
		set_SenderPortPrototypes_element->setINTERFACE_REF_ID(umap_SRname_SRid[item_comboBox_Interfaces_ref_ID]);
		//SP_ID
		std::string id_RP = "id_SenderPorts_" + std::to_string(row_set + 1);
		set_SenderPortPrototypes_element->setID(id_RP);

		SenderPortSpecs* set_SenderPortSpecs = new SenderPortSpecs();
		vector<NonqueuedSenderComSpec*> set_NonqueuedSenderComSpecs_list;
		set_NonqueuedSenderComSpecs_list.push_back(new NonqueuedSenderComSpec());

		int row_set_below = 0;
		for (auto set_NonqueuedSenderComSpecs_element : set_NonqueuedSenderComSpecs_list)
		{
			//element_ref_id
			std::string item_above_SRname = umap_stackbelowID_table_SP[row_set + 2]->item(row_set_below, 0)->text().toStdString();
			std::string set_below_SRDEid = umap_SRDEname_SRDEid[item_above_SRname];
			set_NonqueuedSenderComSpecs_element->setELEMENT_REF_ID(set_below_SRDEid);
			//InitValue
			InitValue* set_InitValue = new InitValue();
			std::string item_below_InitValue = umap_stackbelowID_table_SP[row_set + 2]->item(row_set_below, 1)->text().toStdString();
			//set_InitValue->setValue(item_below_InitValue);
			//InitValue新增新标签
			VALUE* set_VALUE = new VALUE();
			set_VALUE->setValue(item_below_InitValue);
			NUMERICALVALUESPECIFICATION* set_NUMERICALVALUESPECIFICATION = new NUMERICALVALUESPECIFICATION();
			set_NUMERICALVALUESPECIFICATION->setVALUE(set_VALUE);
			set_InitValue->setNUMERICALVALUESPECIFICATION(set_NUMERICALVALUESPECIFICATION);//
			set_NonqueuedSenderComSpecs_element->setInitValue(set_InitValue);

			row_set_below++;
		}

		set_SenderPortSpecs->setNonqueuedSenderComSpecs(set_NonqueuedSenderComSpecs_list);
		set_SenderPortPrototypes_element->setSenderPortSpecs(set_SenderPortSpecs);

		row_set++;
	}
	autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getSenderPorts()->setSenderPortPrototypes(set_SenderPortPrototype_List);
}

void AUTOSARDictionaryDlg::XML_Write_Runnables(int index_RunnablesEvent_top, int index_RunnablesEvent_element)
{
	int row_set_table = ui->tableWidget_Runnables->rowCount();
	vector<RunnableEntity*>set_RunnableEntity_List;
	for (int i = 0; i < row_set_table; i++)
	{
		set_RunnableEntity_List.push_back(new RunnableEntity());
	}
	int accessID = 1;

	int row_set = 0;
	for (auto set_RunnableEntity_element : set_RunnableEntity_List)
	{
		//根据表格改变类的成员变量
		QTableWidget* set_tableWidget_below = umap_stackbelowID_table_Runnables[row_set + 2];
		int rowrow = set_tableWidget_below->rowCount();
		//Name
		QString item_name = ui->tableWidget_Runnables->item(row_set, 0)->text();
		std::string item_name_str = item_name.toStdString();//QString->string
		set_RunnableEntity_element->setNAME(item_name_str);
		//symbol
		QString item_symbol = ui->tableWidget_Runnables->item(row_set, 1)->text();
		std::string item_symbol_str = item_symbol.toStdString();//QString->string
		Symbol* set_symbol = new Symbol();
		set_symbol->setValue(item_symbol_str);
		set_RunnableEntity_element->setSymbol(set_symbol);
		//CanBeInvokedConcurrently
		QComboBox* comboBox_CanBeInvokedConcurrently = qobject_cast<QComboBox*>(ui->tableWidget_Runnables->cellWidget(row_set, 2));
		std::string item_comboBox_CanBeInvokedConcurrently = comboBox_CanBeInvokedConcurrently->currentText().toStdString();
		CanBeInvokedConcurrently* set_CanBeInvokedConcurrently = new CanBeInvokedConcurrently();
		set_CanBeInvokedConcurrently->setValue(item_comboBox_CanBeInvokedConcurrently);
		set_RunnableEntity_element->setCanBeInvokedConcurrently(set_CanBeInvokedConcurrently);
		//ID
		std::string id_Runnables = "id_RUNNABLE-ENTITY_" + std::to_string(row_set + 1);
		set_RunnableEntity_element->setID(id_Runnables);
		//Events
		Events* set_Events = new Events();
		vector<EventPrototype*>set_EventPrototype_list;
		for (int row_set_below = 0; row_set_below < rowrow; row_set_below++)
		{
			//EventPrototype
			EventPrototype* set_EventPrototype = new EventPrototype();
			//name
			std::string set_event_name = set_tableWidget_below->item(row_set_below, 1)->text().toStdString();
			EventName* set_EventName = new EventName();
			set_EventName->setValue(set_event_name);
			set_EventPrototype->setEventName(set_EventName);
			//type
			QComboBox* comboBox_event_type = qobject_cast<QComboBox*>(set_tableWidget_below->cellWidget(row_set_below, 0));
			std::string item_comboBox_event_type = comboBox_event_type->currentText().toStdString();
			EventType* set_EventType = new EventType();
			set_EventType->setValue(item_comboBox_event_type);
			set_EventPrototype->setEventType(set_EventType);
			//ID，宁缺毋滥
			std::string set_event_id;
			if (row_set_below == 0 && index_RunnablesEvent_top <= 3)
			{
				set_event_id = "id_EVENT_" + std::to_string(index_RunnablesEvent_top);
				index_RunnablesEvent_top++;
			}
			else
			{
				set_event_id = "id_EVENT_" + std::to_string(index_RunnablesEvent_element);
				index_RunnablesEvent_element++;
			}
			set_EventPrototype->setID(set_event_id);
			set_EventPrototype_list.push_back(set_EventPrototype);	
		}
		set_Events->setEventPrototypes(set_EventPrototype_list);
		set_RunnableEntity_element->setEvents(set_Events);
		//Access
		//标记用到哪个access
		std::vector<int>event_access_flg = { 0,0,0,0 };
		DataReadAccess* set_DataReadAccess = new DataReadAccess();
		vector<VariableAccess*>set_VariableAccesses_dataRead_list;
		DataWriteAccess* set_DataWriteAccess = new DataWriteAccess();
		vector<VariableAccess*>set_VariableAccess_dataWrite_list;
		ReadLocalAccess* set_ReadLocalAccess = new ReadLocalAccess();
		vector<VariableAccess*>set_VariableAccess_readLocal_list;
		WriteLocalAccess* set_WriteLocalAccess = new WriteLocalAccess();
		vector<VariableAccess*>set_VariableAccess_writeLocal_list;

		for (int j = RunnableEntity_nameConnectComClass_list_list.size(); j < row_set_table; j++)
		{
			RunnableEntity_nameConnectComClass_list_list.push_back(std::vector < std::string>{});
			RunnableEntity_isInDirection_list_list.push_back(std::vector<bool>{});
		}

		for (int j = 0; j < RunnableEntity_nameConnectComClass_list_list[row_set].size(); j++)
		{
			std::regex keyWordRPORTReg("RPORT.*"); std::regex regex_pattern_RP(R"(RPORT)");
			std::regex keyWordPPORTReg("PPORT.*"); std::regex regex_pattern_SP(R"(PPORT)");
			std::regex keyWordIRVReg("IRV.*"); std::regex regex_pattern_IRV(R"(IRV)");
			bool matchRPORTRes = std::regex_match(RunnableEntity_nameConnectComClass_list_list[row_set][j], keyWordRPORTReg);
			bool matchPPORTRes = std::regex_match(RunnableEntity_nameConnectComClass_list_list[row_set][j], keyWordPPORTReg);
			bool matchIRVRes = std::regex_match(RunnableEntity_nameConnectComClass_list_list[row_set][j], keyWordIRVReg);

			//Data-Read-Access
			if (matchRPORTRes && RunnableEntity_isInDirection_list_list[row_set][j])
			{
				event_access_flg[0] = 1;
				std::string RPORT_to_rport = std::regex_replace(RunnableEntity_nameConnectComClass_list_list[row_set][j], regex_pattern_RP, "r_port");
				RPORT_to_rport[6]--;
				if (RPORT_to_rport[6] == '0') RPORT_to_rport = RPORT_to_rport.substr(0, 6);
				VariableAccess* set_VariableAccess_dataRead = new VariableAccess();
				set_VariableAccess_dataRead->setID("id_VARIABLE-ACCESS_" + std::to_string(accessID));
				accessID++;
				PortPrototypeRef* set_PortPrototypeRef_dataRead = new PortPrototypeRef();
				set_PortPrototypeRef_dataRead->setPORT_REF_ID(umap_mappings_Inports_Source_RPrefID[RPORT_to_rport]);
				set_VariableAccess_dataRead->setPortPrototypeRef(set_PortPrototypeRef_dataRead);
				set_VariableAccesses_dataRead_list.push_back(set_VariableAccess_dataRead);
			}
			//Data-Write-Access
			else if (matchPPORTRes && !RunnableEntity_isInDirection_list_list[row_set][j])
			{
				event_access_flg[1] = 1;
				std::string PPORT_to_pport = std::regex_replace(RunnableEntity_nameConnectComClass_list_list[row_set][j], regex_pattern_SP, "p_port");
				PPORT_to_pport[6]--;
				if (PPORT_to_pport[6] == '0') PPORT_to_pport = PPORT_to_pport.substr(0, 6);
				VariableAccess* set_VariableAccess_dataWrite = new VariableAccess();
				set_VariableAccess_dataWrite->setID("id_VARIABLE-ACCESS_" + std::to_string(accessID));
				accessID++;
				PortPrototypeRef* set_PortPrototypeRef_dataWrite = new PortPrototypeRef();
				//更改
				set_PortPrototypeRef_dataWrite->setPORT_REF_ID(umap_mappings_Outports_Source_SPrefID[PPORT_to_pport]);
				set_VariableAccess_dataWrite->setPortPrototypeRef(set_PortPrototypeRef_dataWrite);
				set_VariableAccess_dataWrite_list.push_back(set_VariableAccess_dataWrite);
			}
			//Read-Local-Access
			else if (matchIRVRes && RunnableEntity_isInDirection_list_list[row_set][j])
			{
				event_access_flg[2] = 1;
				std::string IRV_to_iRV = std::regex_replace(RunnableEntity_nameConnectComClass_list_list[row_set][j], regex_pattern_IRV, "iRV");
				char tmp_IRV_number = IRV_to_iRV[IRV_to_iRV.size() - 1];
				IRV_to_iRV = IRV_to_iRV + "_";
				IRV_to_iRV = IRV_to_iRV + tmp_IRV_number;
				qDebug() << "IRV_to_iRV_read" << QString::fromStdString(IRV_to_iRV);
				VariableAccess* set_VariableAccess_readLocal = new VariableAccess();
				set_VariableAccess_readLocal->setID("id_VARIABLE-ACCESS_" + std::to_string(accessID));
				accessID++;
				LocalPrototypeRef* set_LocalPrototypeRef_readLocal = new LocalPrototypeRef();
				set_LocalPrototypeRef_readLocal->setLOCAL_REF_ID(umap_mappings_DataTransfers_Source_IRVrefID[IRV_to_iRV]);
				set_VariableAccess_readLocal->setLocalPrototypeRef(set_LocalPrototypeRef_readLocal);
				set_VariableAccess_readLocal_list.push_back(set_VariableAccess_readLocal);
			}
			//Write-Local-Access
			else if (matchIRVRes && !RunnableEntity_isInDirection_list_list[row_set][j])
			{
				event_access_flg[3] = 1;
				std::string IRV_to_iRV = std::regex_replace(RunnableEntity_nameConnectComClass_list_list[row_set][j], regex_pattern_IRV, "iRV");
				char tmp_IRV_number = IRV_to_iRV[IRV_to_iRV.size() - 1];
				IRV_to_iRV = IRV_to_iRV + "_";
				IRV_to_iRV = IRV_to_iRV + tmp_IRV_number;
				qDebug() << "IRV_to_iRV_write" << QString::fromStdString(IRV_to_iRV);
				VariableAccess* set_VariableAccess_writeLocal = new VariableAccess();
				set_VariableAccess_writeLocal->setID("id_VARIABLE-ACCESS_" + std::to_string(accessID));
				accessID++;
				LocalPrototypeRef* set_LocalPrototypeRef_readWrite = new LocalPrototypeRef();
				set_LocalPrototypeRef_readWrite->setLOCAL_REF_ID(umap_mappings_DataTransfers_Source_IRVrefID[IRV_to_iRV]);
				set_VariableAccess_writeLocal->setLocalPrototypeRef(set_LocalPrototypeRef_readWrite);
				set_VariableAccess_writeLocal_list.push_back(set_VariableAccess_writeLocal);
			}
		}
		if (event_access_flg[0])
		{
			set_DataReadAccess->setVariableAccesses(set_VariableAccesses_dataRead_list);
			set_RunnableEntity_element->setDataReadAccess(set_DataReadAccess);
		}
		if (event_access_flg[1])
		{
			set_DataWriteAccess->setVariableAccesses(set_VariableAccess_dataWrite_list);
			set_RunnableEntity_element->setDataWriteAccess(set_DataWriteAccess);
		}
		if (event_access_flg[2])
		{
			set_ReadLocalAccess->setVariableAccesses(set_VariableAccess_readLocal_list);
			set_RunnableEntity_element->setReadLocalAccess(set_ReadLocalAccess);
		}
		if (event_access_flg[3])
		{
			set_WriteLocalAccess->setVariableAccesses(set_VariableAccess_writeLocal_list);
			set_RunnableEntity_element->setWriteLocalAccess(set_WriteLocalAccess);
		}

		row_set++;
	}
	autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getRunnables()->setRunnableEntities(set_RunnableEntity_List);
}

void AUTOSARDictionaryDlg::XML_Write_IRV()
{
	int row_set_table = ui->tableWidget_IRV->rowCount();
	vector< VariableDataPrototype*>set_VariableDataPrototype_List;

	for (int i = 0; i < row_set_table; i++)
	{
		set_VariableDataPrototype_List.push_back(new VariableDataPrototype());
	}

	int row_set_SW = 0;
	for (auto set_VariableDataPrototypes_element : set_VariableDataPrototype_List)
	{
		//根据表格改变类的成员变量
		//ID
		std::string item_id = "id_IRV_" + to_string(row_set_SW + 1);
		set_VariableDataPrototypes_element->setID(item_id);
		//Name
		QString item_name = ui->tableWidget_IRV->item(row_set_SW, 0)->text();
		std::string item_name_str = item_name.toStdString();//QString->string
		set_VariableDataPrototypes_element->setNAME(item_name_str);
		//SwCalibrationAccess
		QComboBox* comboBox_swc = qobject_cast<QComboBox*>(ui->tableWidget_IRV->cellWidget(row_set_SW, 1));
		std::string item_swc = comboBox_swc->currentText().toStdString();
		SwCalibrationAccess* set_SwCalibrationAccess = new SwCalibrationAccess();
		set_SwCalibrationAccess->setValue(item_swc);
		set_VariableDataPrototypes_element->setSwCalibrationAccess(set_SwCalibrationAccess);
		//package
		QComboBox* comboBox_swad = qobject_cast<QComboBox*>(ui->tableWidget_IRV->cellWidget(row_set_SW, 3));
		std::string item_swad = comboBox_swad->currentText().toStdString();
		SwAddrMethod* set_SwAddrMethod = new SwAddrMethod();
		set_SwAddrMethod->setValue(item_swad);
		set_VariableDataPrototypes_element->setSwAddrMethod(set_SwAddrMethod);

		row_set_SW++;
	}
	autosar->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getIRV()->getIRVS()->setVariableDataPrototypes(set_VariableDataPrototype_List);
}

void AUTOSARDictionaryDlg::XML_Write_SwAddrMethods()
{
	int row_set_table = ui->tableWidget_SW->rowCount();

	vector<SwAddrMethodPrototype*>set_SwAddrMethodPrototype_List;

	for (int i = 0; i < row_set_table; i++)
	{
		set_SwAddrMethodPrototype_List.push_back(new SwAddrMethodPrototype());
	}

	int row_set_SW = 0;
	for (auto set_SwAddrMethodPrototype_element : set_SwAddrMethodPrototype_List)
	{
		//根据表格改变类的成员变量
		//Name
		QString item_name = ui->tableWidget_SW->item(row_set_SW, 0)->text();
		std::string item_name_str = item_name.toStdString();//QString->string
		set_SwAddrMethodPrototype_element->setNAME(item_name_str);
		//isService
		QComboBox* comboBox_sectionType = qobject_cast<QComboBox*>(ui->tableWidget_SW->cellWidget(row_set_SW, 1));
		std::string item_sectionType = comboBox_sectionType->currentText().toStdString();
		set_SwAddrMethodPrototype_element->setSECTION_TYPE(item_sectionType);
		//package
		set_SwAddrMethodPrototype_element->setEXPORT_XML_FILE("$ModelName_datatype.arxml");

		row_set_SW++;
	}
	autosar->getAUTOSARDictionary().at(0)->getMethods()->getSwAddrMethods()->setSwAddrMethodPrototypes(set_SwAddrMethodPrototype_List);
}

//显示DictionaryAddPortsDialog，显示页面
void AUTOSARDictionaryDlg::on_AddButton_t1_clicked()
{
	if (button_flg) DictionaryAddPortsDialog->show();
	else Empty_Button_Warning();
}

//用于deleteButton
void AUTOSARDictionaryDlg::on_tableWidget_itemClicked(QTableWidgetItem *item)
{
	if (button_flg) clicked_tableRow = item->row();
}

//删除表格行
void AUTOSARDictionaryDlg::on_DeleteButton_t1_clicked()
{
	if (button_flg)
	{
		if (clicked_tableRow >= 0 && clicked_tableRow < tableWidget_here->rowCount())
		{
			tableWidget_here->removeRow(clicked_tableRow);
			clicked_tableRow = -1;
		}
	}
	else Empty_Button_Warning();
}

//写入xml，判断哪些需要写入xml
void AUTOSARDictionaryDlg::on_ApplyButton_t1_clicked()
{
	if (button_flg)
	{
		XML_WriteAll();
		Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
		string xmlConfigPath = util4ConfigXML->getWorkPath() + "/" + util4ConfigXML->getNameXmlConfiguration();
		autosar->writeFile(xmlConfigPath);
		//autosar->writeFile("autosar_configuration.xml");
		this->close();
	}
	else Empty_Button_Warning();
}

//如果直接点击按钮会警告
void AUTOSARDictionaryDlg::Empty_Button_Warning()
{
	QMessageBox messageBox;
	messageBox.setWindowTitle("Note");
	messageBox.setText("Please select a directory object.        ");
	messageBox.setButtonText(QMessageBox::Ok, "OK");
	messageBox.exec();
}

//目录索引换页
void AUTOSARDictionaryDlg::DirectoryClicked(QTreeWidgetItem* item)
{
	button_flg = 1;

	tableWidget_here = ui->tableWidget_MS; //TODO 这一块先附上值是什么意思呢？tableWidget_MS界面有什么意义呢

	ui->stackedWidget->setCurrentIndex(0);
	// 获取点击选项的目录标题
	clickedText = item->text(0);
	qDebug() << "Clicked Text:" << clickedText;

	QString ports_text;
	QVector<QString> HeaderLabels;
	QVector<QVector<QString>> AddElements;

	if (clickedText == "AUTOSAR")
	{
		selectedIndex = 0;
		HeaderLabels = {};
		AddElements = { {} };
	}
	else if (clickedText == "AtomicComponents")
	{
		//tableWidget_here = ui->tableWidget_Atomic;
		ports_text = "AtomicComponents:";
		HeaderLabels = {};
		HeaderLabels << "Name" << "Kind" << "Exported XML File";
		AddElements = { {model_name},{"Application"},{"$ModelName_component.arxml"} };

		selectedIndex = 1;
	}
	else if (clickedText == model_name)
	{
		selectedIndex = 2;
		HeaderLabels = {};
		AddElements = { {} };
	}
	else if (clickedText == "ReceiverPorts")
	{
		tableWidget_here = ui->tableWidget_RP;
		ports_text = "Receiver Ports:";
		HeaderLabels = {};
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		QVector<QString>AddPorts_Interfaces_RP;
		for (auto SR_name : SR_names) AddPorts_Interfaces_RP.push_back(SR_name);
		AddElements << QVector<QString>{"New"} << AddPorts_Interfaces_RP << QVector<QString>{"Receiver"};

		selectedIndex = 3;
		RP_write_flg = 1;
	}
	else if (clickedText == "SenderPorts")
	{
		tableWidget_here = ui->tableWidget_SP;
		ports_text = "Sender Ports:";
		HeaderLabels = {};
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		QVector<QString>AddPorts_Interfaces_SP;
		for (auto SR_name : SR_names) AddPorts_Interfaces_SP.push_back(SR_name);
		AddElements << QVector<QString>{"New"} << AddPorts_Interfaces_SP << QVector<QString>{"Sender"};

		selectedIndex = 4;
		SP_write_flg = 1;
	}
	else if (clickedText == "SenderReceiverPorts")
	{
		tableWidget_here = ui->tableWidget_SRP;
		ports_text = "SenderReceiver Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		QVector<QString>AddPorts_Interfaces_SRP;
		for (auto SR_name : SR_names) AddPorts_Interfaces_SRP.push_back(SR_name);
		AddElements << QVector<QString>{"New"} << AddPorts_Interfaces_SRP << QVector<QString>{"SenderReceiver"};

		selectedIndex = 5;
		ui->tableWidget_SRP->setColumnCount(2);															//这一块能看到设置Name和Interface，其余都看不到
		ui->tableWidget_SRP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "ModeReceiverPorts")
	{
		tableWidget_here = ui->tableWidget_MRP;
		ports_text = "ModeReceiver Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"ModeReceiver"};

		selectedIndex = 6;
		ui->tableWidget_MRP->setColumnCount(2);
		ui->tableWidget_MRP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "ModeSenderPorts")
	{
		tableWidget_here = ui->tableWidget_MSP;
		ports_text = "ModeSender Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"ModeSender"};

		selectedIndex = 7;
		ui->tableWidget_MSP->setColumnCount(2);
		ui->tableWidget_MSP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "ClientPorts")
	{
		tableWidget_here = ui->tableWidget_CP;
		ports_text = "Client Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"Client"};

		selectedIndex = 8;
		ui->tableWidget_CP->setColumnCount(2);
		ui->tableWidget_CP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");

	}
	else if (clickedText == "ServerPorts")
	{
		tableWidget_here = ui->tableWidget_ServerPorts;
		ports_text = "Server Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"Server"};

		selectedIndex = 9;
		ui->tableWidget_ServerPorts->setColumnCount(2);
		ui->tableWidget_ServerPorts->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "NvReceiverPorts")
	{
		tableWidget_here = ui->tableWidget_NvRP;
		ports_text = "Nonvolatile Receiver Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"NvReceiver"};

		selectedIndex = 10;
		ui->tableWidget_NvRP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "NvSenderPorts")
	{
		tableWidget_here = ui->tableWidget_NvSP;
		ports_text = "Nonvolatile Sender Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"NvSender"};

		selectedIndex = 11;
		ui->tableWidget_NvSP->setColumnCount(2);
		ui->tableWidget_NvSP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "NvSenderReceiverPorts")
	{
		tableWidget_here = ui->tableWidget_NvRP;
		ports_text = "Nonvolatile SenderReceiver Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"NvSenderReceiver"};

		selectedIndex = 12;
		ui->tableWidget_NvRP->setColumnCount(2);
		ui->tableWidget_NvRP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "ParameterReceiverPorts")
	{
		tableWidget_here = ui->tableWidget_PRP;
		ports_text = "ParameterReceiver Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"ParameterReceiver"};

		selectedIndex = 13;
		ui->tableWidget_PRP->setColumnCount(2);
		ui->tableWidget_PRP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "TriggerReceiverPorts")
	{
		tableWidget_here = ui->tableWidget_TRP;
		ports_text = "TriggerReceiver Ports:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "Type";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{} << QVector<QString>{"TriggerReceiver"};

		selectedIndex = 14;
		ui->tableWidget_TRP->setColumnCount(2);
		ui->tableWidget_TRP->setHorizontalHeaderLabels(QStringList() << "Name" << "Interface");
	}
	else if (clickedText == "Runnables")
	{
		tableWidget_here = ui->tableWidget_Runnables;
		ports_text = "Runnables:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Interface" << "canBelnvokedConcurrently";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"New"} << QVector<QString>{"false", "true"};

		selectedIndex = 15;
		Runnables_write_flg = 1;
	}
	else if (clickedText == "IRV")
	{
		tableWidget_here = ui->tableWidget_IRV;
		ports_text = "IRV:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"ReadOnly", "ReadWrite", "NotAccessible"} << QVector<QString>{""} << QVector<QString>{"None", "CONST", "Var"};

		selectedIndex = 16;
		IRV_write_flg = 1;
	}
	else if (clickedText == "Parameters")
	{
		tableWidget_here = ui->tableWidget_Parameters;
		ports_text = "Parameters:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"ReadOnly", "ReadWrite", "NotAccessible"} << QVector<QString>{""} << QVector<QString>{"None", "CONST", "Var"};

		selectedIndex = 17;
		ui->tableWidget_Parameters->setColumnCount(4);
		ui->tableWidget_Parameters->setHorizontalHeaderLabels(QStringList() << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod");
	}
	else if (clickedText == "S-R Interfaces")
	{
		tableWidget_here = ui->tableWidget_SR;
		ports_text = "S-R Interfaces:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "IsService" << "Number of Data Elements";

		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"false", "true"} << QVector<QString>{"2"};

		selectedIndex = 18;
		SR_write_flg = 1;
	}
	else if (clickedText == "In1_1s")
	{
		selectedIndex = 19;
		SR_write_flg = 1;

	}
	else if (clickedText == "DataElements(In1_1s)")
	{
		tableWidget_here = ui->tableWidget_In11de;
		ports_text = "DataElements(In1_1s):";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"ReadOnly", "ReadWrite", "NotAccessible"} << QVector<QString>{""} << QVector<QString>{"None", "CONST", "VAR"};

		selectedIndex = 20;
		SR_write_flg = 1;

	}
	else if (clickedText == "In2_2s")
	{
		selectedIndex = 21;
		SR_write_flg = 1;

	}
	else if (clickedText == "DataElements(In2_2s)")
	{
		tableWidget_here = ui->tableWidget_In22de;
		ports_text = "DataElements(In2_2s):";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"ReadOnly", "ReadWrite", "NotAccessible"} << QVector<QString>{""} << QVector<QString>{"None", "CONST", "VAR"};

		selectedIndex = 22;
		SR_write_flg = 1;
	}
	else if (clickedText == "Out1")
	{
		selectedIndex = 23;
		SR_write_flg = 1;

	}
	else if (clickedText == "DataElements(Out1)")
	{
		tableWidget_here = ui->tableWidget_out1de;
		ports_text = "DataElements(Out1):";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"ReadOnly", "ReadWrite", "NotAccessible"} << QVector<QString>{""} << QVector<QString>{"None", "CONST", "VAR"};

		selectedIndex = 24;
		SR_write_flg = 1;

	}
	else if (clickedText == "Out2")
	{
		selectedIndex = 25;
		SR_write_flg = 1;

	}
	else if (clickedText == "DataElements(Out2)")
	{
		tableWidget_here = ui->tableWidget_out2de;
		ports_text = "DataElements(Out2):";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"ReadOnly", "ReadWrite", "NotAccessible"} << QVector<QString>{""} << QVector<QString>{"None", "CONST", "VAR"};

		selectedIndex = 26;
		SR_write_flg = 1;

	}
	else if (clickedText == "M-S Interfaces")
	{
		tableWidget_here = ui->tableWidget_MS;
		ports_text = "Mode Switch Interfaces:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Mode Group" << "IsService";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"New"} << QVector<QString>{"true", "false"};

		selectedIndex = 27;
		ui->tableWidget_MS->setColumnCount(3);
		ui->tableWidget_MS->setHorizontalHeaderLabels(QStringList() << "Name" << "ModeGroup" << "IsService");
	}
	else if (clickedText == "NV Interfaces")
	{
		tableWidget_here = ui->tableWidget_Nv;
		ports_text = "Nonvolatile Data Interfaces:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "IsService" << "Number of Data Elements";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"false", "true"} << QVector<QString>{"2"};

		selectedIndex = 28;
		ui->tableWidget_Nv->setColumnCount(2);
		ui->tableWidget_Nv->setHorizontalHeaderLabels(QStringList() << "Name" << "IsService");
	}
	else if (clickedText == "C-S Interfaces")
	{
		tableWidget_here = ui->tableWidget_CS;
		ports_text = "Client Server Interfaces:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "IsService" << "Number of Options";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"false", "true"} << QVector<QString>{"1"};

		selectedIndex = 29;
		ui->tableWidget_CS->setColumnCount(2);
		ui->tableWidget_CS->setHorizontalHeaderLabels(QStringList() << "Name" << "IsService");
	}
	else if (clickedText == "Parameter Interfaces")
	{
		tableWidget_here = ui->tableWidget_PI;
		ports_text = "Parameter Interfaces:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "IsService" << "Number of Data Elements";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"false", "true"} << QVector<QString>{"2"};

		selectedIndex = 30;
		ui->tableWidget_PI->setColumnCount(2);
		ui->tableWidget_PI->setHorizontalHeaderLabels(QStringList() << "Name" << "IsService");
	}
	else if (clickedText == "Trigger Interfaces")
	{
		tableWidget_here = ui->tableWidget_TI;
		ports_text = "Trigger Interfaces:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "IsService" << "Number of Triggers";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"false", "true"} << QVector<QString>{"1"};

		selectedIndex = 31;
		ui->tableWidget_TI->setColumnCount(2);
		ui->tableWidget_TI->setHorizontalHeaderLabels(QStringList() << "Name" << "IsService");
	}
	else if (clickedText == "CompuMethods")
	{
		tableWidget_here = ui->tableWidget_CM;
		ports_text = "CompuMethods:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "Category" << "Unit" << "DisplayFormat" << "Package" << "Simulink DataTypes";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{ "Identical", "Linear", "Textable"} << QVector<QString>{"NoUnit"}
		<< QVector<QString>{""} << QVector<QString>{"/DataTypes/CompuMethods"} << QVector<QString>{"Select ...", "enum:"};

		selectedIndex = 32;
		ui->tableWidget_CM->setColumnCount(6);
		ui->tableWidget_CM->setHorizontalHeaderLabels(QStringList() << "Name" << "Category" << "Unit" << "DisplayFormat" << "Package" << "Simulink DataTypes");
	}
	else if (clickedText == "SwAddrMethods")
	{
		tableWidget_here = ui->tableWidget_SW;
		ports_text = "SwAddrMethods:";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "SectionType";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"CalibrationVariables", "Calprm", "Code", "ConfigData", "Const", "ExcludeFromFlash", "Var"};

		selectedIndex = 33;
		SwAM_write_flg = 1;
	}
	else if (clickedText == "XML Options")
	{
		selectedIndex = 34;
	}
	else if (umap_table_stackID.find(clickedText) != umap_table_stackID.end())
	{
		selectedIndex = umap_table_stackID[clickedText];
		qDebug() << "umap_table_stackID" << selectedIndex;

		tableWidget_here = umap_stackID_table[umap_table_stackID[clickedText]];
		ports_text = "DataElements(Out2):";
		HeaderLabels.clear();
		HeaderLabels << "Name" << "SwCalibrationAccess" << "DisplayFormat" << "SwAddrMethod";
		AddElements.clear();
		AddElements << QVector<QString>{"New"} << QVector<QString>{"ReadOnly", "ReadWrite", "NotAccessible"} << QVector<QString>{""} << QVector<QString>{"None", "CONST", "VAR"};

	}
	ui->stackedWidget->setCurrentIndex(selectedIndex);

	////新增单元格居中
	if (!tableWidget_here) return;
	QFontMetrics fontMetrics(tableWidget_here->font());
	for (int i = 0; i < tableWidget_here->columnCount(); i++) {
		for (int j = 0; j < tableWidget_here->rowCount(); j++) {
			QTableWidgetItem* item = tableWidget_here->item(j, i);
			if (item) {
				int textWidth = fontMetrics.width(item->text());
				int tableWidth = tableWidget_here->columnWidth(i);
				item->setTextAlignment(Qt::AlignCenter);
			}
		}
	}

	//传递给DictionaryAddPortsDialog，用于Add页面的信息构建
	//emit sendClickedAndPortsText(clickedText, ports_text, HeaderLabels, AddElements); //TODO 这个信号没有绑定
	DictionaryMediator::getInstance().setAUTOSARDictionaryData(clickedText, ports_text, HeaderLabels, AddElements);
	//emit DictionaryMediator::getInstance().autosarDictionaryDataChanged();

	//Add触发页
	DictionaryAddPortsDialog = new DictionaryAddPorts(this);	//新建add页
	DictionaryAddPortsDialog->setWindowTitle("Add Ports");
	QIcon windowIcon_DictionaryAddPortsDialog(":/images/images/sim.jpg");
	this->setWindowIcon(windowIcon_DictionaryAddPortsDialog);

//	connect(ui->AddButton_t1, &QPushButton::clicked, this, &AUTOSARDictionaryDlg::on_AddButton_t1_clicked); //本页面add按钮按下
	connect(DictionaryAddPortsDialog, &DictionaryAddPorts::sendAddTableData, this, &AUTOSARDictionaryDlg::ReceiveAddTableData); //add页面中，当用户点击add的按钮后，首先激发函数，然后激发该信号
	connect(tableWidget_here, &QTableWidget::itemClicked, this, &AUTOSARDictionaryDlg::on_tableWidget_itemClicked); //更新clicked_tableRow的索引目录
//  connect(ui->DeleteButton_t1, &QPushButton::clicked, this, &AUTOSARDictionaryDlg::on_DeleteButton_t1_clicked);  //点击删除按钮后的操作
//  connect(ui->ApplyButton_t1, &QPushButton::clicked, this, &AUTOSARDictionaryDlg::on_ApplyButton_t1_clicked);   //点击应用，应该会写文件
}
