#include "MappingsSWComponent.h"
#include "MediumSWC.h"
#include "Util4ConfigXML.h"

#include<utils.h>
#define ClassMgrPtr MwAppPtr->GetClassManager()

MappingsSWComponent::MappingsSWComponent(QWidget *parent)
	: QDialog(parent)
{
	//XML_Preload();  //从XML读信息，并写入到了h文件的各个mappings和list中


}

/**设置UI界面，并且将内容的wdget与tabChanged槽函数绑定**/
void MappingsSWComponent::SetupUI()
{
	ui.setupUi(this);

	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

	tabWidget_overall = new QTabWidget(this);
	//Functions
	QWidget* tabPage_Functions = new QWidget(); tabWidget_overall->addTab(tabPage_Functions, "Functions");
	tableWidget_Functions = new QTableWidget();
	int column__Functions = 2;
	tableWidget_Functions->setColumnCount(column__Functions);
	QStringList headers_Functions; headers_Functions << "Source" << "Runnable";
	tableWidget_Functions->setHorizontalHeaderLabels(headers_Functions);
	QVBoxLayout* layout_Functions = new QVBoxLayout(); layout_Functions->addWidget(tableWidget_Functions); 
	tabPage_Functions->setLayout(layout_Functions);
	//Inports
	QWidget* tabPage_Inports = new QWidget(); tabWidget_overall->addTab(tabPage_Inports, "Inports");
	tableWidget_Inports = new QTableWidget();
	tableWidget_Inports->setColumnCount(4);
	QStringList headers_Inports; headers_Inports << "Source" << "DataAccessMode" << "Port" << "Element";
	tableWidget_Inports->setHorizontalHeaderLabels(headers_Inports);
	QVBoxLayout* layout_Inports = new QVBoxLayout(); layout_Inports->addWidget(tableWidget_Inports);
	tabPage_Inports->setLayout(layout_Inports);
	//Outports
	QWidget* tabPage_Outports = new QWidget(); tabWidget_overall->addTab(tabPage_Outports, "Outports");
	tableWidget_Outports = new QTableWidget();
	tableWidget_Outports->setColumnCount(4);
	QStringList headers_Outports; headers_Outports << "Source" << "DataAccessMode" << "Port" << "Element";
	tableWidget_Outports->setHorizontalHeaderLabels(headers_Outports);
	QVBoxLayout* layout_Outports = new QVBoxLayout(); layout_Outports->addWidget(tableWidget_Outports);
	tabPage_Outports->setLayout(layout_Outports);
	//Signals/States
	QWidget* tabPage_SignalsStates = new QWidget(); tabWidget_overall->addTab(tabPage_SignalsStates, "Signals/States");
	tableWidget_States = new QTableWidget();
	tableWidget_States->setColumnCount(3);
	QStringList headers_SignalsStates; headers_SignalsStates << "Source" << "Mapped To" << "Path";
	tableWidget_States->setHorizontalHeaderLabels(headers_SignalsStates);
	QVBoxLayout* layout_SignalsStates = new QVBoxLayout(); layout_SignalsStates->addWidget(tableWidget_States);
	tabPage_SignalsStates->setLayout(layout_SignalsStates);
	//Data Transfers
	QWidget* tabPage_DataTransfers = new QWidget(); tabWidget_overall->addTab(tabPage_DataTransfers, "Data Transfers");
	tableWidget_DataTransfers = new QTableWidget();
	tableWidget_DataTransfers->setColumnCount(3);
	QStringList headers_DataTransfers; headers_DataTransfers << "Source" << "IrvAccessMode" << "IrvName";
	tableWidget_DataTransfers->setHorizontalHeaderLabels(headers_DataTransfers);
	QVBoxLayout* layout_DataTransfers = new QVBoxLayout(); layout_DataTransfers->addWidget(tableWidget_DataTransfers);
	tabPage_DataTransfers->setLayout(layout_DataTransfers);

	tabWidget_overall->setCurrentIndex(0);

	button_configurate = new QPushButton("Configurate");
	button_apply = new QPushButton("Apply");
	button_refresh = new QPushButton("Refresh");

	QSpacerItem *spacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
	QHBoxLayout *layout_buttons = new QHBoxLayout();
	layout_buttons->addWidget(button_configurate);
	layout_buttons->addWidget(button_apply);
	layout_buttons->addWidget(button_refresh);
	layout_buttons->addItem(spacer);

	QVBoxLayout* mainLayout = new QVBoxLayout(this); 
	mainLayout->addLayout(layout_buttons);
	mainLayout->addWidget(tabWidget_overall); 
	setLayout(mainLayout);

	connect(tabWidget_overall, &QTabWidget::currentChanged, this, &MappingsSWComponent::tabChanged);
}

MappingsSWComponent::~MappingsSWComponent() {}

void MappingsSWComponent::XML_Preload()
{
	page_index = 0;
	button_configurate_flg = { 1,1,1,1,1 };
	autosar_map = new AUTOSAR();
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	string xmlConfigPath = util4ConfigXML->getWorkPath() + "/" + util4ConfigXML->getNameXmlConfiguration();
	autosar_map->loadFile(xmlConfigPath);
	//autosar_map->loadFile("autosar_configuration.xml");

//Functions
	//Dictionary
	get_Dictionary_RunnableEntity_List=autosar_map->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getRunnables()->getRunnableEntities();
	for (auto get_Dictionary_RunnableEntity_element : get_Dictionary_RunnableEntity_List)
	{
		umap_Dictionary_REid_REname.insert(pair<std::string, std::string>(get_Dictionary_RunnableEntity_element->getID(), get_Dictionary_RunnableEntity_element->getNAME()));
		umap_Dictionary_REname_REid.insert(pair<std::string, std::string>(get_Dictionary_RunnableEntity_element->getNAME(), get_Dictionary_RunnableEntity_element->getID()));
	}
	//Mappings
	get_Mappings_FunctionPrototype_List = autosar_map->getCodeMappings().at(0)->getFunctions()->getFunctionPrototypes();

//SR
	get_Dictionary_SRInterface_List = autosar_map->getAUTOSARDictionary().at(0)->getInterfaces()->getSRInterfaces()->getSenderReceiverInterfaces();
	for (auto get_Dictionary_SRInterface_element : get_Dictionary_SRInterface_List)
	{
		vector<std::string>get_Dictionary_SRDEnames;
		vector<VariableDataPrototype*>get_Dictionary_VariableDataPrototype_List = get_Dictionary_SRInterface_element->getdataElements()->getVariableDataPrototypes();
		for (auto get_Dictionary_VariableDataPrototype_element : get_Dictionary_VariableDataPrototype_List)
		{
			get_Dictionary_SRDEnames.push_back(get_Dictionary_VariableDataPrototype_element->getNAME());
		}
		umap_Dictionary_SRid_SRDEnames.insert(pair<std::string, vector<std::string>>(get_Dictionary_SRInterface_element->getID(), get_Dictionary_SRDEnames));
	}
//Inports
	//Dictionary
	get_Dictionary_ReceiverPortPrototype_List=autosar_map->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getReceiverPorts()->getReceiverPortPrototypes();
	for (auto get_Dictionary_ReceiverPortPrototype_element : get_Dictionary_ReceiverPortPrototype_List)
	{
		umap_Dictionary_RPid_RPname.insert(pair<std::string, std::string>(get_Dictionary_ReceiverPortPrototype_element->getID(), get_Dictionary_ReceiverPortPrototype_element->getNAME()));
		umap_Dictionary_RPname_RPid.insert(pair<std::string, std::string>(get_Dictionary_ReceiverPortPrototype_element->getNAME(), get_Dictionary_ReceiverPortPrototype_element->getID()));
		umap_Dictionary_RPid_refSRid.insert(pair<std::string, std::string>(get_Dictionary_ReceiverPortPrototype_element->getID(), get_Dictionary_ReceiverPortPrototype_element->getINTERFACE_REF_ID()));
	}
	//Mappings
	get_Mappings_InportPrototype_List=autosar_map->getCodeMappings().at(0)->getInports()->getInportPrototypes();
//Outports
	//Dictionary
	get_Dictionary_SenderPortPrototype_List = autosar_map->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getSenderPorts()->getSenderPortPrototypes();
	for (auto get_Dictionary_SenderPortPrototype_element : get_Dictionary_SenderPortPrototype_List)
	{
		umap_Dictionary_SPid_SPname.insert(pair<std::string, std::string>(get_Dictionary_SenderPortPrototype_element->getID(), get_Dictionary_SenderPortPrototype_element->getNAME()));
		umap_Dictionary_SPname_SPid.insert(pair<std::string, std::string>(get_Dictionary_SenderPortPrototype_element->getNAME(), get_Dictionary_SenderPortPrototype_element->getID()));
		umap_Dictionary_SPid_refSRid.insert(pair<std::string, std::string>(get_Dictionary_SenderPortPrototype_element->getID(), get_Dictionary_SenderPortPrototype_element->getINTERFACE_REF_ID()));
	}
	//Mappings
	get_Mappings_OutportPrototype_List = autosar_map->getCodeMappings().at(0)->getOutports()->getOutportPrototypes();
//States
	get_Mappings_StatePrototype_List = autosar_map->getCodeMappings().at(0)->getSignalsStates()->getStates()->getStatePrototypes();
//DataTransfers
	//Dictionary
	get_Dictionary_IRV_VariableDataPrototypes_List = autosar_map->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getIRV()->getIRVS()->getVariableDataPrototypes();//IRV
	for (auto get_Dictionary_IRV_VariableDataPrototypes_element : get_Dictionary_IRV_VariableDataPrototypes_List)
	{
		umap_Dictionary_IRVid_IRVname.insert(pair<std::string, std::string>(get_Dictionary_IRV_VariableDataPrototypes_element->getID(), get_Dictionary_IRV_VariableDataPrototypes_element->getNAME()));
		umap_Dictionary_IRVname_IRVid.insert(pair<std::string, std::string>(get_Dictionary_IRV_VariableDataPrototypes_element->getNAME(), get_Dictionary_IRV_VariableDataPrototypes_element->getID()));
	}
	//Mappings
	get_Mappings_DataTransferPrototype_List = autosar_map->getCodeMappings().at(0)->getDataTransfers()->getDataTransferPrototypes();
	SetupUI();
	InitConnections();
}

/**进行槽函数的绑定**/
void MappingsSWComponent::InitConnections()
{
	//接收模型信息
	connect(&MediumSWC::getInstance(), &MediumSWC::medium_send_plugin_lists, this, &MappingsSWComponent::Model_receive_medium_lists);
	//先获取模型信息，在LoadAll填表
	connect(this, &MappingsSWComponent::Model_Receive_medium_lists_Done, this, &MappingsSWComponent::Load_All);
	//按钮操作
	connect(button_refresh, &QPushButton::clicked, this, &MappingsSWComponent::Refresh_Button_Clicked);
	connect(button_configurate, &QPushButton::clicked, this, &MappingsSWComponent::Configurate_Button_Clicked);
	connect(button_apply, &QPushButton::clicked, this, &MappingsSWComponent::Apply_Button_Clicked);
}

//获取到模型的list，并进行裁剪
void MappingsSWComponent::Model_receive_medium_lists()
{
	std::vector<std::string>entityFullName_list = MediumSWC::getInstance().get_entityFullName_list();
	std::vector<std::string>rPORTFullName_list = MediumSWC::getInstance().get_rPORTFullName_list();
	std::vector<std::string>pPORTFullName_list = MediumSWC::getInstance().get_pPORTFullName_list();
	std::vector<std::string>pIDFullName_list = MediumSWC::getInstance().get_pIDFullName_list();
	std::vector<std::string>pIDName_list = MediumSWC::getInstance().get_pIDName_list();
	std::vector<std::string>iRVFullName_list = MediumSWC::getInstance().get_iRVFullName_list();

	brief_entityFullName_list = get_brief_model_entity_list(entityFullName_list);
	brief_rPORTFullName_list = get_brief_model_entity_list(rPORTFullName_list);
	brief_pPORTFullName_list = get_brief_model_entity_list(pPORTFullName_list);
	brief_pIDFullName_list = get_brief_states_entity_list(pIDFullName_list); 
	brief_pIDName_list = get_brief_model_entity_list(pIDName_list);
	brief_iRVFullName_list = get_brief_model_entity_list(iRVFullName_list);

	RunnableEntity_nameConnectComClass_list_list = MediumSWC::getInstance().get_RunnableEntity_nameConnectComClass_list_list();
	RunnableEntity_isInDirection_list_list = MediumSWC::getInstance().get_RunnableEntity_isInDirection_list_list();

	//保证该函数执行后，才进行LoadAll()
	emit Model_Receive_medium_lists_Done();
}

//保留字符串最后一段，即“.”的最后一段
std::vector<std::string> MappingsSWComponent::get_brief_model_entity_list(std::vector<std::string> pre_model_entity_list)
{
	std::vector<std::string> brief_list;
	for (auto pre_model_entity : pre_model_entity_list)
	{
		int tmp_size = pre_model_entity.size();
		int tmp_point = pre_model_entity.find_last_of(".")+1;
		std::string brief_model_entity = pre_model_entity.substr(tmp_point, tmp_size);
		brief_list.push_back(brief_model_entity);
	}
	return brief_list;
}

//保留字符串最后两段，即倒数第二个“.”到最后一段
std::vector<std::string> MappingsSWComponent::get_brief_states_entity_list(std::vector<std::string> pre_model_entity_list)
{
	std::vector<std::string> brief_list;
	for (auto pre_model_entity : pre_model_entity_list)
	{
		int tmp_size = pre_model_entity.size();
		int tmp_point = pre_model_entity.find_last_of(".") + 1;
		std::string brief_model_entity = pre_model_entity.substr(0, tmp_point - 1);
		int tmp_point2= brief_model_entity.find_last_of(".") + 1;
		std::string brief_states_entity = pre_model_entity.substr(tmp_point2, tmp_size);
		brief_list.push_back(brief_states_entity);
	}
	return brief_list;
}

//目录换页索引
void MappingsSWComponent::tabChanged(int index)
{
	page_index = index;
	tabWidget_overall->setCurrentIndex(index);
}

void MappingsSWComponent::Load_All()
{
	load_Functions();
	load_Inports();
	load_Outports();
	load_SignalsStates();
	load_DataTransfers();
}
//加载Functions
void MappingsSWComponent::load_Functions()
{
	//为了reload时，更新umap_MappingsTable
	umap_MappingsTable_Functions_Source_Target.clear();

	//source范围:模型的brief_list(2)
	QComboBox* comboBox_Functions_Source = new QComboBox();
	for (auto brief_entityFullName_element : brief_entityFullName_list)
	{			
		QString Functions_Source = QString::fromStdString(brief_entityFullName_element);
		comboBox_Functions_Source->addItem(Functions_Source);
	}
	//target范围:dic的runnables_name(3)
	QComboBox* comboBox_Functions_Target = new QComboBox();
	for (auto get_Dictionary_RunnableEntity_element : get_Dictionary_RunnableEntity_List)
	{
		QString Functions_Target = QString::fromStdString(get_Dictionary_RunnableEntity_element->getNAME());
		comboBox_Functions_Target->addItem(Functions_Target);
	}

	//获取source_target对应关系:mappings
	for (auto get_Mappings_FunctionPrototype_element : get_Mappings_FunctionPrototype_List)
	{
		std::string mapping_Functions_Source = get_Mappings_FunctionPrototype_element->getSource()->getValue();
		std::string mapping_Functions_Target = umap_Dictionary_REid_REname[get_Mappings_FunctionPrototype_element->getRUNNABLE_ENTITY_REF_ID()];
		umap_MappingsTable_Functions_Source_Target.insert(pair<QString, QString>
			(QString::fromStdString(mapping_Functions_Source), QString::fromStdString(mapping_Functions_Target)));
	}

	//表格的当前显示选项:mapping
	for (int i = 0; i < brief_entityFullName_list.size(); i++)
	{
		//表格行数:model_list的成员数
		if (tableWidget_Functions->rowCount() == i) tableWidget_Functions->insertRow(i);
		//source下拉框的选项数目:brief_model_list_size
		QComboBox* comboBox_Functions_Source_Copy = new QComboBox();
		for (int j = 0; j < brief_entityFullName_list.size(); j++)
		{
			comboBox_Functions_Source_Copy->addItem(comboBox_Functions_Source->itemText(j));
		}
		//target下拉框的选项数:dic_runnables的成员数
		QComboBox* comboBox_Functions_Target_Copy = new QComboBox();
		for (int j = 0; j < get_Dictionary_RunnableEntity_List.size(); j++)
		{
			comboBox_Functions_Target_Copy->addItem(comboBox_Functions_Target->itemText(j));
		}
		//Source当前显示:mapping的成员name
		comboBox_Functions_Source_Copy->setCurrentIndex(i);
		QString mapping_Source_Functions = comboBox_Functions_Source_Copy->itemText(i);
		//Target当前显示:source的对应
		QString mapping_Target_Functions = umap_MappingsTable_Functions_Source_Target[mapping_Source_Functions];
		comboBox_Functions_Target_Copy->setCurrentText(mapping_Target_Functions);
		//填表
		tableWidget_Functions->setCellWidget(i, 0, comboBox_Functions_Source_Copy);
		tableWidget_Functions->setCellWidget(i, 1, comboBox_Functions_Target_Copy);
	}	
}
//加载Inports
void MappingsSWComponent::load_Inports()
{
	//为了reload时，更新umap_MappingsTable
	umap_MappingsTable_Inports_Source_DataAccessMode.clear();

	//source范围:模型的brief_list
	QComboBox* comboBox_Inports_Source = new QComboBox();
	for (auto brief_rPORTFullName_element : brief_rPORTFullName_list)
	{
		QString Inports_Source = QString::fromStdString(brief_rPORTFullName_element);
		comboBox_Inports_Source->addItem(Inports_Source);
	}
	//DataAccessMode范围:1！！！
	QComboBox* comboBox_Inports_DataAccessMode = new QComboBox();;
	QString Inports_DataAccessMode = QString::fromStdString("ImplicitReceive");
	comboBox_Inports_DataAccessMode->addItem(Inports_DataAccessMode);
	//Port范围:dic_的RP
	QComboBox* comboBox_Inports_Port = new QComboBox();
	for (auto get_Dictionary_ReceiverPortPrototype_element : get_Dictionary_ReceiverPortPrototype_List)
	{
		std::string Inports_Port_std = get_Dictionary_ReceiverPortPrototype_element->getNAME();
		QString Inports_Port = QString::fromStdString(Inports_Port_std);
		comboBox_Inports_Port->addItem(Inports_Port);
	}
	//Element范围:dic_SRDE
	QComboBox* comboBox_Inports_Element = new QComboBox();
	for (auto get_Dictionary_ReceiverPortPrototype_element : get_Dictionary_ReceiverPortPrototype_List)
	{
		vector<std::string> tmp_SRDEnames = umap_Dictionary_SRid_SRDEnames[get_Dictionary_ReceiverPortPrototype_element->getINTERFACE_REF_ID()];
		for (int k = 0; k < tmp_SRDEnames.size(); k++)
		{
			std::string Inports_Element_std = tmp_SRDEnames[k];
			QString Inports_Element = QString::fromStdString(Inports_Element_std);
			comboBox_Inports_Element->addItem(Inports_Element);
		}
	}

	//获取Source_DataAccessMode、Source_refRPid的对应关系:mappings
	for (auto get_Mappings_InportPrototype_element : get_Mappings_InportPrototype_List)
	{
		std::string mapping_Inports_Source = get_Mappings_InportPrototype_element->getSource()->getValue();
		std::string mapping_Inports_DataAccessMode = get_Mappings_InportPrototype_element->getDataAccessMode()->getValue();
		std::string Inports_refRPid = get_Mappings_InportPrototype_element->getRECEIVED_PORT_REF_ID();
		//Source_DataAccessMode
		umap_MappingsTable_Inports_Source_DataAccessMode.insert(pair<QString, QString>
			(QString::fromStdString(mapping_Inports_Source), QString::fromStdString(mapping_Inports_DataAccessMode)));
		//Source_refRPid		
		umap_Mappings_Inports_Source_refRPid.insert(pair<std::string, std::string>
			(mapping_Inports_Source, Inports_refRPid));
	}

	//表格的当前显示选项:mapping
	for (int i = 0; i < brief_rPORTFullName_list.size(); i++)
	{
		//表格行数:model_list的成员数
		if (tableWidget_Inports->rowCount() == i) tableWidget_Inports->insertRow(i);
		//source下拉框的选项数目:brief_model_list_size
		QComboBox* comboBox_Inports_Source_Copy = new QComboBox();
		for (int j = 0; j < brief_rPORTFullName_list.size(); j++)
		{
			comboBox_Inports_Source_Copy->addItem(comboBox_Inports_Source->itemText(j));
		}
		//DataAccessMode下拉框的选项数:1！！！
		QComboBox* comboBox_Inports_DataAccessMode_Copy = new QComboBox();
		comboBox_Inports_DataAccessMode_Copy->addItem(comboBox_Inports_DataAccessMode->itemText(0));
		//Port下拉框的选项数目:dic_RP
		QComboBox* comboBox_Inports_Port_Copy = new QComboBox();
		for (int j = 0; j < get_Dictionary_ReceiverPortPrototype_List.size(); j++)
		{
			comboBox_Inports_Port_Copy->addItem(comboBox_Inports_Port->itemText(j));
		}
		//Element下拉框的选项数目:dic_SRDE
		QComboBox* comboBox_Inports_Element_Copy = new QComboBox();
		for (int j = 0; j < comboBox_Inports_Element->count(); j++)
		{
			comboBox_Inports_Element_Copy->addItem(comboBox_Inports_Element->itemText(j));
		}
		//Source当前显示:mapping的成员name
		comboBox_Inports_Source_Copy->setCurrentIndex(i);
		QString mapping_Source_Inports = comboBox_Inports_Source_Copy->itemText(i);
		//DataAccessMode
		QString mapping_DataAccessMode_Inports = umap_MappingsTable_Inports_Source_DataAccessMode[mapping_Source_Inports];
		comboBox_Inports_DataAccessMode_Copy->setCurrentText(mapping_DataAccessMode_Inports);
		//Port:mapping的成员refRPid-RPname
		std::string mapping_refRPid_Inports_std = umap_Mappings_Inports_Source_refRPid[mapping_Source_Inports.toStdString()];
		std::string mapping_Port_Inports_std = umap_Dictionary_RPid_RPname[mapping_refRPid_Inports_std];
		QString mapping_Port_Inports = QString::fromStdString(mapping_Port_Inports_std);
		comboBox_Inports_Port_Copy->setCurrentText(mapping_Port_Inports);
		//Element:mapping的成员refRPid-refSRid-SRDEnames
		std::string mapping_Element_Inports_std = umap_Dictionary_SRid_SRDEnames[umap_Dictionary_RPid_refSRid[mapping_refRPid_Inports_std]][0];
		QString mapping_Element_Inports = QString::fromStdString(mapping_Element_Inports_std);
		comboBox_Inports_Element_Copy->setCurrentText(mapping_Element_Inports);
		//填表
		tableWidget_Inports->setCellWidget(i, 0, comboBox_Inports_Source_Copy);
		tableWidget_Inports->setCellWidget(i, 1, comboBox_Inports_DataAccessMode_Copy);
		tableWidget_Inports->setCellWidget(i, 2, comboBox_Inports_Port_Copy);
		tableWidget_Inports->setCellWidget(i, 3, comboBox_Inports_Element_Copy);
	}
}

void MappingsSWComponent::load_Outports()
{
	//为了reload时，更新umap_MappingsTable
	umap_MappingsTable_Outports_Source_DataAccessMode.clear();
	umap_Mappings_Outports_Source_refSPid.clear();
	//source范围:模型的brief_list
	QComboBox* comboBox_Outports_Source = new QComboBox();
	for (auto brief_pPORTFullName_element : brief_pPORTFullName_list)
	{
		QString Outports_Source = QString::fromStdString(brief_pPORTFullName_element);
		comboBox_Outports_Source->addItem(Outports_Source);
	}
	//DataAccessMode范围:1！！！
	QComboBox* comboBox_Outports_DataAccessMode = new QComboBox();;
	QString Outports_DataAccessMode = QString::fromStdString("ImplicitReceive");
	comboBox_Outports_DataAccessMode->addItem(Outports_DataAccessMode);
	//Port范围:dic_的SP
	QComboBox* comboBox_Outports_Port = new QComboBox();
	for (auto get_Dictionary_SenderPortPrototype_element : get_Dictionary_SenderPortPrototype_List)
	{
		std::string Outports_Port_std = get_Dictionary_SenderPortPrototype_element->getNAME();
		QString Outports_Port = QString::fromStdString(Outports_Port_std);
		comboBox_Outports_Port->addItem(Outports_Port);
	}
	//Element范围:dic_SRDE
	QComboBox* comboBox_Outports_Element = new QComboBox();
	for (auto get_Dictionary_SenderPortPrototype_element : get_Dictionary_SenderPortPrototype_List)
	{
		vector<std::string>tmp_SRDEnames = umap_Dictionary_SRid_SRDEnames[get_Dictionary_SenderPortPrototype_element->getINTERFACE_REF_ID()];
		for (int k = 0; k < tmp_SRDEnames.size(); k++)
		{
			std::string Outports_Element_std = tmp_SRDEnames[k];
			QString Outports_Element = QString::fromStdString(Outports_Element_std);
			comboBox_Outports_Element->addItem(Outports_Element);
		}
	}

	//获取Source_DataAccessMode、Source_refRPid的对应关系:mappings
	for (auto get_Mappings_OutportPrototype_element : get_Mappings_OutportPrototype_List)
	{
		std::string mapping_Outports_Source = get_Mappings_OutportPrototype_element->getSource()->getValue();
		std::string mapping_Outports_DataAccessMode = get_Mappings_OutportPrototype_element->getDataAccessMode()->getValue();
		std::string Outports_refSPid = get_Mappings_OutportPrototype_element->getSENDER_PORT_REF_ID();
		//Source_DataAccessMode
		umap_MappingsTable_Outports_Source_DataAccessMode.insert(pair<QString, QString>
			(QString::fromStdString(mapping_Outports_Source), QString::fromStdString(mapping_Outports_DataAccessMode)));
		//Source_refRPid		
		umap_Mappings_Outports_Source_refSPid.insert(pair<std::string, std::string>
			(mapping_Outports_Source, Outports_refSPid));
	}

	//表格的当前显示选项:mapping
	for (int i = 0; i < brief_pPORTFullName_list.size(); i++)
	{
		//表格行数:model_list的成员数
		if (tableWidget_Outports->rowCount() == i) tableWidget_Outports->insertRow(i);
		//source下拉框的选项数目:brief_model_list_size
		QComboBox* comboBox_Outports_Source_Copy = new QComboBox();
		for (int j = 0; j < brief_pPORTFullName_list.size(); j++)
		{
			comboBox_Outports_Source_Copy->addItem(comboBox_Outports_Source->itemText(j));
		}
		//DataAccessMode下拉框的选项数:1！！！
		QComboBox* comboBox_Outports_DataAccessMode_Copy = new QComboBox();
		comboBox_Outports_DataAccessMode_Copy->addItem(comboBox_Outports_DataAccessMode->itemText(0));
		//Port下拉框的选项数目:dic_RP
		QComboBox* comboBox_Outports_Port_Copy = new QComboBox();
		for (int j = 0; j < get_Dictionary_SenderPortPrototype_List.size(); j++)
		{
			comboBox_Outports_Port_Copy->addItem(comboBox_Outports_Port->itemText(j));
		}
		//Element下拉框的选项数目:dic_SRDE
		QComboBox* comboBox_Outports_Element_Copy = new QComboBox();
		for (int j = 0; j < comboBox_Outports_Element->count(); j++)
		{
			comboBox_Outports_Element_Copy->addItem(comboBox_Outports_Element->itemText(j));
		}
		//Source当前显示:mapping的成员name
		comboBox_Outports_Source_Copy->setCurrentIndex(i);
		QString mapping_Source_Outports = comboBox_Outports_Source_Copy->itemText(i);
		//DataAccessMode
		QString mapping_DataAccessMode_Outports = umap_MappingsTable_Outports_Source_DataAccessMode[mapping_Source_Outports];
		comboBox_Outports_DataAccessMode_Copy->setCurrentText(mapping_DataAccessMode_Outports);
		//Port:mapping的成员refSPid-SPname
		std::string mapping_refSPid_Outports_std = umap_Mappings_Outports_Source_refSPid[mapping_Source_Outports.toStdString()];
		std::string mapping_Port_Outports_std = umap_Dictionary_SPid_SPname[mapping_refSPid_Outports_std];
		QString mapping_Port_Outports = QString::fromStdString(mapping_Port_Outports_std);
		comboBox_Outports_Port_Copy->setCurrentText(mapping_Port_Outports);
		//Element:mapping的成员refSPid-refSRid-SRDEnames
		std::string mapping_Element_Outports_std = umap_Dictionary_SRid_SRDEnames[umap_Dictionary_SPid_refSRid[mapping_refSPid_Outports_std]][0];
		QString mapping_Element_Outports = QString::fromStdString(mapping_Element_Outports_std);
		comboBox_Outports_Element_Copy->setCurrentText(mapping_Element_Outports);
		//填表
		tableWidget_Outports->setCellWidget(i, 0, comboBox_Outports_Source_Copy);
		tableWidget_Outports->setCellWidget(i, 1, comboBox_Outports_DataAccessMode_Copy);
		tableWidget_Outports->setCellWidget(i, 2, comboBox_Outports_Port_Copy);
		tableWidget_Outports->setCellWidget(i, 3, comboBox_Outports_Element_Copy);
	}
}

void MappingsSWComponent::load_SignalsStates()
{
	//为了reload时，更新umap_MappingsTable
	umap_MappingsTable_States_Source_MappedTo.clear();
	umap_MappingsTable_States_Source_Path.clear();
	//source范围:模型的brief_list
	QComboBox* comboBox_States_Source = new QComboBox();
	for (auto brief_pIDFullName_element : brief_pIDFullName_list)
	{
		QString States_Source = QString::fromStdString(brief_pIDFullName_element);
		comboBox_States_Source->addItem(States_Source);
	}
	//MappedTo范围:1！！！
	QComboBox* comboBox_States_MappedTo = new QComboBox();;
	QString States_MappedTo = QString::fromStdString("Auto");
	comboBox_States_MappedTo->addItem(States_MappedTo);
	//Path范围:1！！！
	QComboBox* comboBox_States_Path = new QComboBox();;
	QString States_Path = QString::fromStdString("test");
	comboBox_States_Path->addItem(States_Path);

	//获取Source_MappedTo、Source_Path的对应关系:mappings
	for (auto get_Mappings_StatePrototype_element : get_Mappings_StatePrototype_List)
	{
		std::string mapping_States_Source = get_Mappings_StatePrototype_element->getSource()->getValue();
		std::string mapping_States_MappedTo = get_Mappings_StatePrototype_element->getMappedTo()->getValue();
		std::string mapping_States_Path = get_Mappings_StatePrototype_element->getPath()->getValue();
		//Source_MappedTo
		umap_MappingsTable_States_Source_MappedTo.insert(pair<QString, QString>
			(QString::fromStdString(mapping_States_Source), QString::fromStdString(mapping_States_MappedTo)));
		//Source_Path		
		umap_MappingsTable_States_Source_Path.insert(pair<QString, QString>
			(QString::fromStdString(mapping_States_Source), QString::fromStdString(mapping_States_Path)));
	}

	//表格的当前显示选项:mapping
	for (int i = 0; i < brief_pIDFullName_list.size(); i++)
	{
		//表格行数:model_list的成员数
		if (tableWidget_States->rowCount() == i) tableWidget_States->insertRow(i);
		//source下拉框的选项数目:brief_model_list_size
		QComboBox* comboBox_States_Source_Copy = new QComboBox();
		for (int j = 0; j < brief_iRVFullName_list.size(); j++)
		{
			comboBox_States_Source_Copy->addItem(comboBox_States_Source->itemText(j));
		}
		//MappedTo下拉框的选项数:1！！！
		QComboBox* comboBox_States_MappedTo_Copy = new QComboBox();
		comboBox_States_MappedTo_Copy->addItem(comboBox_States_MappedTo->itemText(0));
		//Path下拉框的选项数目:1！！！
		QComboBox* comboBox_States_Path_Copy = new QComboBox();
		for (int j = 0; j < get_Mappings_StatePrototype_List.size(); j++)
		{
			comboBox_States_Path_Copy->addItem(comboBox_States_Path->itemText(j));
		}

		//Source当前显示:mapping的成员name
		comboBox_States_Source_Copy->setCurrentIndex(i);
		QString mapping_Source_States = comboBox_States_Source_Copy->itemText(i);
		//MappedTo 
		QString mapping_MappedTo_States = umap_MappingsTable_States_Source_MappedTo[mapping_Source_States];
		comboBox_States_MappedTo_Copy->setCurrentText(mapping_MappedTo_States);
		//Path
		QString mapping_Path_States = umap_MappingsTable_States_Source_Path[mapping_Source_States];
		comboBox_States_Path_Copy->setCurrentText(mapping_Path_States);

		//填表
		tableWidget_States->setCellWidget(i, 0, comboBox_States_Source_Copy);
		tableWidget_States->setCellWidget(i, 1, comboBox_States_MappedTo_Copy);
		tableWidget_States->setCellWidget(i, 2, comboBox_States_Path_Copy);
	}
}

void MappingsSWComponent::load_DataTransfers()
{
	//为了reload时，更新umap_MappingsTable
	umap_MappingsTable_DataTransfers_Source_IrvAccessMode.clear();
	umap_Mappings_Source_refIRVid.clear();
	//source范围:模型的brief_list
	QComboBox* comboBox_DataTransfers_Source = new QComboBox();
	for (auto brief_iRVFullName_element : brief_iRVFullName_list)
	{
		QString DataTransfers_Source = QString::fromStdString(brief_iRVFullName_element);
		comboBox_DataTransfers_Source->addItem(DataTransfers_Source);
	}
	//IrvAccessMode范围:1！！！
	QComboBox* comboBox_DataTransfers_IrvAccessMode = new QComboBox();;
	QString DataTransfers_IrvAccessMode = QString::fromStdString("Implicit");
	comboBox_DataTransfers_IrvAccessMode->addItem(DataTransfers_IrvAccessMode);
	//IrvName范围:dic_的IrvName
	QComboBox* comboBox_DataTransfers_IrvName = new QComboBox();
	for (auto get_Dictionary_IRV_VariableDataPrototypes_element : get_Dictionary_IRV_VariableDataPrototypes_List)
	{
		std::string DataTransfers_IrvName_std = get_Dictionary_IRV_VariableDataPrototypes_element->getNAME();
		QString DataTransfers_IrvName = QString::fromStdString(DataTransfers_IrvName_std);
		comboBox_DataTransfers_IrvName->addItem(DataTransfers_IrvName);
	}

	//获取Source_IrvAccessMode、Source_refIRVid的对应关系:mappings
	for (auto get_Mappings_DataTransferPrototype_element : get_Mappings_DataTransferPrototype_List)
	{
		std::string mapping_DataTransfers_Source = get_Mappings_DataTransferPrototype_element->getSource()->getValue();
		std::string mapping_DataTransfers_DataAccessMode = get_Mappings_DataTransferPrototype_element->getIrvAccessMode()->getValue();
		std::string DataTransfers_refSPid = get_Mappings_DataTransferPrototype_element->getIRV_REF_ID();
		//Source_IrvAccessMode
		umap_MappingsTable_DataTransfers_Source_IrvAccessMode.insert(pair<QString, QString>
			(QString::fromStdString(mapping_DataTransfers_Source), QString::fromStdString(mapping_DataTransfers_DataAccessMode)));
		//Source_refIRVid		
		umap_Mappings_Source_refIRVid.insert(pair<std::string, std::string>
			(mapping_DataTransfers_Source, DataTransfers_refSPid));
	}

	//表格的当前显示选项:mapping
	for (int i = 0; i < brief_iRVFullName_list.size(); i++)
	{
		//表格行数:model_list的成员数
		if (tableWidget_DataTransfers->rowCount() == i) tableWidget_DataTransfers->insertRow(i);
		//source下拉框的选项数目:brief_model_list_size
		QComboBox* comboBox_DataTransfers_Source_Copy = new QComboBox();
		for (int j = 0; j < brief_iRVFullName_list.size(); j++)
		{
			comboBox_DataTransfers_Source_Copy->addItem(comboBox_DataTransfers_Source->itemText(j));
		}
		//IrvAccessMode下拉框的选项数:1！！！
		QComboBox* comboBox_DataTransfers_IrvAccessMode_Copy = new QComboBox();
		comboBox_DataTransfers_IrvAccessMode_Copy->addItem(comboBox_DataTransfers_IrvAccessMode->itemText(0));
		//IrvName下拉框的选项数目:dic_IRVname
		QComboBox* comboBox_DataTransfers_IrvName_Copy = new QComboBox();
		for (int j = 0; j < get_Dictionary_IRV_VariableDataPrototypes_List.size(); j++)
		{
			comboBox_DataTransfers_IrvName_Copy->addItem(comboBox_DataTransfers_IrvName->itemText(j));
		}

		//Source当前显示:mapping的成员name
		comboBox_DataTransfers_Source_Copy->setCurrentIndex(i);
		QString mapping_Source_DataTransfers = comboBox_DataTransfers_Source_Copy->itemText(i);
		//IrvAccessMode
		QString mapping_DataAccessMode_DataTransfers = umap_MappingsTable_DataTransfers_Source_IrvAccessMode[mapping_Source_DataTransfers];
		comboBox_DataTransfers_IrvAccessMode_Copy->setCurrentText(mapping_DataAccessMode_DataTransfers);
		//IrvName:mapping的成员refIRVid-IRVname
		std::string mapping_refIRVid_DataTransfers_std = umap_Mappings_Source_refIRVid[mapping_Source_DataTransfers.toStdString()];
		std::string mapping_IrvName_DataTransfers_std = umap_Dictionary_IRVid_IRVname[mapping_refIRVid_DataTransfers_std];
		QString mapping_IrvName_DataTransfers = QString::fromStdString(mapping_IrvName_DataTransfers_std);
		comboBox_DataTransfers_IrvName_Copy->setCurrentText(mapping_IrvName_DataTransfers);

		//填表
		tableWidget_DataTransfers->setCellWidget(i, 0, comboBox_DataTransfers_Source_Copy);
		tableWidget_DataTransfers->setCellWidget(i, 1, comboBox_DataTransfers_IrvAccessMode_Copy);
		tableWidget_DataTransfers->setCellWidget(i, 2, comboBox_DataTransfers_IrvName_Copy);
	}
}

//根据source，显示对应的target
void MappingsSWComponent::Refresh_Button_Clicked()
{
	if (page_index == 0)
	{
		if (button_configurate_flg[page_index]) Reload_Functions();
		Refresh_MappingsTable_Functions();
	}//end Functions
	else if (page_index == 1)
	{
		if (button_configurate_flg[page_index]) Reload_Inports();
		Refresh_MappingsTable_Inports();
	}
	else if (page_index == 2)
	{
		if (button_configurate_flg[page_index]) Reload_Outports();
		Refresh_MappingsTable_Outports();
	}
	else if (page_index == 3)
	{
		if (button_configurate_flg[page_index]) Reload_States();
		Refresh_MappingsTable_States();
	}
	else if (page_index == 4)
	{
		if (button_configurate_flg[page_index]) Reload_DataTransfers();
		Refresh_MappingsTable_DataTransfers();
	}
}

//reload XML
void MappingsSWComponent::Reload_Functions()
{
	autosar_map = new AUTOSAR();
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	string xmlConfigPath = util4ConfigXML->getWorkPath() + "/" + util4ConfigXML->getNameXmlConfiguration();
	autosar_map->loadFile(xmlConfigPath);
	autosar_map->loadFile("autosar_configuration.xml");
	//Dictionary
	umap_Dictionary_REid_REname.clear();
	umap_Dictionary_REname_REid.clear();
	get_Dictionary_RunnableEntity_List = autosar_map->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getRunnables()->getRunnableEntities();
	for (auto get_Dictionary_RunnableEntity_element : get_Dictionary_RunnableEntity_List)
	{
		umap_Dictionary_REid_REname.insert(pair<std::string, std::string>(get_Dictionary_RunnableEntity_element->getID(), get_Dictionary_RunnableEntity_element->getNAME()));
		umap_Dictionary_REname_REid.insert(pair<std::string, std::string>(get_Dictionary_RunnableEntity_element->getNAME(), get_Dictionary_RunnableEntity_element->getID()));
	}
	//Mappings
	get_Mappings_FunctionPrototype_List = autosar_map->getCodeMappings().at(0)->getFunctions()->getFunctionPrototypes();

	load_Functions();
	button_configurate_flg[page_index] = 0;
}

void MappingsSWComponent::Reload_Inports()
{
	autosar_map = new AUTOSAR();
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	string xmlConfigPath = util4ConfigXML->getWorkPath() + "/" + util4ConfigXML->getNameXmlConfiguration();
	autosar_map->loadFile(xmlConfigPath);
	//autosar_map->loadFile("autosar_configuration.xml");
	//SR
	umap_Dictionary_SRid_SRDEnames.clear();
	get_Dictionary_SRInterface_List = autosar_map->getAUTOSARDictionary().at(0)->getInterfaces()->getSRInterfaces()->getSenderReceiverInterfaces();
	for (auto get_Dictionary_SRInterface_element : get_Dictionary_SRInterface_List)
	{
		vector<std::string>get_Dictionary_SRDEnames;
		vector<VariableDataPrototype*>get_Dictionary_VariableDataPrototype_List = get_Dictionary_SRInterface_element->getdataElements()->getVariableDataPrototypes();
		for (auto get_Dictionary_VariableDataPrototype_element : get_Dictionary_VariableDataPrototype_List)
		{
			get_Dictionary_SRDEnames.push_back(get_Dictionary_VariableDataPrototype_element->getNAME());
		}
		umap_Dictionary_SRid_SRDEnames.insert(pair<std::string, vector<std::string>>(get_Dictionary_SRInterface_element->getID(), get_Dictionary_SRDEnames));
	}
//Inports
	//Dictionary
	umap_Dictionary_RPid_RPname.clear();
	umap_Dictionary_RPname_RPid.clear();
	umap_Dictionary_RPid_refSRid.clear();
	get_Dictionary_ReceiverPortPrototype_List = autosar_map->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getReceiverPorts()->getReceiverPortPrototypes();
	for (auto get_Dictionary_ReceiverPortPrototype_element : get_Dictionary_ReceiverPortPrototype_List)
	{
		umap_Dictionary_RPid_RPname.insert(pair<std::string, std::string>(get_Dictionary_ReceiverPortPrototype_element->getID(), get_Dictionary_ReceiverPortPrototype_element->getNAME()));
		umap_Dictionary_RPname_RPid.insert(pair<std::string, std::string>(get_Dictionary_ReceiverPortPrototype_element->getNAME(), get_Dictionary_ReceiverPortPrototype_element->getID()));
		umap_Dictionary_RPid_refSRid.insert(pair<std::string, std::string>(get_Dictionary_ReceiverPortPrototype_element->getID(), get_Dictionary_ReceiverPortPrototype_element->getINTERFACE_REF_ID()));
	}
	//Mappings
	get_Mappings_InportPrototype_List = autosar_map->getCodeMappings().at(0)->getInports()->getInportPrototypes();

	load_Inports();
	button_configurate_flg[page_index] = 0;
}

void MappingsSWComponent::Reload_Outports()
{
	autosar_map = new AUTOSAR();
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	string xmlConfigPath = util4ConfigXML->getWorkPath() + "/" + util4ConfigXML->getNameXmlConfiguration();
	autosar_map->loadFile(xmlConfigPath);
	//autosar_map->loadFile("autosar_configuration.xml");
	//SR
	umap_Dictionary_SRid_SRDEnames.clear();
	get_Dictionary_SRInterface_List = autosar_map->getAUTOSARDictionary().at(0)->getInterfaces()->getSRInterfaces()->getSenderReceiverInterfaces();
	for (auto get_Dictionary_SRInterface_element : get_Dictionary_SRInterface_List)
	{
		vector<std::string>get_Dictionary_SRDEnames;
		vector<VariableDataPrototype*>get_Dictionary_VariableDataPrototype_List = get_Dictionary_SRInterface_element->getdataElements()->getVariableDataPrototypes();
		for (auto get_Dictionary_VariableDataPrototype_element : get_Dictionary_VariableDataPrototype_List)
		{
			get_Dictionary_SRDEnames.push_back(get_Dictionary_VariableDataPrototype_element->getNAME());
		}
		umap_Dictionary_SRid_SRDEnames.insert(pair<std::string, vector<std::string>>(get_Dictionary_SRInterface_element->getID(), get_Dictionary_SRDEnames));
	}
	//Outports
		//Dictionary
	umap_Dictionary_SPid_SPname.clear();
	umap_Dictionary_SPname_SPid.clear();
	umap_Dictionary_SPid_refSRid.clear();
	get_Dictionary_SenderPortPrototype_List = autosar_map->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getPorts()->getSenderPorts()->getSenderPortPrototypes();
	for (auto get_Dictionary_SenderPortPrototype_element : get_Dictionary_SenderPortPrototype_List)
	{
		umap_Dictionary_SPid_SPname.insert(pair<std::string, std::string>(get_Dictionary_SenderPortPrototype_element->getID(), get_Dictionary_SenderPortPrototype_element->getNAME()));
		umap_Dictionary_SPname_SPid.insert(pair<std::string, std::string>(get_Dictionary_SenderPortPrototype_element->getNAME(), get_Dictionary_SenderPortPrototype_element->getID()));
		umap_Dictionary_SPid_refSRid.insert(pair<std::string, std::string>(get_Dictionary_SenderPortPrototype_element->getID(), get_Dictionary_SenderPortPrototype_element->getINTERFACE_REF_ID()));
	}
	//Mappings
	get_Mappings_OutportPrototype_List = autosar_map->getCodeMappings().at(0)->getOutports()->getOutportPrototypes();

	load_Outports();
	button_configurate_flg[page_index] = 0;
}

void MappingsSWComponent::Reload_States()
{
	//States
	get_Mappings_StatePrototype_List = autosar_map->getCodeMappings().at(0)->getSignalsStates()->getStates()->getStatePrototypes();

	load_SignalsStates();
	button_configurate_flg[page_index] = 0;
}

void MappingsSWComponent::Reload_DataTransfers()
{
	autosar_map = new AUTOSAR();
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	string xmlConfigPath = util4ConfigXML->getWorkPath() + "/" + util4ConfigXML->getNameXmlConfiguration();
	autosar_map->loadFile(xmlConfigPath);
	//autosar_map->loadFile("autosar_configuration.xml");
	//DataTransfers
	//Dictionary
	umap_Dictionary_IRVid_IRVname.clear();
	umap_Dictionary_IRVname_IRVid.clear();
	get_Dictionary_IRV_VariableDataPrototypes_List = autosar_map->getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getIRV()->getIRVS()->getVariableDataPrototypes();//IRV
	for (auto get_Dictionary_IRV_VariableDataPrototypes_element : get_Dictionary_IRV_VariableDataPrototypes_List)
	{
		umap_Dictionary_IRVid_IRVname.insert(pair<std::string, std::string>(get_Dictionary_IRV_VariableDataPrototypes_element->getID(), get_Dictionary_IRV_VariableDataPrototypes_element->getNAME()));
		umap_Dictionary_IRVname_IRVid.insert(pair<std::string, std::string>(get_Dictionary_IRV_VariableDataPrototypes_element->getNAME(), get_Dictionary_IRV_VariableDataPrototypes_element->getID()));
	}
	//Mappings
	get_Mappings_DataTransferPrototype_List = autosar_map->getCodeMappings().at(0)->getDataTransfers()->getDataTransferPrototypes();

	load_DataTransfers();
	button_configurate_flg[page_index] = 0;
}

//根据source，对应targetStates
void MappingsSWComponent::Refresh_MappingsTable_Functions()
{
	int row_table_Functions = tableWidget_Functions->rowCount();
	for (int i = 0; i < row_table_Functions; i++)
	{
		//Source
		QComboBox* comboBox_refreshing_source = qobject_cast<QComboBox*>(tableWidget_Functions->cellWidget(i, 0));
		QString refreshing_source = comboBox_refreshing_source->currentText();
		//Target
		QString refreshed_Target_Functions = umap_MappingsTable_Functions_Source_Target[refreshing_source];
		QComboBox* comboBox_refreshing_target = qobject_cast<QComboBox*>(tableWidget_Functions->cellWidget(i, 1));
		comboBox_refreshing_target->setCurrentText(refreshed_Target_Functions);
	}
}

void MappingsSWComponent::Refresh_MappingsTable_Inports()
{
	int row_table_Inports = tableWidget_Inports->rowCount();
	for (int i = 0; i < row_table_Inports; i++)
	{
		//Source
		QComboBox* comboBox_refreshing_source = qobject_cast<QComboBox*>(tableWidget_Inports->cellWidget(i, 0));
		QString refreshing_source = comboBox_refreshing_source->currentText();
		//DataAccessMode
		QString refreshed_DataAccessMode_Inports = umap_MappingsTable_Inports_Source_DataAccessMode[refreshing_source];
		QComboBox* comboBox_refreshing_DataAccessMode = qobject_cast<QComboBox*>(tableWidget_Inports->cellWidget(i, 1));
		comboBox_refreshing_DataAccessMode->setCurrentText(refreshed_DataAccessMode_Inports);
		//Port
		std::string refreshed_refPRid_Inports = umap_Mappings_Inports_Source_refRPid[refreshing_source.toStdString()];
		std::string refreshed_Port_Inports_std = umap_Dictionary_RPid_RPname[refreshed_refPRid_Inports];
		QString refreshed_Port_Inports = QString::fromStdString(refreshed_Port_Inports_std);
		QComboBox* comboBox_refreshing_Port = qobject_cast<QComboBox*>(tableWidget_Inports->cellWidget(i, 2));
		comboBox_refreshing_Port->setCurrentText(refreshed_Port_Inports);
		//Element
		std::string refreshed_SRid_Inports_std = umap_Dictionary_RPid_refSRid[refreshed_refPRid_Inports];
		std::string refreshed_Element_Inports_std = umap_Dictionary_SRid_SRDEnames[refreshed_SRid_Inports_std][0];
		QString refreshed_Element_Inports = QString::fromStdString(refreshed_Element_Inports_std);
		QComboBox* comboBox_refreshing_Element = qobject_cast<QComboBox*>(tableWidget_Inports->cellWidget(i, 3));
		comboBox_refreshing_Element->setCurrentText(refreshed_Element_Inports);
	}
}

void MappingsSWComponent::Refresh_MappingsTable_Outports()
{
	int row_table_Outports = tableWidget_Outports->rowCount();
	for (int i = 0; i < row_table_Outports; i++)
	{
		//Source
		QComboBox* comboBox_refreshing_source = qobject_cast<QComboBox*>(tableWidget_Outports->cellWidget(i, 0));
		QString refreshing_source = comboBox_refreshing_source->currentText();
		//DataAccessMode
		QString refreshed_DataAccessMode_Outports = umap_MappingsTable_Outports_Source_DataAccessMode[refreshing_source];
		QComboBox* comboBox_refreshing_DataAccessMode = qobject_cast<QComboBox*>(tableWidget_Outports->cellWidget(i, 1));
		comboBox_refreshing_DataAccessMode->setCurrentText(refreshed_DataAccessMode_Outports);
		//Port
		std::string refreshed_refPRid_Outports = umap_Mappings_Outports_Source_refSPid[refreshing_source.toStdString()];
		std::string refreshed_Port_Outports_std = umap_Dictionary_SPid_SPname[refreshed_refPRid_Outports];
		QString refreshed_Port_Outports = QString::fromStdString(refreshed_Port_Outports_std);
		QComboBox* comboBox_refreshing_Port = qobject_cast<QComboBox*>(tableWidget_Outports->cellWidget(i, 2));
		comboBox_refreshing_Port->setCurrentText(refreshed_Port_Outports);
		//Element
		std::string refreshed_SRid_Outports_std = umap_Dictionary_SPid_refSRid[refreshed_refPRid_Outports];
		std::string refreshed_Element_Outports_std = umap_Dictionary_SRid_SRDEnames[refreshed_SRid_Outports_std][0];
		QString refreshed_Element_Outports = QString::fromStdString(refreshed_Element_Outports_std);
		QComboBox* comboBox_refreshing_Element = qobject_cast<QComboBox*>(tableWidget_Outports->cellWidget(i, 3));
		comboBox_refreshing_Element->setCurrentText(refreshed_Element_Outports);
	}
}

void MappingsSWComponent::Refresh_MappingsTable_States()
{
	int row_table_States = tableWidget_States->rowCount();
	for (int i = 0; i < row_table_States; i++)
	{
		//Source
		QComboBox* comboBox_refreshing_source = qobject_cast<QComboBox*>(tableWidget_States->cellWidget(i, 0));
		QString refreshing_source = comboBox_refreshing_source->currentText();
		//MappedTo范围:1！！！
		QString refreshed_MappedTo_States = umap_MappingsTable_States_Source_MappedTo[refreshing_source];
		QComboBox* comboBox_refreshing_MappedTo = qobject_cast<QComboBox*>(tableWidget_States->cellWidget(i, 1));
		comboBox_refreshing_MappedTo->setCurrentText(refreshed_MappedTo_States);
		//Path下拉框的选项数目:1！！！
		QString refreshed_Path_States = umap_MappingsTable_States_Source_Path[refreshing_source];
		QComboBox* comboBox_refreshing_Path = qobject_cast<QComboBox*>(tableWidget_States->cellWidget(i, 2));
		comboBox_refreshing_Path->setCurrentText(refreshed_Path_States);
	}
}

void MappingsSWComponent::Refresh_MappingsTable_DataTransfers()
{
	int row_table_DataTransfers = tableWidget_DataTransfers->rowCount();
	for (int i = 0; i < row_table_DataTransfers; i++)
	{
		//Source
		QComboBox* comboBox_refreshing_source = qobject_cast<QComboBox*>(tableWidget_DataTransfers->cellWidget(i, 0));
		QString refreshing_source = comboBox_refreshing_source->currentText();
		//IrvAccessMode
		QString refreshedIrvAccessMode_DataTransfers = umap_MappingsTable_DataTransfers_Source_IrvAccessMode[refreshing_source];
		QComboBox* comboBox_refreshing_IrvAccessMode = qobject_cast<QComboBox*>(tableWidget_DataTransfers->cellWidget(i, 1));
		comboBox_refreshing_IrvAccessMode->setCurrentText(refreshedIrvAccessMode_DataTransfers);
		//IrvName
		std::string refreshed_IRVid_DataTransfers_std = umap_Mappings_Source_refIRVid[refreshing_source.toStdString()];
		QString refreshed_IRVname_DataTransfers_std = QString::fromStdString(umap_Dictionary_IRVid_IRVname[refreshed_IRVid_DataTransfers_std]);
		QComboBox* comboBox_refreshing_IrvName = qobject_cast<QComboBox*>(tableWidget_DataTransfers->cellWidget(i, 2));
		comboBox_refreshing_IrvName->setCurrentText(refreshed_IRVname_DataTransfers_std);
	}
}

//写入到XML
void MappingsSWComponent::Apply_Button_Clicked()
{
	Write_All();
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	string xmlConfigPath = util4ConfigXML->getWorkPath() + "/" + util4ConfigXML->getNameXmlConfiguration();
	autosar_map->writeFile(xmlConfigPath);
	//autosar_map->writeFile("autosar_configuration.xml");
}

void MappingsSWComponent::Write_All()
{
	if (page_index == 0) Write_Functions();
	else if (page_index == 1) Write_Inports();
	else if (page_index == 2) Write_Outports();
	else if (page_index == 3) Write_States();
	else if (page_index == 4) Write_DataTransfers();
}

void MappingsSWComponent::Write_Functions()
{
	int row_table_Functions = tableWidget_Functions->rowCount();
	vector<FunctionPrototype*>set_Mappings_FunctionPrototype_List;
	for (int i = 0; i < row_table_Functions; i++)
	{
		FunctionPrototype* set_FunctionPrototype_element = new FunctionPrototype();
		//ID
		std::string set_ID = "id_function_" + std::to_string(i + 1); 
		set_FunctionPrototype_element->setID(set_ID);
		//Source
		QComboBox* comboBox_set_source = qobject_cast<QComboBox*>(tableWidget_Functions->cellWidget(i, 0));
		std::string set_source_std = comboBox_set_source->currentText().toStdString();
		Source* set_Source = new Source();set_Source->setValue(set_source_std);
		set_FunctionPrototype_element->setSource(set_Source);
		//ref_ID，如果不refresh就apply，需要提醒
		QComboBox* comboBox_set_target = qobject_cast<QComboBox*>(tableWidget_Functions->cellWidget(i, 1));
		std::string set_target = comboBox_set_target->currentText().toStdString();
		std::string set_ref_ID = umap_Dictionary_REname_REid[set_target];
		set_FunctionPrototype_element->setRUNNABLE_ENTITY_REF_ID(set_ref_ID);
		//FunctionSwAddrMethod
		std::string set_SwAM = "None";
		FunctionSwAddrMethod* set_FunctionSwAddrMethod = new FunctionSwAddrMethod();
		set_FunctionSwAddrMethod->setValue(set_SwAM);
		set_FunctionPrototype_element->setFunctionSwAddrMethod(set_FunctionSwAddrMethod);
		//FunctionInternalDataSwAddrMethod
		std::string set_dataSwAM = "None";
		FunctionInternalDataSwAddrMethod* set_FunctionInternalDataSwAddrMethod = new FunctionInternalDataSwAddrMethod();
		set_FunctionInternalDataSwAddrMethod->setValue(set_dataSwAM);
		set_FunctionPrototype_element->setFunctionInternalDataSwAddrMethod(set_FunctionInternalDataSwAddrMethod);

		set_Mappings_FunctionPrototype_List.push_back(set_FunctionPrototype_element);
	}
	autosar_map->getCodeMappings().at(0)->getFunctions()->setFunctionProtoftypes(set_Mappings_FunctionPrototype_List);
}

void MappingsSWComponent::Write_Inports()
{
	int row_table_Inports = tableWidget_Inports->rowCount();
	vector<InportPrototype*>set_Mappings_InportPrototype_List;
	for (int i = 0; i < row_table_Inports; i++)
	{
		InportPrototype* set_InportPrototype_element = new InportPrototype();
		//ID
		std::string set_ID = "id_inport_" + std::to_string(i + 1);
		set_InportPrototype_element->setID(set_ID);
		//Source
		QComboBox* comboBox_set_source = qobject_cast<QComboBox*>(tableWidget_Inports->cellWidget(i, 0));
		std::string set_source_std = comboBox_set_source->currentText().toStdString();
		Source* set_Source = new Source(); set_Source->setValue(set_source_std);
		set_InportPrototype_element->setSource(set_Source);
		//DataAccessMode
		QComboBox* comboBox_set_DataAccessMode = qobject_cast<QComboBox*>(tableWidget_Inports->cellWidget(i, 1));
		std::string set_DataAccessMode_std = comboBox_set_DataAccessMode->currentText().toStdString();
		DataAccessMode* set_DataAccessMode = new DataAccessMode(); set_DataAccessMode->setValue(set_DataAccessMode_std);
		set_InportPrototype_element->setDataAccessMode(set_DataAccessMode);
		//refRPid
		QComboBox* comboBox_set_RPname = qobject_cast<QComboBox*>(tableWidget_Inports->cellWidget(i, 2));
		std::string set_RPname_std = comboBox_set_RPname->currentText().toStdString();
		std::string set_RPid_std = umap_Dictionary_RPname_RPid[set_RPname_std];
		set_InportPrototype_element->setRECEIVED_PORT_REF_ID(set_RPid_std);

		set_Mappings_InportPrototype_List.push_back(set_InportPrototype_element);
	}
	autosar_map->getCodeMappings().at(0)->getInports()->setInportPrototypes(set_Mappings_InportPrototype_List);
}

void MappingsSWComponent::Write_Outports()
{
	int row_table_Outports = tableWidget_Outports->rowCount();
	vector<OutportPrototype*>set_Mappings_OutportPrototype_List;
	for (int i = 0; i < row_table_Outports; i++)
	{
		OutportPrototype* set_OutportPrototype_element = new OutportPrototype();
		//ID
		std::string set_ID = "id_Outport_" + std::to_string(i + 1);
		set_OutportPrototype_element->setID(set_ID);
		//Source
		QComboBox* comboBox_set_source = qobject_cast<QComboBox*>(tableWidget_Outports->cellWidget(i, 0));
		std::string set_source_std = comboBox_set_source->currentText().toStdString();
		Source* set_Source = new Source(); set_Source->setValue(set_source_std);
		set_OutportPrototype_element->setSource(set_Source);
		//DataAccessMode
		QComboBox* comboBox_set_DataAccessMode = qobject_cast<QComboBox*>(tableWidget_Outports->cellWidget(i, 1));
		std::string set_DataAccessMode_std = comboBox_set_DataAccessMode->currentText().toStdString();
		DataAccessMode* set_DataAccessMode = new DataAccessMode(); set_DataAccessMode->setValue(set_DataAccessMode_std);
		set_OutportPrototype_element->setDataAccessMode(set_DataAccessMode);
		//refSPid
		QComboBox* comboBox_set_SPname = qobject_cast<QComboBox*>(tableWidget_Outports->cellWidget(i, 2));
		std::string set_SPname_std = comboBox_set_SPname->currentText().toStdString();
		std::string set_SPid_std = umap_Dictionary_SPname_SPid[set_SPname_std];
		set_OutportPrototype_element->setSENDER_PORT_REF_ID(set_SPid_std);

		set_Mappings_OutportPrototype_List.push_back(set_OutportPrototype_element);
	}
	autosar_map->getCodeMappings().at(0)->getOutports()->setOutportPrototypes(set_Mappings_OutportPrototype_List);
}

void MappingsSWComponent::Write_States()
{
	int row_table_States = tableWidget_States->rowCount();
	vector<StatePrototype*>set_Mappings_StatePrototype_List;
	for (int i = 0; i < row_table_States; i++)
	{
		StatePrototype* set_StatePrototype_element = new StatePrototype();
		//ID
		std::string set_ID = "id_State_" + std::to_string(i + 1);
		set_StatePrototype_element->setID(set_ID);
		//Source
		QComboBox* comboBox_set_source = qobject_cast<QComboBox*>(tableWidget_States->cellWidget(i, 0));
		std::string set_source_std = comboBox_set_source->currentText().toStdString();
		Source* set_Source = new Source(); set_Source->setValue(set_source_std);
		set_StatePrototype_element->setSource(set_Source);
		//MappedTo
		QComboBox* comboBox_set_MappedTo = qobject_cast<QComboBox*>(tableWidget_States->cellWidget(i, 1));
		std::string set_MappedTo_std = comboBox_set_MappedTo->currentText().toStdString();
		MappedTo* set_MappedTo = new MappedTo(); set_MappedTo->setValue(set_MappedTo_std);
		set_StatePrototype_element->setMappedTo(set_MappedTo);
		//Path
		QComboBox* comboBox_set_Path = qobject_cast<QComboBox*>(tableWidget_States->cellWidget(i, 2));
		std::string set_Path_std = comboBox_set_Path->currentText().toStdString();
		Path* set_Path = new Path(); set_Path->setValue(set_Path_std);
		set_StatePrototype_element->setPath(set_Path);

		set_Mappings_StatePrototype_List.push_back(set_StatePrototype_element);
	}
	autosar_map->getCodeMappings().at(0)->getSignalsStates()->getStates()->setStatePrototypes(set_Mappings_StatePrototype_List);
}

void MappingsSWComponent::Write_DataTransfers()
{
	int row_table_DataTransfers = tableWidget_DataTransfers->rowCount();
	vector<DataTransferPrototype*>set_Mappings_DataTransferPrototype_List;
	for (int i = 0; i < row_table_DataTransfers; i++)
	{
		DataTransferPrototype* set_DataTransferPrototype_element = new DataTransferPrototype();
		//ID
		std::string set_ID = "id_Data-Transfer-Prototype_" + std::to_string(i + 1);
		set_DataTransferPrototype_element->setID(set_ID);
		//Source
		QComboBox* comboBox_set_source = qobject_cast<QComboBox*>(tableWidget_DataTransfers->cellWidget(i, 0));
		std::string set_source_std = comboBox_set_source->currentText().toStdString();
		Source* set_Source = new Source(); set_Source->setValue(set_source_std);
		set_DataTransferPrototype_element->setSource(set_Source);
		//IrvAccessMode
		QComboBox* comboBox_set_IrvAccessMode = qobject_cast<QComboBox*>(tableWidget_DataTransfers->cellWidget(i, 1));
		std::string set_IrvAccessMode_std = comboBox_set_IrvAccessMode->currentText().toStdString();
		IrvAccessMode* set_IrvAccessMode = new IrvAccessMode(); set_IrvAccessMode->setValue(set_IrvAccessMode_std);
		set_DataTransferPrototype_element->setIrvAccessMode(set_IrvAccessMode);
		//refIRVid
		QComboBox* comboBox_set_IRVname = qobject_cast<QComboBox*>(tableWidget_DataTransfers->cellWidget(i, 2));
		std::string set_IRVname_std = comboBox_set_IRVname->currentText().toStdString();
		std::string set_IRVid_std = umap_Dictionary_IRVname_IRVid[set_IRVname_std];
		set_DataTransferPrototype_element->setIRV_REF_ID(set_IRVid_std);

		set_Mappings_DataTransferPrototype_List.push_back(set_DataTransferPrototype_element);
	}
	autosar_map->getCodeMappings().at(0)->getDataTransfers()->setDataTransferPrototypes(set_Mappings_DataTransferPrototype_List);
}

//发出信号给mymainwindow，触发dictionary->show()，保证同一个dictionary被显示
void MappingsSWComponent::Configurate_Button_Clicked()
{
	button_configurate_flg[page_index] = 1;//标志位，判断refresh时，是否需要reload XML
	emit Configurate_Clicked_Done();
}

