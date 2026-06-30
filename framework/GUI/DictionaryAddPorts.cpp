#include "DictionaryAddPorts.h"
#include "ui_DictionaryAddPorts.h"
#include <QComboBox>
#include <QTableWidgetItem>
#include <QDebug>
#include "DictionaryMediator.h"

DictionaryAddPorts::DictionaryAddPorts(QWidget *parent)
	: QDialog(parent),
	ui(new Ui::DictionaryAddPortsClass)
{
	ui->setupUi(this);
	setWindowFlags(windowFlags() | Qt::WindowMinimizeButtonHint | Qt::WindowMaximizeButtonHint);

	connect(ui->AddButton_Ports, &QPushButton::clicked, this, &DictionaryAddPorts::on_AddButton_Ports_clicked);
	connect(&DictionaryMediator::getInstance(), &DictionaryMediator::autosarDictionaryDataChanged, this, &DictionaryAddPorts::onAUTOSARDictionaryDataChanged);

	clickedText = DictionaryMediator::getInstance().getClickedText();
	ports_text = DictionaryMediator::getInstance().getPortsText(); 
	HeaderLabels = DictionaryMediator::getInstance().getHeaderLabels();
	AddElements = DictionaryMediator::getInstance().getAddElements();

	ui->label_ports->setText(ports_text);

	QTableWidget* tableWidget = ui->tableWidget;
	if (!HeaderLabels.isEmpty())
	{
		tableWidget->setColumnCount(HeaderLabels.size());
		for (int col = 0; col < HeaderLabels.size(); ++col)
		{
			tableWidget->setHorizontalHeaderItem(col, new QTableWidgetItem(HeaderLabels[col]));
			const QVector<QString>& columnData = AddElements[col];

			if (columnData.size() == 1) {  //如果数据就一行，则直接表示。否则，就用下拉框吧表示。
				QTableWidgetItem* item = new QTableWidgetItem(columnData[0]);
				item->setTextAlignment(Qt::AlignCenter);
				ui->tableWidget->setItem(0, col, item);
			}
			else if (columnData.size() > 1) {
				QComboBox* comboBox = new QComboBox();
				comboBox->addItems(columnData.toList());

				if (clickedText == "CompuMethods") comboBox->setCurrentIndex(1); //如果是给CompuMethods添加项，则将默认的下拉框显示第2个元素（标签为1）
				else if (clickedText == "SwAddrMethods") comboBox->setCurrentIndex(6);
				else comboBox->setCurrentIndex(0);

				ui->tableWidget->setCellWidget(0, col, comboBox);
			}
		}
	}

}

DictionaryAddPorts::~DictionaryAddPorts()
{}

void DictionaryAddPorts::onAUTOSARDictionaryDataChanged()
{
	//qDebug() << "wow clickedText: " << clickedText;
	//qDebug() << "wow ports_text: " << ports_text;
}

void DictionaryAddPorts::on_AddButton_Ports_clicked()
{
	QVector<QString> tableData;
	for (int col = 0; col < ui->tableWidget->columnCount(); ++col)
	{
		QTableWidgetItem* item = ui->tableWidget->item(0, col);
		if (item)//文本
		{
			tableData.append(item->text());
		}
		else//下拉框
		{
			QWidget* cellWidget = ui->tableWidget->cellWidget(0, col);
			if (cellWidget)
			{
				QComboBox* comboBox = qobject_cast<QComboBox*>(cellWidget);
				QString selectedOption = comboBox->currentText();
				if (!selectedOption.isEmpty()) tableData.append(selectedOption);
				else tableData.append("");
			}
		}
	}
	emit sendAddTableData(tableData);
	close();
}

