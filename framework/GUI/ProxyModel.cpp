#include"ProxyModel.h"
#include <QDebug>
#include <QStack>


HighLightProxyModel::HighLightProxyModel(QColor color, QObject * parent) :
	QSortFilterProxyModel(parent)
{
	this->color = color;
}

QVariant HighLightProxyModel::data(const QModelIndex & proxyIndex, int role) const
{


	return QSortFilterProxyModel::data(proxyIndex, role);

}

HighLightProxyTreeModel::HighLightProxyTreeModel(QColor color, QObject * parent)
{
	this->color = color;
}

QVariant HighLightProxyTreeModel::data(const QModelIndex & proxyIndex, int role) const
{
	/*
	if (role == Qt::ForegroundRole) {
		QRegExp filterRegExp = this->filterRegExp();
		QModelIndex sourceIndex = mapToSource(proxyIndex);

		// 递归检查子节点
		QStack<QModelIndex> stack;
		stack.push(sourceIndex);

		while (!stack.isEmpty()) {
			QModelIndex currentIndex = stack.pop();
			QVariant currentData = sourceModel()->data(currentIndex);

			qDebug() << "Source Data at" << currentIndex << ":" << currentData;

			if (currentData.isValid() && currentData.type() == QVariant::String && filterRegExp.indexIn(currentData.toString()) != -1) {
				return this->color;
			}

			for (int row = 0; row < sourceModel()->rowCount(currentIndex); ++row) {
				QModelIndex childIndex = sourceModel()->index(row, proxyIndex.column(), currentIndex);
				stack.push(childIndex);
			}
		}
	}
	*/

	return QSortFilterProxyModel::data(proxyIndex, role);
}

bool HighLightProxyTreeModel::filterAcceptsRow(int row, const QModelIndex &parent) const {
	bool filter = QSortFilterProxyModel::filterAcceptsRow(row, parent);

	if (filter) {
		return true;
	}
	else {
		// 如果此节点不允许显示，则需要判断此节点下的所有列是否有满足过滤条件的，若有，则需要显示此节点。
		QModelIndex sourceIndex = sourceModel()->index(row, 0, parent);
		

		// 在每一列上都检查过滤条件
		for (int col = 0; col < sourceModel()->columnCount(sourceIndex); ++col) {
			QModelIndex sourceColumnIndex = sourceModel()->index(row, col, parent);
			QVariant sourceData = sourceModel()->data(sourceColumnIndex);

			if (col == 1 && !filterRegExp().pattern().isEmpty()) {
				// 如果是第二列，并且有过滤条件，确保保留原始数据
				if (filterRegExp().indexIn(sourceData.toString()) != -1) {
					return true;
				}
			}
			else {
				// 在其他列上都检查过滤条件
				if (sourceData.isValid() && sourceData.type() == QVariant::String &&
					filterRegExp().indexIn(sourceData.toString()) != -1) {
					return true;
				}
			}
		}

		// 递归检查子节点
		for (int i = 0; i < sourceModel()->rowCount(sourceIndex); i++) {
			if (filterAcceptsRow(i, sourceIndex)) {
				return true;
			}
		}
	}

	return false;
}