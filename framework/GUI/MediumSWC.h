#pragma once

#include <QDialog>

#include "mw_batch_sim_plugin.h"

class MediumSWC : public QDialog
{
	Q_OBJECT

public:
	static MediumSWC& getInstance()
	{
		static MediumSWC instance;
		return instance;
	}

	void get_plugin_lists(std::vector<std::string>&entityFullName_list, std::vector<std::string>&rPORTFullName_list,
		std::vector<std::string>&pPORTFullName_list, std::vector<std::string>&pIDFullName_list,
		std::vector<std::string>&pIDName_list, std::vector<std::string>&iRVFullName_list,
		std::vector<std::vector<std::string>>RunnableEntity_nameConnectComClass_list_list, std::vector<std::vector<bool>>RunnableEntity_isInDirection_list_list);

	std::vector<std::string> get_entityFullName_list();
	std::vector<std::string> get_rPORTFullName_list();
	std::vector<std::string> get_pPORTFullName_list();
	std::vector<std::string> get_pIDFullName_list();
	std::vector<std::string> get_pIDName_list();
	std::vector<std::string> get_iRVFullName_list();

	std::vector<std::vector<std::string>>get_RunnableEntity_nameConnectComClass_list_list();
	std::vector<std::vector<bool>>get_RunnableEntity_isInDirection_list_list();


private:
	std::vector<std::string>entityFullName_list;
	std::vector<std::string>rPORTFullName_list;
	std::vector<std::string>pPORTFullName_list;
	std::vector<std::string>pIDFullName_list;
	std::vector<std::string>pIDName_list;
	std::vector<std::string>iRVFullName_list;

	std::vector<std::vector<std::string>>RunnableEntity_nameConnectComClass_list_list;
	std::vector<std::vector<bool>>RunnableEntity_isInDirection_list_list;

	MediumSWC() {};
	MediumSWC(const MediumSWC&) = delete;		//单例模式
	MediumSWC& operator=(const MediumSWC&) = delete;  //单例模式

signals:
	void medium_send_plugin_lists();
};
