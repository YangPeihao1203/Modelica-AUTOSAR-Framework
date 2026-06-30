#pragma once

#include <QMainWindow>
#include "ui_MyMainWindow.h"
#include <QLabel>
#include <QComboBox>
#include <QStyledItemDelegate>
#include <QStandardItemModel>
#include <QPainter>
#include "AUTOSARDialog.h"
#include "QuickStart.h"
#include "CodeAdvisor.h"
#include "Settings.h"
#include "CodeInterface.h"
#include "CodeFor.h"
#include "GenerateCode.h"
#include "ViewCode.h"
#include "ShareDialog.h"

////工具栏下拉框与图标的垂直分布
class CustomItemDelegate : public QStyledItemDelegate
{
public:
	explicit CustomItemDelegate(QObject* parent = nullptr)
		: QStyledItemDelegate(parent)
	{
	}
	void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override
	{
		QStyleOptionViewItem newOption = option;
		initStyleOption(&newOption, index);

		QRect iconRect = newOption.rect.adjusted(0, 0, -newOption.fontMetrics.height(), 0);
		QRect textRect = newOption.rect.adjusted(iconRect.width(), 0, 0, 0);

		painter->save();

		// 绘制图标
		painter->drawPixmap(iconRect, newOption.icon.pixmap(iconRect.size(), QIcon::Normal));

		// 绘制文字
		painter->drawText(textRect, Qt::AlignVCenter, newOption.text);

		painter->restore();
	}
	QSize sizeHint(const QStyleOptionViewItem& option, const QModelIndex& index) const override
	{
		QSize size = QStyledItemDelegate::sizeHint(option, index);
		size.setHeight(size.height() + option.fontMetrics.height()); // 调整高度以容纳图标和文字
		return size;
	}
};

class MyMainWindow : public QMainWindow
{
	Q_OBJECT

public:
	MyMainWindow(QWidget *parent = nullptr);
	~MyMainWindow();

private:
	Ui::MyMainWindow *ui;
	AUTOSARDialog* AUTOSARDialog1;
	QuickStart* QuickStartDialog;
	CodeAdvisor* CodeAdvisorDialog;
	Settings* SettingsDialog;
	CodeInterface* CodeInterfaceDialog;
	CodeFor* CodeForDialog;
	GenerateCode* GenerateCodeDialog;
	ViewCode* ViewCodeDialog;
	ShareDialog* ShareDialog1;

private slots:
	void openAUTOSARDialog();
	void openQuickStartDialog();
	void showCodeAdvisorDialog();
	void onCodeAdvisorSelected(int index);
	void showSettingsDialog();
	void onSettingsSelected(int index);
	void openCodeInterfaceDialog();
	void onCodeForSelected(int index);
	void showGenerateCodeDialog();
	void onGenerateCodeSelected(int index);
	void openViewCodeDialog();
	void showShareDialog();
	void onShareSelected(int index);

};