#include "Page.h"
#pragma once

SimplePage::SimplePage(QWidget* parent)
	:QWidget(parent),
	ui(new Ui::UI4SimplePage)
{
	ui->setupUi(this);
	/*
	this->setObjectName(QString::fromUtf8("page_2"));
	QWidget* verticalLayoutWidget = new QWidget(this);
	verticalLayoutWidget->setObjectName(QString::fromUtf8("verticalLayoutWidget"));
	verticalLayoutWidget->setGeometry(QRect(10, 60, 401, 461));
	QVBoxLayout* verticalLayout_2 = new QVBoxLayout(verticalLayoutWidget);
	verticalLayout_2->setSpacing(6);
	verticalLayout_2->setContentsMargins(11, 11, 11, 11);
	verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
	verticalLayout_2->setContentsMargins(0, 0, 0, 0);
	QWidget* widget_7 = new QWidget(verticalLayoutWidget);
	widget_7->setObjectName(QString::fromUtf8("widget_7"));
	QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Fixed);
	sizePolicy2.setHeightForWidth(widget_7->sizePolicy().hasHeightForWidth());
	widget_7->setSizePolicy(sizePolicy2);
	widget_7->setMinimumSize(QSize(0, 20));
	QWidget* horizontalLayoutWidget_2 = new QWidget(widget_7);
	horizontalLayoutWidget_2->setObjectName(QString::fromUtf8("horizontalLayoutWidget_2"));
	horizontalLayoutWidget_2->setGeometry(QRect(0, -5, 401, 22));
	QHBoxLayout* horizontalLayout_24 = new QHBoxLayout(horizontalLayoutWidget_2);
	horizontalLayout_24->setSpacing(6);
	horizontalLayout_24->setContentsMargins(11, 11, 11, 11);
	horizontalLayout_24->setObjectName(QString::fromUtf8("horizontalLayout_24"));
	horizontalLayout_24->setContentsMargins(0, 0, 0, 0);
	QSpacerItem* horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

	horizontalLayout_24->addItem(horizontalSpacer);

	QLineEdit* lineEdit = new QLineEdit(horizontalLayoutWidget_2);
	lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
	QSizePolicy sizePolicy3(QSizePolicy::Minimum, QSizePolicy::Fixed);
	sizePolicy3.setHorizontalStretch(0);
	sizePolicy3.setVerticalStretch(0);
	sizePolicy3.setHeightForWidth(lineEdit->sizePolicy().hasHeightForWidth());
	lineEdit->setSizePolicy(sizePolicy3);

	horizontalLayout_24->addWidget(lineEdit);


	verticalLayout_2->addWidget(widget_7);

	QWidget* widget_8 = new QWidget(verticalLayoutWidget);
	widget_8->setObjectName(QString::fromUtf8("widget_8"));
	widget_8->setEnabled(true);
	sizePolicy2.setHeightForWidth(widget_8->sizePolicy().hasHeightForWidth());
	widget_8->setSizePolicy(sizePolicy2);
	widget_8->setMinimumSize(QSize(0, 20));
	QWidget* horizontalLayoutWidget_3 = new QWidget(widget_8);
	horizontalLayoutWidget_3->setObjectName(QString::fromUtf8("horizontalLayoutWidget_3"));
	horizontalLayoutWidget_3->setGeometry(QRect(0, 0, 401, 25));
	QHBoxLayout* horizontalLayout_25 = new QHBoxLayout(horizontalLayoutWidget_3);
	horizontalLayout_25->setSpacing(6);
	horizontalLayout_25->setContentsMargins(11, 11, 11, 11);
	horizontalLayout_25->setObjectName(QString::fromUtf8("horizontalLayout_25"));
	horizontalLayout_25->setContentsMargins(0, 0, 0, 0);
	QPushButton* helpButton = new QPushButton(horizontalLayoutWidget_3);
	helpButton->setObjectName(QString::fromUtf8("helpButton"));
	QSizePolicy sizePolicy4(QSizePolicy::Minimum, QSizePolicy::Expanding);
	sizePolicy4.setHorizontalStretch(0);
	sizePolicy4.setVerticalStretch(0);
	sizePolicy4.setHeightForWidth(helpButton->sizePolicy().hasHeightForWidth());
	helpButton->setSizePolicy(sizePolicy4);
	helpButton->setMinimumSize(QSize(10, 0));
	helpButton->setMaximumSize(QSize(40, 16777215));
	helpButton->setSizeIncrement(QSize(5, 0));

	horizontalLayout_25->addWidget(helpButton);

	QSpacerItem* horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

	horizontalLayout_25->addItem(horizontalSpacer_2);


	verticalLayout_2->addWidget(widget_8);

	QTableWidget* tableWidget = new QTableWidget(verticalLayoutWidget);
	tableWidget->setObjectName(QString::fromUtf8("tableWidget"));

	verticalLayout_2->addWidget(tableWidget);
	*/
	

}

SimplePage::~SimplePage()
{
}

DetailPage::DetailPage(QWidget * parent)
	:SimplePage(parent)
{
	addButton = new QPushButton();
	addButton->setText(QString("add"));
	deleteButton = new QPushButton();
	deleteButton->setText(QString("delete"));
	this->ui->horizontalLayout_2->insertWidget(0, addButton);
	this->ui->horizontalLayout_2->insertWidget(1, deleteButton);


	QSplitter *splitter = new QSplitter();
	splitter->setObjectName("splitter2");
	splitter->setOrientation(Qt::Vertical);
	this->ui->widget_2->setParent(this);
	this->ui->widget_3->setParent(this);
	splitter->addWidget(this->ui->tableView);
	splitter->addWidget(this->ui->widget_3);
	splitter->setStretchFactor(0, 3);
	splitter->setStretchFactor(1, 1);
	this->ui->verticalLayout->removeWidget(this->ui->tableView);
	this->ui->verticalLayout->removeWidget(this->ui->widget_3);
	this->ui->verticalLayout->addWidget(splitter);
	this->ui->widget->setFixedHeight(33);
	this->ui->widget_2->setFixedHeight(33);
	this->ui->widget_3->setHidden(true);
	
}

DetailPage::~DetailPage()
{
}

void AUTOSARMappingWidget::slotOnEditLineChanged(const QString & text)
{
	if (text != "") {
		proxy = new HighLightProxyModel(QColor(Qt::yellow), ui->tableView);
		proxy->setSourceModel(dataModel);
		ui->tableView->setModel(proxy);

		qDebug() << "text:" << text;
		QRegExp regExp(text, Qt::CaseInsensitive);
		proxy->setFilterRegExp(regExp);
	}
	else {
		proxy = new HighLightProxyModel(QColor(Qt::black), ui->tableView);
		proxy->setSourceModel(dataModel);
		ui->tableView->setModel(proxy);
		QRegExp regExp(text, Qt::CaseInsensitive);
		proxy->setFilterRegExp(regExp);
	}
}



AUTOSARMappingWidget::AUTOSARMappingWidget(QWidget * parent) :
	QWidget(parent),
	ui(new Ui::UI4ARMapping)
{
	ui->setupUi(this);
	ui->treeView->setHidden(true);

	//ui->pushButtonApply->setEnabled(false);
	ui->pushButtonApply->setEnabled(GlobalStateManager::instance().isApplyButtonMappingsEnabled());
	connect(ui->pushButtonConfiguration, &QPushButton::clicked, this, &AUTOSARMappingWidget::slotOnConfigurateButtonClicked);
	connect(ui->pushButtonApply, &QPushButton::clicked, this, &AUTOSARMappingWidget::slotOnApplyButtonClicked);
	connect(ui->pushButtonRefresh, &QPushButton::clicked, this, &AUTOSARMappingWidget::slotOnRefreshButtonClicked);
	connect(&GlobalStateManager::instance(), &GlobalStateManager::applyButtonStateMappingsChanged, [=](bool enabled) {
		// aCQuickStart 销毁后执行的代码
		ui->pushButtonApply->setEnabled(enabled);
		// 这里可以添加其他需要执行的代码
	});
	//connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &AUTOSARMappingWidget::slotOnEditLineChanged);
}


void AUTOSARMappingWidget::slotOnConfigurateButtonClicked()
{
	qDebug() << "slotOnConfigurateButtonClicked";
}

void AUTOSARMappingWidget::slotOnApplyButtonClicked()
{
	//qDebug() << "slotOnApplyButtonClicked";
	Util4ConfigXML util4ConfigXML;
	util4ConfigXML.saveXMLConfigFile();
	GlobalStateManager::instance().setApplyButtonMappingsEnabled(false);

	//新加 储存signalsXML
	Util4SignalsXML util4SignalsXML;
	util4SignalsXML.saveXMLSignalsFile();
}

void AUTOSARMappingWidget::slotOnRefreshButtonClicked()
{
	qDebug() << "slotOnRefreshButtonClicked";
}

void AUTOSARMappingWidget::slotOnEditLIneChanged2TreeView(const QString & text)
{
	if (text != "") {
		proxyTree = new HighLightProxyTreeModel(QColor(Qt::yellow), ui->treeView);
		proxyTree->setSourceModel(dataModel);
		ui->treeView->setModel(proxyTree);

		qDebug() << "text:" << text;
		QRegExp regExp(text, Qt::CaseInsensitive);
		proxyTree->setFilterRegExp(regExp);
	}
	else {
		proxyTree = new HighLightProxyTreeModel(QColor(Qt::black), ui->treeView);
		proxyTree->setSourceModel(dataModel);
		ui->treeView->setModel(proxyTree);
		QRegExp regExp(text, Qt::CaseInsensitive);
		proxyTree->setFilterRegExp(regExp);
	}
}


/*
TestWidget::TestWidget(QWidget * parent) :
	QWidget(parent),
	ui(new Ui::mappingsTreeView)
{
	ui->setupUi(this);
	
}*/