#pragma once
#include "ui_AUTOSARDictionaryDlg.h"

#include <QDialog>
#include<QTreeWidget>

#include <unordered_map>

#include "utils.h"
#include "tinyxml2.h"
#include "autosar_configuration_class.h"
#include "DictionaryMediator.h"
#include "DictionaryAddPorts.h"

class AUTOSARDictionaryDlg : public QDialog
{
	Q_OBJECT

public:
	AUTOSARDictionaryDlg(QWidget *parent = nullptr);
	~AUTOSARDictionaryDlg();

private:
	//UI
	Ui::UI4AUTOSARDictionary *ui;
	AUTOSARDictionaryDlg* AUTOSARDictionaryDialog;
	DictionaryAddPorts* DictionaryAddPortsDialog;//点击add后的页面

	QString model_name;//模型名称
	QTreeWidget *menuTreeWidget_Dictionary;//整体目录
	QTreeWidgetItem *item1_SRInterfaces;//方便新建子目录

	//原始表格
	QTableWidget* tableWidget_here;//全局原始表格,目前控制的表格
	QTableWidget* below_table_chosen;
	QVector<QString>myReceivedAddData;//全局tableData，从AddPorts添加的数据
	QString clickedText;//被点击目录的内容
	int selectedIndex;//点击目录获取对应index

	//按钮操作
	int button_flg;//避免直接点击按钮，为1的话，表示用户点击了左侧的树状目录
	int button_flg_Runnables;//避免直接点击按钮
	int clicked_tableRow;//用于deleteButton，表示用户点击的item在wedget中的第几个
	int chosen_row;//用于显示对应页数的下方表格
	int chosen_row_Runnables_below;//用于Runnables的deleteButton

	//脏标
	int SR_write_flg; 
	int RP_write_flg;
	int SP_write_flg;
	int Runnables_write_flg;
	int IRV_write_flg;
	int SwAM_write_flg;

	//Access
	std::vector<std::vector<std::string>>RunnableEntity_nameConnectComClass_list_list;
	std::vector<std::vector<bool>>RunnableEntity_isInDirection_list_list;

	//LoadPrepare获取到的全局变量
	AUTOSAR *autosar;
	vector<SenderReceiverInterface*>SRInterfaces_list;
	vector<ReceiverPortPrototype*>ReceiverPortPrototypes_List;
	vector<NonqueuedReceiverComSpec*>NonqueuedReceiverComSpecs_list;
	vector<SenderPortPrototype*>SenderPortPrototypes_List;
	vector<NonqueuedSenderComSpec*>NonqueuedSenderComSpecs_list;
	vector<RunnableEntity*>RunnableEntity_List;
	vector<VariableDataPrototype*>VariableDataPrototypes_List;//IRV
	vector<SwAddrMethodPrototype*>SwAddrMethods_List;
	XMLOptions* get_XMLOptions;

	//记录索引
	QVector<QString> SR_names;  //SRInterface的名字的列表，冗余

	unordered_map<QString, int>umap_table_stackID;//(clickedText,Index)
	unordered_map<int, QString>umap_stackID_text;//(Index,clickedText)
	unordered_map<int, QTableWidget*>umap_stackID_table;//(Index,tableWidget)
	unordered_map<int, QLineEdit*>umap_stackID_lineEdit;//(stackedWidget,lineEdit)

	//下面的是记录mappings部分的内容
	vector<InportPrototype*>get_Mappings_InportPrototype_List;
	unordered_map<std::string, std::string>umap_mappings_Inports_Source_RPrefID;
	vector<OutportPrototype*>get_Mappings_OutportPrototype_List;
	unordered_map<std::string, std::string>umap_mappings_Outports_Source_SPrefID;
	vector<DataTransferPrototype*>get_Mappings_DataTransferPrototype_List;
	unordered_map<std::string, std::string>umap_mappings_DataTransfers_Source_IRVrefID;

	unordered_map<std::string, std::string>umap_SRid_SRname; //map SRInterface的id和name
	unordered_map<std::string, std::string>umap_SRname_SRid; //map SRInterface的name和id
	unordered_map<std::string, std::string>umap_SRDEid_SRDEname; //map SRInterface中dataElement的id和name
	unordered_map<std::string, std::string>umap_SRDEname_SRDEid;  //map SRInterface中dataElement的name和id
	unordered_map<std::string, vector<string>>umap_SRid_SRDEids;  //map SRInterface中的id和其包含的dataElements集合的id列表
	unordered_map<std::string, vector<string>>umap_SRname_SRDEnames; //map SRInterface中的name和其包含的dataElements集合的name列表
	//可能需要对 In1_Port_1s 裁剪为 In1_1s
	//unordered_map<std::string, std::string>umap_SRname_SRshortname;
	//unordered_map<std::string, std::string>umap_SRshortname_SRname;

	unordered_map<int, QTableWidget*>umap_stackbelowID_table_RP;// map stack下的页面index和该页面下的内容子组件
	unordered_map<int, QTableWidget*>umap_stackbelowID_table_SP;// map stack下的页面index和该页面下的内容子组件
	unordered_map<int, QTableWidget*>umap_stackbelowID_table_Runnables; //map stack下的页面index 和该页面下的内容子组件

private slots:


	void SetUpUI();
	void InitConnections();

	//将新增行添加到表格
	void ReceiveAddTableData(QVector<QString>& ReceivedAddData);

	//新增子目录和表格
	void AddDirectoryTable_SRInterfaces();

	//按钮操作
	void on_AddButton_t1_clicked();
	void on_tableWidget_itemClicked(QTableWidgetItem *item);
	void on_DeleteButton_t1_clicked();
	void on_ApplyButton_t1_clicked();
	void Empty_Button_Warning();
	//Runnables的按钮操作
	void on_AddButton_Runnables_clicked();
	void on_DeleteButton_Runnables_clicked();

	//xml的读操作
	void XML_LoadAll();
	void XML_LoadinTables_ReceiverPorts();
	void AddTable_RP_below();
	void XML_LoadinTables_SenderPorts();
	void AddTable_SP_below();
	void XML_LoadinTables_Runnables();
	void AddTable_Runnables_below();
	void XML_LoadinTables_IRV();
	void XML_LoadinTables_SRInterfaces();
	void XML_LoadinTables_SRInterface_element(vector<VariableDataPrototype*> get_variableDataPrototypeList, QTableWidget* tableWidget_SRInterface_element);
	void XML_LoadinTables_SwAddrMethods();
	void XML_LoadinTables_XMLOptions();

	void receive_Access_Entities();

	//对于下部表格的获取被点击行数
	void choose_below_table_RP(QTableWidgetItem * item);
	void choose_below_table_SP(QTableWidgetItem * item);
	void choose_below_table_Runnables(QTableWidgetItem * item);
	void click_below_table_Runnables(QTableWidgetItem * item);

	//xml的写操作
	void XML_WriteAll();
	void XML_Write_SRInterfaces();
	//宁缺毋滥，其余为方便统一代码
	void XML_Write_SRInterface_element(int& id_index_SRInterfaces_element_top, int& id_index_SRInterfaces_element, SenderReceiverInterface* SenderReceiverInterface_element, QTableWidget* tableWidget_SRInterface_element);
	void XML_Write_SwAddrMethods();
	void XML_Write_ReceiverPorts();
	void XML_Write_SenderPorts();
	void XML_Write_Runnables(int index_RunnablesEvent_top, int index_RunnablesEvent_element);//宁缺毋滥，填1,4
	void XML_Write_IRV();


public slots:
	//所有页面的索引换页
	void DirectoryClicked(QTreeWidgetItem* item); //表示点击左侧树状目录后，激发的槽函数
	void Preload();//获取xml全局变量
signals:
	//向AddPorts发送的变量
	//ports_text用于UI，HeaderLabels为表格列标题，AddElements为对应表格元素
	//void sendClickedAndPortsText(const QString &clickedText, const QString &ports_text, const QVector<QString> &HeaderLabels, const QVector<QVector<QString>> &AddElements);  //这个信号没有绑定槽函数

	void receive_Access_Entities_Done();

};
