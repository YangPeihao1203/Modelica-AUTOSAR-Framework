#pragma once

#include <QDialog>
#include "ui_Settings.h"
#include<QTreeWidget>

class MenuTreeWidget : public QTreeWidget {
public:
	MenuTreeWidget(QWidget *parent = nullptr); // 构造函数声明
	// 其他成员函数声明

private:
	// 声明其他私有成员变量和函数
};

class Settings : public QDialog
{
	Q_OBJECT

public:
	Settings(QWidget *parent = nullptr);
	~Settings();

private:
	Ui::SettingsUI *ui;

private slots:
	void on_okButton_clicked();

	void on_cancelButton_clicked();

	void on_helpButton_clicked();

	void on_applyButton_clicked();

	void on_pushButton_SolverDetails_clicked();

	void on_pushButton_AdditionalParament_clicked();
};
