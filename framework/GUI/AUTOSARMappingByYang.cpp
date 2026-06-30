#include "AUTOSARMappingByYang.h"
#include "QSpacerItem"
#include "QHBoxLayout"

AUTOSARMappingByYang::AUTOSARMappingByYang(QWidget *parent)
	:QDialog(parent),
	ui(new Ui::MappingsSWComponentClass) 
{
	ui->setupUi(this);
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);
	//tabWidget = new QTabWidget(this);
	ARConstructor* arConstructor = new ARConstructor();
	tabWidget = arConstructor->constructTabARMappingWidget();
	tabWidget->setParent(this);
	/*
	buttonConfigurate = new QPushButton("Configurate");
	buttonApply = new QPushButton("Apply");
	buttonRefresh = new QPushButton("Refresh");

	QSpacerItem *spacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);
	QHBoxLayout *layout_buttons = new QHBoxLayout();
	layout_buttons->addWidget(buttonConfigurate);
	layout_buttons->addWidget(buttonApply);
	layout_buttons->addWidget(buttonRefresh);
	layout_buttons->addItem(spacer);

	
	mainLayout->addLayout(layout_buttons);
	*/
	QVBoxLayout* mainLayout = new QVBoxLayout(this);
	mainLayout->addWidget(tabWidget);
	setLayout(mainLayout);

	resize(1000, 800);
	connect(tabWidget, &QTabWidget::currentChanged, this, &AUTOSARMappingByYang::tabChanged);
}

void AUTOSARMappingByYang::tabChanged(int index)
{
	tabWidget->setCurrentIndex(index);
}