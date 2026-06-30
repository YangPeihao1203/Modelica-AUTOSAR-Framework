#pragma once
#include<QTreeWidget>
#include<QStackedWidget>
class AUTOSARDictionaryBuilder {

	
protected:
	QTreeWidget* navigationTree;
	QStackedWidget* stackedWidget;
	std::map<QTreeWidgetItem*, QWidget*>* navItemPageMap;
	QWidget* parent;

public:
	AUTOSARDictionaryBuilder(std::map<QTreeWidgetItem*, QWidget*>& navItemPageMap) {
		this->navItemPageMap = &navItemPageMap;
		//this->parent = &parent;
	}
	virtual QTreeWidget* getNavigation();
	virtual QStackedWidget* getStackedWidget();
	virtual void buildRootPart();
	virtual void buildComponentsPart();
	virtual void buildOtherPart();
	//std::map<QTreeWidgetItem*, QWidget*> getNavItemPageMap();
};