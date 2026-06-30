#include "ui_Template4AUTOSARDictionary.h"
#include <QDialog>
#include<QTreeWidget>
#include<QStackedWidget>
#include "Util4ConfigXML.h"
#include<QDebug>
#include <QSplitter>
#include "ARConstructor.h"
#include"AUTOSARDictionaryModel.h"


class AUTOSARDictionaryByYang :public QDialog,public Observer
{
	Q_OBJECT
public:
	AUTOSARDictionaryByYang(QWidget *parent = nullptr);

	void update(const NotificationData& data);
private:
	Ui::UITemplate4AUTOSARDictionary *uiTemplate4ARDictionary;

	QTreeWidget* navigationTree;
	QStackedWidget* stackedWidget;
	std::map<QTreeWidgetItem*, QWidget*> navItemPageMap;

	ARConstructor* arConstructor;
	bool dirtyFlag=false;

public slots:
	void setUp();
	void slotOnNavigationClicked(QTreeWidgetItem *item,int column);

protected:
	void showEvent(QShowEvent *event) override;

	void closeEvent(QCloseEvent *event) override;
	void keyPressEvent(QKeyEvent *event) override;
};