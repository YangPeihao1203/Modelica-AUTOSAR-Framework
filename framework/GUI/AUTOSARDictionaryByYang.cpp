#include "AUTOSARDictionaryByYang.h"
#include <QMessageBox>


AUTOSARDictionaryByYang::AUTOSARDictionaryByYang(QWidget *parent)
	:QDialog(parent),
	uiTemplate4ARDictionary(new Ui::UITemplate4AUTOSARDictionary)
{
	uiTemplate4ARDictionary->setupUi(this);
	//把默认的"?"改为“最小化”、“最大化”
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);
	this->setUp();
	
	Util4ConfigXML* util4ConfigXML = new Util4ConfigXML();
	SRInterfaces* srInterfaces = util4ConfigXML->getSRInterfaces();
	srInterfaces->addObserver(this);
	CSInterfaces* csInterfaces = util4ConfigXML->getCSInterfaces();
	csInterfaces->addObserver(this);
	for (auto csInterface : csInterfaces->getClientServerInterfaces()) {
		csInterface->addObserver(this);
		csInterface->getOperations()->addObserver(this);
	}
	SwcComponent* swcComponent = util4ConfigXML->getSwcComponent();
	swcComponent->addObserver(this);
	util4ConfigXML->getXMLOptions()->getviewAndEditOptions()->addObserver(this);
	util4ConfigXML->getXMLOptions()->getPackagingOption()->addObserver(this);
	util4ConfigXML->getXMLOptions()->getPackagePaths()->addObserver(this);
	util4ConfigXML->getXMLOptions()->getAdditionalPackages()->addObserver(this);
	util4ConfigXML->getXMLOptions()->getAdditionalOptions()->addObserver(this);

	AUTOSARBean& autosarBean = util4ConfigXML->getAUTOSARInstance();
	if (autosarBean.getAUTOSARDictionary().at(0)->getMODEL_NAME().empty()) {
		ModelicaInfo& modelicaInfo = ModelicaInfo::getInstance();
		autosarBean.getAUTOSARDictionary().at(0)->setMODEL_NAME(modelicaInfo.getModelName());
	}
	if (autosarBean.getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->getID().empty()) {
		autosarBean.getAUTOSARDictionary().at(0)->getAtomicComponents()->getSwcComponent()->setID(util4ConfigXML->getUUID4());
	}

	AUTOSARPackageModel::getInstance();


	

}

void AUTOSARDictionaryByYang::setUp() {
	
	QSplitter *splitter = new QSplitter(this);
	splitter->setObjectName("splitter");
	splitter->setOrientation(Qt::Horizontal);
	arConstructor = new ARConstructor();

	navigationTree = arConstructor->constructNavigationTree(navItemPageMap);
	stackedWidget = arConstructor->constructPagesStackedWidget();

	navigationTree->setParent(splitter);
	stackedWidget->setParent(splitter);







	/*
	stackedWidget = new QStackedWidget(splitter);
	// 向 stackedWidget 添加页面
	QWidget *page1 = new QWidget(stackedWidget);
	QLabel *label1 = new QLabel("这是页面 1");
	page1->setLayout(new QVBoxLayout);
	page1->layout()->addWidget(label1);
	stackedWidget->addWidget(page1);
	

	QTreeWidget *navigationTree = new QTreeWidget(splitter);
	// 向 treeWidget 添加导航项
	QTreeWidgetItem *item1 = new QTreeWidgetItem(navigationTree);
	item1->setText(0, "导航项1");
	QTreeWidgetItem *item2 = new QTreeWidgetItem(navigationTree);
	item2->setText(0, "导航项2");
	

	navigationTree->setParent(splitter);
	stackedWidget->setParent(splitter);
	*/
	splitter->setMinimumSize(1200, 750);  // Adjust the width and height according to your preference
	splitter->addWidget(navigationTree);
	splitter->addWidget(stackedWidget);
	splitter->setSizes(QList<int>() << 350 << 600);
	splitter->setStretchFactor(0, 1);
	splitter->setStretchFactor(1, 2);

	QVBoxLayout *layout = new QVBoxLayout(this);
	layout->addWidget(splitter);
	setLayout(layout);

	// Set the minimum size of the main dialog
	setMinimumSize(1400, 800);  // Adjust the width and height according to your preference
	

	connect(navigationTree,&QTreeWidget::itemClicked,this, &AUTOSARDictionaryByYang::slotOnNavigationClicked);


}
//TODO
void AUTOSARDictionaryByYang::update(const NotificationData& data)
{
	cout << "this is update";
	dirtyFlag = true;
//	if (data.oldLen==data.newLen) {
		//表示用户只是修改
//		return;
//	}
	if (data.eventEnum == EventEnum::VectorChangeEvent) {
		Util4ConfigXML util4ConfigXML;
		if (data.label == Label::SRInterfacesLabel) {
			for (auto srInterface : util4ConfigXML.getSRInterfaces()->getSenderReceiverInterfaces()) {
				srInterface->addObserver(this);
			}
		}

		else if (data.label == Label::CSInterfacesLabel) {
			for (auto csInterface : util4ConfigXML.getCSInterfaces()->getClientServerInterfaces()) {
				csInterface->addObserver(this);
			}
		}
		else if (data.label == Label::OperationsLabel) {
			Operations* operations = data.operations;
			for (auto operation : operations->getOperationPrototypes()) {
				operation->addObserver(this);
			}
		}
		arConstructor->update(data, navItemPageMap);
	}
	else {
		arConstructor->update(data, navItemPageMap);

	}

}

void AUTOSARDictionaryByYang::slotOnNavigationClicked(QTreeWidgetItem * item, int column)
{
	qDebug() <<"item is"<<item;
	qDebug() << "column is" << column;
	QWidget* pageWiget = navItemPageMap[item];
	stackedWidget->setCurrentWidget(pageWiget);

}

void AUTOSARDictionaryByYang::showEvent(QShowEvent * event)
{
	Q_UNUSED(event);


}

void AUTOSARDictionaryByYang::closeEvent(QCloseEvent * event)
{
	QDialog::closeEvent(event);
	if (dirtyFlag) {
	QMessageBox::StandardButton reply;
	reply = QMessageBox::question(this, "close info", "Do you want to save the configuration to the file ?", QMessageBox::Yes | QMessageBox::No);
	
		if (reply == QMessageBox::Yes) {
			// 用户点击了“是”按钮，执行相应操作
			// 例如，执行某个动作或者保存数据
			// ...
			qDebug() << "yes" << endl;
			Util4ConfigXML util4ConfigXML;
			util4ConfigXML.saveXMLConfigFile();
		}
		else {
			// 用户点击了“否”按钮，执行相应操作
			// 例如，取消操作或者不保存数据
			// ...
			qDebug() << "no" << endl;
		}
	}

}

void AUTOSARDictionaryByYang::keyPressEvent(QKeyEvent * event)
{
	if (event->key() == Qt::Key_S && (event->modifiers() & Qt::ControlModifier)) {
		qDebug() << "Ctrl+S pressed in the dialog";
		// 处理 Ctrl+S 快捷键的逻辑
		Util4ConfigXML util4ConfigXML;
		util4ConfigXML.saveXMLConfigFile();
		dirtyFlag = false;
		event->accept(); // 接受事件，防止传递给基类

	}
	else {
		QDialog::keyPressEvent(event);
	}
}



