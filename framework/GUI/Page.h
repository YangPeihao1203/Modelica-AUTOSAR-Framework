#pragma once
#include<qwidget.h>
#include <QTableWidget>
#include <QTextBrowser>
#include <QPushButton>
#include <QHeaderView>
#include <QCoreApplication>
#include <QVBoxLayout>
#include <QLineEdit>
#include "ui_SimplePage.h"
#include <QAbstractItemModel>
#include "ProxyModel.h"
#include <QSplitter>
#include "AUTOSARMappingsDelegate.h"
#include "ui_AUTOSARMappingWidget.h"
//#include "ui_AUTOSARMappingTreeWidget.h"
#include "GlobalStateManager .h"


//显示界面的page，有过滤的功能
class SimplePage:public QWidget {
	Q_OBJECT
public:
	SimplePage(QWidget *parent=nullptr);
	~SimplePage();

	
protected:
	Ui::UI4SimplePage* ui;
	//QTableWidget* tableWidget;
	//QLineEdit* lineEdit;
	//QPushButton* helpButton;
	

};
//在SimplePage的基础上，新增添加和删除的按钮
class DetailPage :public SimplePage {
	Q_OBJECT
public:
	DetailPage(QWidget *parent=nullptr);
	~DetailPage();

protected:
	QPushButton* addButton;
	QPushButton* deleteButton;
	QAbstractItemModel* dataModel;
	HighLightProxyModel* proxy;

};

class AUTOSARMappingWidget :public QWidget,public Observer {
	Q_OBJECT
public:
	AUTOSARMappingWidget(QWidget *parent = nullptr);
	void update(const NotificationData& data) {
		GlobalStateManager::instance().setApplyButtonMappingsEnabled(true);
	}
private:
	
	void slotOnConfigurateButtonClicked();
	void slotOnApplyButtonClicked();
	void slotOnRefreshButtonClicked();
protected:
	Ui::UI4ARMapping* ui;
	QAbstractItemModel* dataModel;
	HighLightProxyModel* proxy;
	HighLightProxyTreeModel* proxyTree;
public slots:
	void slotOnEditLineChanged(const QString& text);
	void slotOnEditLIneChanged2TreeView(const QString& text);

};

/*
class TestWidget :public QWidget {
	Q_OBJECT
public:
	TestWidget(QWidget *parent = nullptr);
private:


protected:
	Ui::mappingsTreeView* ui;
	QAbstractItemModel* dataModel;


};
*/


