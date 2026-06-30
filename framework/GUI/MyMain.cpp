#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "MappingsPropertyInspector.h"
#include "MappingsSWComponent.h"
#include "MyMainWindow.h"


class MappingspropertyInspectorDlg : public QWidget {
	Q_OBJECT
public:
	MappingspropertyInspectorDlg(QWidget *parent = nullptr) : QWidget(parent) {
		setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
	}
};

class MappingsSWComponentDlg : public QWidget {
	Q_OBJECT
public:
	MappingsSWComponentDlg(QWidget *parent = nullptr) : QWidget(parent) {
		setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
	}
};

class MyMainWindow : public QMainWindow {
	Q_OBJECT
public:
	MyMainWindow() {
		QWidget *centralWidget = new QWidget(this);
		QHBoxLayout *horizontalLayout = new QHBoxLayout(centralWidget);

		MappingspropertyInspectorDlg * mappingsPropertyInspectorDlg = new MappingspropertyInspectorDlg();
		MappingsSWComponentDlg *mappingsSWComponentDlg = new MappingsSWComponentDlg();

		horizontalLayout->addWidget(mappingsPropertyInspectorDlg);
		horizontalLayout->addWidget(mappingsSWComponentDlg);

		setCentralWidget(centralWidget);

		// 设置布局管理器
		this->setGeometry(0, 0, 800, 600);
		centralWidget->setGeometry(0, 0, 800, 600);

		// 连接信号和槽
		connect(this, &MyMainWindow::resizeEvent, [this, &mappingsPropertyInspectorDlg,&mappingsSWComponentDlg](QResizeEvent*) {
			// 获取 MyMainWindow 的大小信息
			QRect mainWindowRect = this->geometry();
			int mainWindowWidth = mainWindowRect.width();
			int mainWindowHeight = mainWindowRect.height();
			int mainWindowRight = mainWindowRect.right();
			int mainWindowBottom = mainWindowRect.bottom();
			int menuHeight = 103;
			int piwidth = 3; //PI 的宽度占比
			int SWCheight = 4; //SWC 的高度占比

			// 重新计算 MappingspropertyInspectorDlg 和 MappingsSWComponentDlg 的大小和位置
			mappingsPropertyInspectorDlg->setGeometry(mainWindowRight - mainWindowWidth / piwidth, mainWindowBottom - mainWindowHeight + menuHeight, mainWindowWidth / piwidth, mainWindowHeight - menuHeight);
			mappingsSWComponentDlg->setGeometry(mainWindowRight - mainWindowWidth / (piwidth + SWCheight), mainWindowBottom - mainWindowHeight + SWCheight, mainWindowWidth / (piwidth + SWCheight), mainWindowHeight - SWCheight);
		});
	}
};

int main(int argc, char *argv[]) {
	QApplication a(argc, argv);
	//MyMainWindow w;
	//w.show();
	return a.exec();
}