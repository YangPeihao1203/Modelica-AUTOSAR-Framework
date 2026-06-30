#include "navmodel.h"

NavModel::NavModel(QObject *parent)
	: QAbstractItemModel(parent)
{
	// 初始化导航项
	navItems << "Item 1" << "Item 2" << "Item 3" << "Item 4";
}

int NavModel::rowCount(const QModelIndex &parent) const
{
	if (!parent.isValid())
		return navItems.size();
	return 0;
}

int NavModel::columnCount(const QModelIndex &parent) const
{
	return 1; // 只有一列
}

QModelIndex NavModel::index(int row, int column, const QModelIndex &parent) const
{
	if (!hasIndex(row, column, parent))
		return QModelIndex();

	return createIndex(row, column);
}

QModelIndex NavModel::parent(const QModelIndex &index) const
{
	return QModelIndex();
}

QVariant NavModel::data(const QModelIndex &index, int role) const
{
	if (!index.isValid())
		return QVariant();

	if (role == Qt::DisplayRole)
		return navItems.at(index.row());

	return QVariant();
}

QStringList NavModel::getNavItems() const
{
	return navItems;
}