#pragma once


#ifdef MW_BATCH_SIM_PLUGIN_LIB
# define MW_BATCH_SIM_PLUGIN_API __declspec(dllexport)
#else
# define MW_BATCH_SIM_PLUGIN_API __declspec(dllimport)
#endif

#include <mw_sdk.h>
#include "MyMainWindow.h"
#include "MediumSWC.h"
#include "acquickstart.h"

class MW_BATCH_SIM_PLUGIN_API AUTOSARBlocksetPlugin : public MwPlugin
{
	Q_OBJECT
		Q_PLUGIN_METADATA(IID MwAppId FILE "mw_batch_sim.json")

public:
	AUTOSARBlocksetPlugin();
	~AUTOSARBlocksetPlugin();

public:
	virtual bool initialize(QString *errorString) override;
	
	virtual void extensionsInitialized() override;

private slots:
	void SlotShowAUTOSARBlockset();
	
	//void test_model_loading();
	//void _Done_func();
private:
	QAction *actionAUTOSARBlockset;
	MyMainWindow *mainWindow;
	ACQuickStart *aCQuickStart;

signals:
	/*
	void sendModelLists(std::vector<std::string>&entityFullName_list, std::vector<std::string>&rPORTFullName_list,
		std::vector<std::string>&pPORTFullName_list, std::vector<std::string>&pIDFullName_list,
		std::vector<std::string>&pIDName_list, std::vector<std::string>&iRVFullName_list,
		std::vector<std::vector<std::string>>RunnableEntity_nameConnectComClass_list_list, std::vector<std::vector<bool>>RunnableEntity_isInDirection_list_list);
	void _Done();
	*/
};