#include "ElementMappings.h"
#include "ui_ElementMappings.h"
#include<QListWidget>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QStandardItemModel>
#include<QPushButton>
#include<QLabel>
#include<QTreeWidget>
#include<QHeaderView>
#include<QStackedWidget>
#include<QDebug>
#include <QTabWidget>

ElementMappings::ElementMappings(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);



}

ElementMappings::~ElementMappings()
{}
