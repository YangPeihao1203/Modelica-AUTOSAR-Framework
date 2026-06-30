#pragma once
#include <QWidget>
#include "autosar.h"
#include "ui_XMLOptionsPage.h"
#include<QMessageBox>
class XMLOptionsPage :public QWidget,public Observer {
	Q_OBJECT
public:

	XMLOptionsPage(QWidget* parent = nullptr);
	void update(const NotificationData& data);
private:
	Ui::Ui4XMLOptions* ui;
private slots:
	void slotOnApplyButtonClicked();
	void slotOnInputLineChanged(const QString &text);



};