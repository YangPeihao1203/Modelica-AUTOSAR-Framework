#pragma once
#include <QVariant>

enum CellType {
	TextType,
	ComboBoxType,
	NotEditableTextType // 例如，对于不可编辑的文本
};

struct TableCellData {
	CellType type;
	QVariant value;
	QStringList comboBoxOptions; // 仅用于下拉菜单类型的单元格
};

struct TableDataRow {
	QList<TableCellData> cells;
};