#include "RunnablesPage.h"
#include <QDebug>
#include <QSplitter>



RunnablePage::RunnablePage(QWidget * parent):
	DetailPage(parent)
{

	//this->ui->lineEdit->setText("RunnableTest");

	ui->verticalLayout_2->removeWidget(this->ui->widget_4);
	ui->verticalLayout_2->removeWidget(this->ui->tableWidget);
	this->ui->widget_4->setHidden(true);
	this->ui->tableWidget->setHidden(true);
//	this->ui->widget_3->setLayout(nullptr);
	//this->uiEventWidget = new Ui::EventWidget();
	//uiEventWidget->setupUi(ui->widget_3);
	initEventWidget();





	//Util4ConfigXML util4ConfigXML;
	dataModel = new RunnableEntityModel();
	ui->tableView->setModel(dataModel);
	ui->tableView->horizontalHeader()->resizeSection(2, 300);
	//ReceiverPortPageComboBoxDelegate* delegate = new ReceiverPortPageComboBoxDelegate(ui->tableView);
	//ui->tableView->setItemDelegateForColumn(1, delegate);

	RunnablePageComboBoxDelegate* delegate = new RunnablePageComboBoxDelegate(ui->tableView);
	ui->tableView->setItemDelegateForColumn(2, delegate);
	connect(this->addButton, SIGNAL(clicked()), this, SLOT(slotOnAddButtonClicked()));
	connect(this->deleteButton, SIGNAL(clicked()), this, SLOT(slotOnDeleteButtonClicked()));
	connect(this->ui->lineEdit, &QLineEdit::textChanged, this, &RunnablePage::slotOnLineEditChanged);
	connect(this->ui->tableView, &QAbstractItemView::clicked, this, &RunnablePage::slotOnRunnableEntityClicked);
	connect(this->ui->tableView, &CustomTableView::clickEmptyArea, this, &RunnablePage::slotOnTableViewClickEmptyArea);
}

void RunnablePage::initEventWidget()
{
	ui->verticalLayout_2->setSpacing(0);
	ui->verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout"));
	ui->verticalLayout_2->setContentsMargins(-1, 0, -1, 0);
	QWidget* widget_4 = new QWidget(this->ui->widget_3);
	widget_4->setObjectName(QString::fromUtf8("widget_4"));
	QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
	sizePolicy.setHorizontalStretch(0);
	sizePolicy.setVerticalStretch(0);
	sizePolicy.setHeightForWidth(widget_4->sizePolicy().hasHeightForWidth());
	widget_4->setSizePolicy(sizePolicy);
	widget_4->setMinimumSize(QSize(0, 33));
	widget_4->setMaximumSize(QSize(16777215, 33));
	QHBoxLayout* horizontalLayout_2 = new QHBoxLayout(widget_4);
	horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
	horizontalLayout_2->setContentsMargins(-1, 0, -1, 0);
	QLabel* label = new QLabel(widget_4);
	label->setObjectName(QString::fromUtf8("label"));
	label->setText(QCoreApplication::translate("EventWidget", "Events", nullptr));
	horizontalLayout_2->addWidget(label);
	

	ui->verticalLayout_2->addWidget(widget_4);


	QWidget* widget = new QWidget(this->ui->widget_3);
	widget->setObjectName(QString::fromUtf8("widget"));
	widget->setMinimumSize(QSize(0, 33));
	QHBoxLayout* horizontalLayout_3 = new QHBoxLayout(widget);
	horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
	horizontalLayout_3->setContentsMargins(-1, 0, -1, 0);
	addEventButton = new QPushButton(widget);
	addEventButton->setObjectName(QString::fromUtf8("addEventButton"));

	horizontalLayout_3->addWidget(addEventButton);

	deleteEventButton = new QPushButton(widget);
	deleteEventButton->setObjectName(QString::fromUtf8("deleteButton"));
	addEventButton->setText(QCoreApplication::translate("EventWidget", "Add Event", nullptr));
	deleteEventButton->setText(QCoreApplication::translate("EventWidget", "Delete Event", nullptr));
	horizontalLayout_3->addWidget(deleteEventButton);

	QSpacerItem* horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

	horizontalLayout_3->addItem(horizontalSpacer_2);


	ui->verticalLayout_2->addWidget(widget);

	eventsTableWidget = new QTableWidget(this->ui->widget_3);
	eventsTableWidget->setObjectName(QString::fromUtf8("tableWidget"));
	eventsTableWidget->setColumnCount(2);
	QStringList head;
	head << "Event Type" << "Event Name";
	eventsTableWidget->setHorizontalHeaderLabels(head);
	eventsTableWidget->horizontalHeader()->setStretchLastSection(true);
	//eventsTableWidget->setSelectionMode(QAbstractItemView::MultiSelection); // 允许多行选择
	ui->verticalLayout_2->addWidget(eventsTableWidget);

	QWidget* widget_3 = new QWidget(this->ui->widget_3);
	widget_3->setObjectName(QString::fromUtf8("widget_3"));
	QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Preferred);
	sizePolicy1.setHorizontalStretch(0);
	sizePolicy1.setVerticalStretch(0);
	sizePolicy1.setHeightForWidth(widget_3->sizePolicy().hasHeightForWidth());
	widget_3->setSizePolicy(sizePolicy1);
	widget_3->setMinimumSize(QSize(0, 50));

	ui->verticalLayout_2->addWidget(widget_3);

	QWidget* widget_2 = new QWidget(this->ui->widget_3);
	widget_2->setObjectName(QString::fromUtf8("widget_2"));
	widget_2->setMinimumSize(QSize(0, 33));
	widget_2->setMaximumSize(QSize(16777215, 33));
	QHBoxLayout* horizontalLayout = new QHBoxLayout(widget_2);
	horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
	horizontalLayout->setContentsMargins(-1, 0, 9, 0);
	QSpacerItem* horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

	horizontalLayout->addItem(horizontalSpacer);

	applyEventButton = new QPushButton(widget_2);
	applyEventButton->setObjectName(QString::fromUtf8("applyButton"));
	applyEventButton->setText(QCoreApplication::translate("EventWidget", "Apply", nullptr));
	horizontalLayout->addWidget(applyEventButton);


	ui->verticalLayout_2->addWidget(widget_2);

	ui->widget_3->setHidden(true);

	connect(addEventButton,&QPushButton::clicked,this,&RunnablePage::slotOnAddEventButtonClicked);
	connect(deleteEventButton, &QPushButton::clicked, this, &RunnablePage::slotOnDeleteEventButtonClicked);
	connect(applyEventButton, &QPushButton::clicked, this, &RunnablePage::slotOnApplyEventButtonClicked);
	connect(eventsTableWidget, &QTableWidget::itemChanged, this, &RunnablePage::slotOnEventItemChanged);
}


void RunnablePage::slotOnAddButtonClicked() {
	Util4ConfigXML util4ConfigXML;
	dataModel->insertRows(util4ConfigXML.getRunnables()->getRunnableEntities().size(), 1);
}


void RunnablePage::slotOnDeleteButtonClicked()
{
	QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();

	QSet<int> selectedRowsSet;
	for (const QModelIndex &index : selectedIndexes) {
		selectedRowsSet.insert(index.row());
	}

	QList<int> selectedRowsList = selectedRowsSet.values();
	std::sort(selectedRowsList.begin(), selectedRowsList.end(), std::less<int>());
	if (selectedRowsList.isEmpty()) {
		return;
	}

	//从最后一行开始删除，防止索引变化影响前面的行
	while (!selectedRowsList.isEmpty()) {
		int row = selectedRowsList.last();
		ui->tableView->model()->removeRows(row, 1);
		selectedRowsList.removeLast();
	}
}

void RunnablePage::slotOnLineEditChanged(const QString & text)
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



void RunnablePage::slotOnEventTableCellChanged(int row, int column)
{
}

void RunnablePage::slotOnTableViewClickEmptyArea()
{
	qDebug() << "点击了空白区域";
	this->ui->widget_3->hide();
}

void RunnablePage::slotOnEventTypeChanged()
{
}

void RunnablePage::slotOnRunnableEntityClicked(const QModelIndex & index)
{
	eventsTableWidget->setRowCount(0);
	
	if (!index.isValid()) {
		this->ui->widget_3->hide();
		return;
	}

	this->ui->widget_3->show();
	
	Util4ConfigXML util4ConfigXML;

	int row = index.row();
	RunnableEntity* runnableEntity = util4ConfigXML.getRunnables()->getRunnableEntities().at(row);
	if (runnableEntity->getEvents() == nullptr) {
		deleteEventButton->setEnabled(false);
		return;
	}
	else {
		Events* events = runnableEntity->getEvents();
		QStringList EventTypeList = {"TimingEvent","DataReceivedEvent","ModeSwitchEvent","OperationInvokedEvent","InitEvent","DataReceiveErrorEvent","ExternalTriggerOccuredEvent"  };
		if (events->getEventPrototypes().size()==0) {
			deleteEventButton->setEnabled(false);
		}
		else {
			deleteEventButton->setEnabled(true);
		}
		previousValues.clear();
		eventsTableWidget->setRowCount(events->getEventPrototypes().size());
		int count = 0;
		for (auto eventPrototype : events->getEventPrototypes()) {
			
			QComboBox* comBox = new QComboBox();
			comBox->addItems(EventTypeList);
			comBox->setCurrentText(QString::fromStdString(eventPrototype->getEventType()->getValue()));
			eventsTableWidget->setCellWidget(count,0,comBox);
			QTableWidgetItem *eventNameItem = new QTableWidgetItem(QString::fromStdString(eventPrototype->getEventName()->getValue()));
			eventsTableWidget->setItem(count,1,eventNameItem);
			count++;
		}
	}
	
	
}

void RunnablePage::slotOnAddEventButtonClicked()
{
	qDebug() << "slotOnAddEventButtonClicked";
	
	QStringList EventTypeList = { "TimingEvent","DataReceivedEvent","ModeSwitchEvent","OperationInvokedEvent","InitEvent","DataReceiveErrorEvent","ExternalTriggerOccuredEvent" };
	QComboBox* comBox = new QComboBox();
	comBox->addItems(EventTypeList);
	comBox->setCurrentText("TimingEvent");
	
	QTableWidgetItem *eventNameItem = new QTableWidgetItem(QString::fromStdString("new"+ std::to_string(eventsTableWidget->rowCount())));
	//加一个重复性检查
	
		// 获取所有行第二列的值，并放入 QSet 中
	QSet<QString> secondColumnValues;

	for (int row = 0; row < eventsTableWidget->rowCount(); ++row) {
		QTableWidgetItem *item = eventsTableWidget->item(row, 1); // 获取第二列的项
		if (item) {
			QString value = item->text();
			secondColumnValues.insert(value);
		}
	}
	
	map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
	string newName = "new" + std::to_string(eventsTableWidget->rowCount());
	QString qNewName = QString::fromStdString(newName);
	if (name2IDMap.find(newName + "_event") != name2IDMap.end() || secondColumnValues.contains(qNewName)) {
		QErrorMessage *errorDialog = new QErrorMessage();
		errorDialog->setWindowTitle("Error");
		QString message = QString("The event name '%1'is a duplicate. AUTOSAR event names must be unique.").arg(QString::fromStdString("new" + std::to_string(eventsTableWidget->rowCount())));
		errorDialog->showMessage(message);
		return;
	}
	eventsTableWidget->insertRow(eventsTableWidget->rowCount());
	eventsTableWidget->setCellWidget(eventsTableWidget->rowCount() - 1, 0, comBox);
	eventsTableWidget->setItem(eventsTableWidget->rowCount() - 1, 1, eventNameItem);
	previousValues[eventNameItem] = qNewName;
	deleteEventButton->setEnabled(true);
}

void RunnablePage::slotOnDeleteEventButtonClicked()
{
	qDebug() << "slotOnDeleteEventButtonClicked";
	// 获取被选中的行
	QList<QTableWidgetItem *> selectedItems = eventsTableWidget->selectedItems();
	QList<int> selectedRows;

	// 提取被选中的行号
	for (const auto &item : selectedItems) {
		int row = item->row();
		if (!selectedRows.contains(row)) {
			selectedRows.append(row);
		}
	}

	// 将 selectedRows 中的值由大到小排列
	std::sort(selectedRows.begin(), selectedRows.end(), std::greater<int>());

	// 删除被选中的行
	for (const auto &row : selectedRows) {
		QTableWidgetItem* itemRomoved=eventsTableWidget->item(row,1);
		previousValues.remove(itemRomoved);
		eventsTableWidget->removeRow(row);
	}


	if (eventsTableWidget->rowCount() == 0) {
		deleteEventButton->setEnabled(false);
	}
}

void RunnablePage::slotOnApplyEventButtonClicked()
{
	qDebug() << "slotOnApplyEventButtonClicked";
	Util4ConfigXML util4ConfigXML;
	QItemSelectionModel *selectionModel = ui->tableView->selectionModel();
	QModelIndexList selectedIndexes = selectionModel->selectedIndexes();
	QModelIndex index = selectedIndexes.first();
	int row = index.row();
	RunnableEntity* runnableEntity = util4ConfigXML.getRunnables()->getRunnableEntities().at(row);
	if (eventsTableWidget->rowCount() < 0) {
		return;
	}
	else {
		if (runnableEntity->getEvents() == nullptr) {
			Events* events = new Events();
			runnableEntity->setEvents(events);
			events->addObserver(&MapRecordSingleton::getInstance());
		}
		vector<EventPrototype*> eventPrototypes;
		for (int row = 0; row < eventsTableWidget->rowCount(); ++row) {
			QComboBox *cellComboBox = qobject_cast<QComboBox*>(eventsTableWidget->cellWidget(row, 0)); // 获取第一列的项
			QTableWidgetItem *itemEvenName = eventsTableWidget->item(row, 1); // 获取第二列的项
			
			QString eventTypeText = cellComboBox->currentText();
			QString eventNameText = itemEvenName->text();
			EventPrototype* eventPrototype = new EventPrototype();
			eventPrototype->setID(util4ConfigXML.getUUID4());
			EventType* eventType = new EventType();
			EventName* eventName = new EventName();
			Period* period = new Period();
			period->setValue("1");
			eventType->setValue(eventTypeText.toStdString());
			eventName->setValue(eventNameText.toStdString());
			eventPrototype->setEventType(eventType);
			eventPrototype->setEventName(eventName);
			eventPrototype->setPeriod(period);
			eventPrototypes.push_back(eventPrototype);
		}
		runnableEntity->getEvents()->setEventPrototypes(eventPrototypes);


	}


}

void RunnablePage::slotOnEventItemChanged(QTableWidgetItem *item)
{
	qDebug() << "slotOnEventItemChanged";
	// 在这里进行校验
	string newName = item->text().toStdString();
	// 获取所有行第二列的值，并放入 QSet 中
	QSet<QString> secondColumnValues;

	for (int row = 0; row < eventsTableWidget->rowCount(); ++row) {
		QTableWidgetItem *itemOther = eventsTableWidget->item(row, 1); // 获取第二列的项
		if (row == item->row()) {
			continue;
		}
		if (itemOther) {
			QString value = itemOther->text();
			secondColumnValues.insert(value);
		}
	}

	map<string, string> name2IDMap = MapRecordSingleton::getInstance().getName2IDMap();
	QString qNewName = QString::fromStdString(newName);
	bool temp = name2IDMap.find(newName + "_event") != name2IDMap.end();
	if (previousValues.contains(item)&&(name2IDMap.find(newName + "_event") != name2IDMap.end() || secondColumnValues.contains(qNewName))) {
		QErrorMessage *errorDialog = new QErrorMessage();
		errorDialog->setWindowTitle("Error");
		QString message = QString("The event name '%1'is a duplicate. AUTOSAR event names must be unique.").arg(qNewName);
		errorDialog->showMessage(message);
		qDebug() << "Validation failed. Setting value to invalid is not allowed.";
		// 设置回原来的值或者其他处理逻辑
		item->setText(previousValues[item]);
	}
	else {
		// 校验通过，可以设置新值
		qDebug() << "Validation passed. Setting value to" << qNewName;
		previousValues[item] = qNewName;
	}
}


