#pragma once
#include <QTableView>
#include <QMouseEvent>
#include <QDebug>

class CustomTableView : public QTableView {
	Q_OBJECT
public:

	CustomTableView(QWidget *parent = nullptr) : QTableView(parent) {}

protected:
	void mousePressEvent(QMouseEvent *event) override {
		QModelIndex index = indexAt(event->pos());

		// 如果索引无效，即点击了空白区域
		if (!index.isValid()) {
			emit clickEmptyArea();
			// 在这里执行你想要的操作
		}
		else {
			// 如果索引有效，即点击了表格部分
			QTableView::mousePressEvent(event); // 交给父类处理
		}
	}
signals:
	void clickEmptyArea();
};