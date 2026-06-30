#pragma once
#include<QTabWidget>
class AUTOSARMappingBuilder {


protected:
	QTabWidget* tabARMappingWidget;


public:
	AUTOSARMappingBuilder() {

	}
	virtual QTabWidget* getTabARMappingWidget();

	virtual void buildARMappingWidget();

};