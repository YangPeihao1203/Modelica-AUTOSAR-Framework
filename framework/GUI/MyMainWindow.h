#pragma once
#include "ui_MyMainWindow.h"

#include <QMainWindow>
#include <QLabel>
#include <QComboBox>
#include <QStyledItemDelegate>
#include <QStandardItemModel>
#include <QPainter>
#include <QListView>

#include "AUTOSARDialog.h"
#include "QuickStart.h"
#include "CodeAdvisor.h"
#include "Settings.h"
#include "CodeInterface.h"
#include "CodeFor.h"
#include "GenerateCode.h"
#include "ViewCode.h"
#include "ShareDialog.h"
#include "AUTOSARDictionaryDlg.h"
#include "MappingsSWComponent.h"
#include "MappingsPropertyInspector.h"

#include "AUTOSARDictionaryByYang.h"
#include "AUTOSARMappingByYang.h"

//工具栏下拉框与图标的垂直分布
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
	MyMainWindow(QWidget *parent = nullptr); //干了两个事情，一个是创建UI、一个是绑定连接器
	~MyMainWindow();
	AUTOSARDictionaryDlg* AUTOSARDictionaryDialog;
	MappingsSWComponent* MappingsSWComponentDlg;
private:
	Ui::MyMainWindow1 *ui;
	QPoint windowPosition;
	QSize windowSize;

	AUTOSARDialog* AUTOSARDialog1;
	QuickStart* QuickStartDialog;
	CodeAdvisor* CodeAdvisorDialog;
	Settings* SettingsDialog;
	
	CodeFor* CodeForDialog;
	GenerateCode* GenerateCodeDialog;
	ViewCode* ViewCodeDialog;
	ShareDialog* ShareDialog1;
	MappingsPropertyInspector* MappingsPropertyInspectorDlg;
	

	QAction* actionAUTOSAR_C;
	QAction* actionQuickStart;
	QToolButton* toolButton_CodeAdvisor;
	QComboBox* comboBox_CodeAdvisor;
	QToolButton* toolButton_Settings;
	QComboBox* comboBox_Settings;
	QComboBox* comboBox_CodeInterface;
	QComboBox *comboBox_CodeFor;
	QToolButton* toolButton_GenerateCode;
	QComboBox* comboBox_GenerateCode;
	QAction* actionViewCode;
	QToolButton* toolButton_Share;
	QComboBox* comboBox_Share;

private slots:
	void SetUpUI();
	void InitConnections();

	void SetUpUI_AUTOSAR();
	void SetUpUI_QuickStart();
	void SetUpUI_CodeAdvisor();
	void SetUpUI_Settings();
	void SetUpUI_CodeInterface();
	void SetUpUI_CodeFor();
	void SetUpUI_GenerateCode();
	void SetUpUI_ViewCode();
	void SetUpUI_OpenObject_RemoveHighlighting();
	void SetUpUI_Share();
	void SetUpUI_addSeparator();

	void openAUTOSARDialog();
	void openQuickStartDialog();
	void showCodeAdvisorDialog();
	void onCodeAdvisorSelected(int index);
	void showSettingsDialog();
	void onSettingsSelected(int index);
	void onCodeInterfaceSelected(int index);
	void showDictionary();
	void showMappings();
	void onCodeForSelected(int index);
	void showGenerateCodeDialog();
	void onGenerateCodeSelected(int index);
	void showViewCodeDialog();
	void showShareDialog();
	void onShareSelected(int index);

protected:
	void moveEvent(QMoveEvent* event) override;
	void resizeEvent(QResizeEvent* event) override;
	void closeEvent(QCloseEvent *event) override;
};