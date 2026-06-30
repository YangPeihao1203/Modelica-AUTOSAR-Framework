#include "AUTOSARBlocksetPlugin.h"
#include "MappingsSWComponent.h"
#include <mw_develop/mw_workbench_core.h>
#include <mw_develop/mw_sim_inst_panel.h>
#include <QAction>
#include <QDialog>
#include "MyMainWindow.h"
#include "ui_MyMainWindow.h"
#include "autosar_configuration_class.h"
#include<utils.h>
#include "Util4ConfigXML.h"
#include <QMessageBox>
#include "AUTOSARDictionaryDlg.h"
#include <QTextCodec>
//#include <iostream>


//#include "MainWindowByYang.h"
#include "ModelicaBeans.h"



#define ClassMgrPtr MwAppPtr->GetClassManager()




AUTOSARBlocksetPlugin::AUTOSARBlocksetPlugin()
	: mainWindow(nullptr)
{
	
	
	
	actionAUTOSARBlockset = new QAction(QIcon(":/MwBatchSimPlugin/Resources/AUTOSARBlocket.ico"), QStringLiteral("AUTOSAR"));
	
	connect(actionAUTOSARBlockset, &QAction::triggered, this, &AUTOSARBlocksetPlugin::SlotShowAUTOSARBlockset);
	
	//connect(this, &AUTOSARBlocksetPlugin::_Done, MyMainWindow1->AUTOSARDictionaryDialog, &AUTOSARDictionaryDlg::Preload);
	//connect(this, &AUTOSARBlocksetPlugin::_Done, MyMainWindow1->MappingsSWComponentDlg, &MappingsSWComponent::XML_Preload);
	
	}

AUTOSARBlocksetPlugin::~AUTOSARBlocksetPlugin() {}

/*
void AUTOSARBlocksetPlugin::_Done_func()
{
	emit _Done();
}
*/

void AUTOSARBlocksetPlugin::SlotShowAUTOSARBlockset()
{
	

//	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();


	string arTempPath = util4ConfigXML->getARTempPath();
	util4ConfigXML->createDirectoryIfNotExists(arTempPath);

	QString filePath = QFileDialog::getOpenFileName(nullptr, "select .mo file", QDir::homePath(), "MO File (*.mo)");

	// 判断用户是否取消了选择
	if (filePath.isEmpty()) {
		qDebug() << "用户取消选择";
		return;
	}
	else {
		qDebug() << "选择的文件路径：" << filePath;
	}
	//filePath = "C:\\Users\\ASUS\\Desktop\\M\\M2\\Examples\\autosar_swc.mo";
	//QString str_file = "C:\\Users\\ASUS\\Desktop\\M\\M2\\Examples\\autosar_swc.mo";


	//QString str_file = "C:\\Users\\ASUS\\Desktop\\M\M2\\Examples\\autosar_swc.mo";
	//bool res1 = ClassMgrPtr->GetMoHandler()->OpenFile(str_file.toStdWString());
	//MWint topKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(str_file.toStdString());

	QString pathModel = util4ConfigXML->constructPathFromFolder(filePath);

	bool res=ClassMgrPtr->GetMoHandler()->OpenFile(filePath.toStdWString());
	
	/*
	if (pathModel.endsWith("_Example")) {
		QString temp=pathModel.split(".").last();
		int index = temp.lastIndexOf("_Example");
		if (index != -1) {
			temp.remove(index, temp.length() - index);
		}
		pathModel = pathModel + "." + temp;
	}
	else if (pathModel.endsWith("_pkg")) {
		QString temp = pathModel.split(".").last();
		int index = temp.lastIndexOf("_pkg");
		if (index != -1) {
			temp.remove(index, temp.length() - index);
		}
		pathModel = pathModel + "." + temp;
	}
	else {
		// 弹出一个警告框
		QMessageBox warningBox;
		warningBox.setIcon(QMessageBox::Warning);
		warningBox.setText("Please make sure the model struct correct!");
		warningBox.setWindowTitle("AUTOSAR Blockset Error");
		warningBox.exec();
		return;
	}
	*/

	// pathModel = "M2.Examples.autosar_swc_Example";

	pathModel = util4ConfigXML->getARModelPath(pathModel);

	MWint topKey = ClassMgrPtr->GetMoHandler()->GetKeyByTypeName(pathModel.toStdString());


	ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
	modelicaInfo.setMoFilePath(filePath.toStdString());
	modelicaInfo.setFullName(pathModel.toStdString());
	modelicaInfo.loadInfo();


	

	//string test=util4ConfigXML->getInstallFilePath();


	MwMoGraphicsViewController *mo_controller = MwAppPtr->GetWorkbench()->GetMoGVController();
	//MWint cur_key = mo_controller->GetCurrentClassKey();
	MWint cur_key = topKey;

	MWint topClassKey = ClassMgrPtr->GetMoHandler()->GetTopClassInFileByKey(cur_key);
	//若未打开模型，则点击无反应
	if (!topClassKey) {
		// 弹出一个警告框
		QMessageBox warningBox;
		warningBox.setIcon(QMessageBox::Warning);
		warningBox.setText("Please load AUTOSAR Model Firstly");
		warningBox.setWindowTitle("AUTOSAR Blockset Warning");
		warningBox.exec();
		return;
	}
	
	
	//当前绝对路径
	std::string current_Abs_Directory = util4ConfigXML->getWorkPath();
	//带层次的模型名
	std::string topName = ClassMgrPtr->GetMoHandler()->GetFullnameProp(topClassKey);


	//模型名拼接成xml配置文件名
	std::string NameXmlConfiguration = util4ConfigXML->getNameXmlConfiguration();

	
	mainWindow = new MyMainWindow();
	//如果不存在，则新建空xml，用于writefile
	if (!util4ConfigXML->fileExists(current_Abs_Directory,NameXmlConfiguration))
	{
		aCQuickStart = new ACQuickStart();
		aCQuickStart->show();
		if (mainWindow){
			QObject::connect(aCQuickStart, &QMainWindow::destroyed, mainWindow, &QMainWindow::show);
		}

	}
	else {
		mainWindow->show();
	}
	
	
}





bool AUTOSARBlocksetPlugin::initialize(QString *errorString)
{
	MwWorkbench *work_bench = MwAppPtr->GetWorkbench();
	work_bench->AddActionToToolBar(actionAUTOSARBlockset);
	return true;
}

void AUTOSARBlocksetPlugin::extensionsInitialized()
{
}




