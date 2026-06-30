#pragma once

#include <QDialog>
#include "ui_DictionaryAddPorts.h"
#include "DictionaryMediator.h"

class DictionaryAddPorts : public QDialog
{  //每次增加元素，都是增加一个
	Q_OBJECT

public:
	DictionaryAddPorts(QWidget *parent = nullptr);
	~DictionaryAddPorts();

private:
	Ui::DictionaryAddPortsClass *ui;
	DictionaryAddPorts* DictionaryAddPortsDialog;

	QString clickedText;  //表示当前要给什么类别add 项
	QString ports_text;  //表示是什么类型的port
	QVector<QString> HeaderLabels;//表示add界面的标题列表。
	QVector<QVector<QString>> AddElements;//表示add界面添加的各个元素。二维，第一维度表示列，第二维度表示行。

private slots:
	void on_AddButton_Ports_clicked();		//当前页面的add按钮点击事件信号绑定。获取添加框中的信息，并传递给信号sendAddTableData
	void onAUTOSARDictionaryDataChanged();  //和DictionaryMediator的信号autosarDictionaryDataChanged绑定。

signals:
	void sendAddTableData(QVector<QString>& tableData); //表示用户点击add后的信号，在本类的on_AddButton_Ports_clicked函数调用发送。
};
