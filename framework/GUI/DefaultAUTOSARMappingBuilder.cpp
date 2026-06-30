#include "DefaultAUTOSARMappingBuilder.h"

void DefaultAUTOSARMappingBuilder::buildARMappingWidget()
{
	QWidget* tabPage_Functions = new FunctionsPage(); 
	tabARMappingWidget->addTab(tabPage_Functions, "Functions");
	/*
	QTableWidget* tableWidget_Functions = new QTableWidget();
	int column__Functions = 2;
	tableWidget_Functions->setColumnCount(column__Functions);
	QStringList headers_Functions; headers_Functions << "Source" << "Runnable";
	tableWidget_Functions->setHorizontalHeaderLabels(headers_Functions);
	QVBoxLayout* layout_Functions = new QVBoxLayout(); 
	layout_Functions->addWidget(tableWidget_Functions);
	tabPage_Functions->setLayout(layout_Functions);*/

	//Inports
	QWidget* tabPage_Inports = new InportsPage(); 
	tabARMappingWidget->addTab(tabPage_Inports, "Inports");
	/*
	QTableWidget* tableWidget_Inports = new QTableWidget();
	tableWidget_Inports->setColumnCount(4);
	QStringList headers_Inports; headers_Inports << "Source" << "DataAccessMode" << "Port" << "Element";
	tableWidget_Inports->setHorizontalHeaderLabels(headers_Inports);
	QVBoxLayout* layout_Inports = new QVBoxLayout(); layout_Inports->addWidget(tableWidget_Inports);
	tabPage_Inports->setLayout(layout_Inports);
	*/

	//Outports
	QWidget* tabPage_Outports = new OutportsPage();
	tabARMappingWidget->addTab(tabPage_Outports, "Outports");
	/*
	QTableWidget* tableWidget_Outports = new QTableWidget();
	tableWidget_Outports->setColumnCount(4);
	QStringList headers_Outports; headers_Outports << "Source" << "DataAccessMode" << "Port" << "Element";
	tableWidget_Outports->setHorizontalHeaderLabels(headers_Outports);
	QVBoxLayout* layout_Outports = new QVBoxLayout(); layout_Outports->addWidget(tableWidget_Outports);
	tabPage_Outports->setLayout(layout_Outports);
	*/
	//Parameters
	QWidget* tabPage_ParametersMappings = new ParametersMappingPage();
	tabARMappingWidget->addTab(tabPage_ParametersMappings, "Parameters");


	//Data Stores
	QWidget* tabPage_DataStores = new DataStoresPage();
	tabARMappingWidget->addTab(tabPage_DataStores, "Data Stores");



	//Signals/States
	QWidget* tabPage_SignalsStates = new SignalStatesPage(); 
	tabARMappingWidget->addTab(tabPage_SignalsStates, "Signals/States");
	/*
	QTableWidget* tableWidget_States = new QTableWidget();
	tableWidget_States->setColumnCount(3);
	QStringList headers_SignalsStates; headers_SignalsStates << "Source" << "Mapped To" << "Path";
	tableWidget_States->setHorizontalHeaderLabels(headers_SignalsStates);
	QVBoxLayout* layout_SignalsStates = new QVBoxLayout(); layout_SignalsStates->addWidget(tableWidget_States);
	tabPage_SignalsStates->setLayout(layout_SignalsStates);
	*/

	//Data Transfers
	QWidget* tabPage_DataTransfers = new DataTransfersPage(); 
	tabARMappingWidget->addTab(tabPage_DataTransfers, "Data Transfers");
	/*
	QTableWidget* tableWidget_DataTransfers = new QTableWidget();
	tableWidget_DataTransfers->setColumnCount(3);
	QStringList headers_DataTransfers; headers_DataTransfers << "Source" << "IrvAccessMode" << "IrvName";
	tableWidget_DataTransfers->setHorizontalHeaderLabels(headers_DataTransfers);
	QVBoxLayout* layout_DataTransfers = new QVBoxLayout(); layout_DataTransfers->addWidget(tableWidget_DataTransfers);
	tabPage_DataTransfers->setLayout(layout_DataTransfers);
	*/
	//Function Callers
	QWidget* tabPage_FunctionCallers = new FunctionCallersPage();
	tabARMappingWidget->addTab(tabPage_FunctionCallers, "Function Callders");
	//Connections
	QWidget* tabPage_Connections = new ConnectionsPage();
	tabARMappingWidget->addTab(tabPage_Connections, "Connections");
}

QTabWidget * DefaultAUTOSARMappingBuilder::getTabARMappingWidget()
{
	return this->tabARMappingWidget;
}
