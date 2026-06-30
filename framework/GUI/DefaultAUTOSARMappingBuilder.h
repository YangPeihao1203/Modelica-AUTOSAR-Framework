#pragma once
#include<QHeaderView>
#include<QVBoxLayout>
#include<QTextEdit>
#include<QCoreApplication>
#include<QLabel>
#include "AUTOSARMappingBuilder.h"
#include<QTableWidget>
#include "DataStoresPage.h"
#include"DataTransfersPage.h"
#include "FunctionsPage.h"
#include "FunctionCallersPage.h"
#include"InportsPage.h"
#include"OutportsPage.h"
#include"ParametersMappingPage.h"
#include "SignalsStatesPage.h"
#include "ConnectionsPage.h"
class DefaultAUTOSARMappingBuilder :public AUTOSARMappingBuilder {
public:
	DefaultAUTOSARMappingBuilder() :
		AUTOSARMappingBuilder()
	{
		tabARMappingWidget = new QTabWidget();
	}
	void buildARMappingWidget() override;


public:
	QTabWidget* getTabARMappingWidget() override;




private:





};