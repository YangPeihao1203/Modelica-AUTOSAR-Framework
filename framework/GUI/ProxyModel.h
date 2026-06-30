#pragma once
#include <QSortFilterProxyModel>
#include <QColor> 
class HighLightProxyModel :public QSortFilterProxyModel {

public:
	HighLightProxyModel(QColor color,QObject *parent = nullptr);

	virtual QVariant
		data(const QModelIndex &proxyIndex, int role = Qt::DisplayRole) const override;

private:
	QColor color;
};


class HighLightProxyTreeModel :public QSortFilterProxyModel {
	Q_OBJECT
public:
	HighLightProxyTreeModel(QColor color, QObject *parent = nullptr);

	virtual QVariant
		data(const QModelIndex &proxyIndex, int role = Qt::DisplayRole) const override;
	bool filterAcceptsRow(int row, const QModelIndex &parent) const;

private:
	QColor color;
};