#pragma once
#include "Page.h"
#include "AUTOSARDictionaryModel.h"
#include "AUTOSARDictionaryDelegate.h"


class AtomicComponentsPage:public SimplePage {
public:
	AtomicComponentsPage(QWidget* parent=nullptr);
private:
	QAbstractItemModel* dataModel;
	HighLightProxyModel* proxy;
private slots:
	void slotOnLineEditChanged(const QString &text);

};