#pragma once
#include "ui_MappingsSWComponent.h"

#include <QDialog>
#include<QWidget>
#include<QTabWidget>
#include<QTableWidget>

#include<unordered_map>

#include <mw_sdk.h>

#include "utils.h"
#include "tinyxml2.h"
#include "autosar_configuration_class.h"
#include "AUTOSARDictionaryDlg.h"

class MappingsSWComponent : public QDialog
{
	Q_OBJECT

public:
	MappingsSWComponent(QWidget *parent = nullptr);
	~MappingsSWComponent();

private:
	Ui::MappingsSWComponentClass ui;
	AUTOSAR *autosar_map;//用于xml操作
	
	int page_index;//记录当前被点击的页数
	vector<int>button_configurate_flg;//记录改页是否configurate，判断refresh时是否需要load XML

	QTabWidget* tabWidget_overall;  //mappings界面的整体组件
	QTableWidget* tableWidget_Functions;	//Functions界面下的组件
	QTableWidget* tableWidget_Inports;
	QTableWidget* tableWidget_Outports;
	QTableWidget* tableWidget_States;
	QTableWidget* tableWidget_DataTransfers;

	//字符串截取后的模型信息，来自plugin.cpp，表示的是Modelica模型的一些信息
	std::vector<std::string>brief_entityFullName_list;
	std::vector<std::string>brief_rPORTFullName_list;
	std::vector<std::string>brief_pPORTFullName_list;
	std::vector<std::string>brief_pIDFullName_list;
	std::vector<std::string>brief_pIDName_list;
	std::vector<std::string>brief_iRVFullName_list;

	std::vector<std::vector<std::string>>RunnableEntity_nameConnectComClass_list_list;
	std::vector<std::vector<bool>>RunnableEntity_isInDirection_list_list;

	QPushButton *button_configurate;
	QPushButton *button_refresh;
	QPushButton *button_apply;

//XML
	//Function，表示的是配置文件中定义的AUTOSAR元素的信息
	vector<RunnableEntity*>get_Dictionary_RunnableEntity_List;
	vector<FunctionPrototype*>get_Mappings_FunctionPrototype_List;
	unordered_map<QString, QString>umap_MappingsTable_Functions_Source_Target; //表示sourceName和targetName之间的映射关系map
	unordered_map<std::string, std::string>umap_Dictionary_REid_REname;//表示配置文件中Runnable Entity的ID和NAME之间的映射关系
	unordered_map<std::string, std::string>umap_Dictionary_REname_REid;
	//SR
	vector<SenderReceiverInterface*>get_Dictionary_SRInterface_List;
	unordered_map<std::string, vector<std::string>>umap_Dictionary_SRid_SRDEnames; //表示配置文件中Dictionary下的SR接口id，以及其中包含的DEnames
	//Inports
	vector<ReceiverPortPrototype*>get_Dictionary_ReceiverPortPrototype_List;
	vector<InportPrototype*>get_Mappings_InportPrototype_List;
	unordered_map<QString, QString>umap_MappingsTable_Inports_Source_DataAccessMode;
	unordered_map<std::string, std::string>umap_Mappings_Inports_Source_refRPid;
	unordered_map<std::string, std::string>umap_Dictionary_RPid_RPname; //配置文件中RPid和RPname之间的映射关系
	unordered_map<std::string, std::string>umap_Dictionary_RPname_RPid;	//配置文件中RPname和RPid之间的映射关系
	unordered_map<std::string, std::string>umap_Dictionary_RPid_refSRid;  //配置文件中RPid和其对应的SRid之间的映射关系
	//Outports
	vector<SenderPortPrototype*>get_Dictionary_SenderPortPrototype_List;
	vector<OutportPrototype*>get_Mappings_OutportPrototype_List;
	unordered_map<QString, QString>umap_MappingsTable_Outports_Source_DataAccessMode;
	unordered_map<std::string, std::string>umap_Mappings_Outports_Source_refSPid;
	unordered_map<std::string, std::string>umap_Dictionary_SPid_SPname;
	unordered_map<std::string, std::string>umap_Dictionary_SPname_SPid;
	unordered_map<std::string, std::string>umap_Dictionary_SPid_refSRid;
	//States
	vector<StatePrototype*>get_Mappings_StatePrototype_List;
	unordered_map<QString, QString>umap_MappingsTable_States_Source_MappedTo;
	unordered_map<QString, QString>umap_MappingsTable_States_Source_Path;
	//DataTransfers
	vector<VariableDataPrototype*>get_Dictionary_IRV_VariableDataPrototypes_List;
	vector<DataTransferPrototype*>get_Mappings_DataTransferPrototype_List;
	unordered_map<QString, QString>umap_MappingsTable_DataTransfers_Source_IrvAccessMode;
	unordered_map<std::string, std::string>umap_Mappings_Source_refIRVid;
	unordered_map<std::string, std::string>umap_Dictionary_IRVid_IRVname;
	unordered_map<std::string, std::string>umap_Dictionary_IRVname_IRVid;

private slots:
	void SetupUI();
	
	void InitConnections();
	void tabChanged(int index);
	void Model_receive_medium_lists();//获取到模型的list

	//字符串截取
	std::vector<std::string> get_brief_model_entity_list(std::vector<std::string>pre_model_entity_list);
	std::vector<std::string> get_brief_states_entity_list(std::vector<std::string>pre_model_entity_list);

	void Load_All();
	void load_Functions();
	void load_Inports();
	void load_Outports();
	void load_SignalsStates();
	void load_DataTransfers();

	void Refresh_Button_Clicked();
	void Reload_Functions();
	void Refresh_MappingsTable_Functions();
	void Reload_Inports();
	void Refresh_MappingsTable_Inports();
	void Reload_Outports();
	void Refresh_MappingsTable_Outports();
	void Reload_States();
	void Refresh_MappingsTable_States();
	void Reload_DataTransfers();
	void Refresh_MappingsTable_DataTransfers();

	void Apply_Button_Clicked();
	void Write_All();
	void Write_Functions();
	void Write_Inports();
	void Write_Outports();
	void Write_States();
	void Write_DataTransfers();

	void Configurate_Button_Clicked();
public slots:
	void XML_Preload();

signals:
	//发出信号给自己，获取模型信息后，才LoadAll
	void Model_Receive_medium_lists_Done();
	//发出信号给mymainwindow，触发dictionary->show()，保证同一个dictionary被显示
	void Configurate_Clicked_Done();
};
