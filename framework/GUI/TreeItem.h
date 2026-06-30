#pragma once
#include <QVector>
#include<QVariant>
enum ItemType {
	SignalsType,
	SignalPrototypeType,
	StatesType,
	StatePrototypeType,
	RootType,
	ModelParameterArgumentsType,
	ModelParametersType,
	ModelParameterArgumentPrototpeType,
	ModelParameterPrototypeType,
	DataStoresType,
	DataStorePrototypeItem,
	FunctionCallersType
};



class TreeItem {
public:
	explicit TreeItem(const QVector<QVariant> &data, TreeItem *parentItem = nullptr);
	// other member functions...

	~TreeItem() {
		qDeleteAll(childItems);
	}

	void appendChild(TreeItem *child) {
		childItems.append(child);
	}

	TreeItem *child(int row) {
		return childItems.value(row);
	}

	int childCount() const {
		return childItems.count();
	}

	int columnCount() const {
		return itemData.count();
	}

	QVariant data(int column) const {
		return itemData.value(column);
	}

	int row() const {
		if (parent)
			return parent->childItems.indexOf(const_cast<TreeItem*>(this));
		return 0;
	}

	TreeItem *parentItem() {
		return parent;
	}

	ItemType getItemType() {
		return itemType;
	}
	void setItemType(ItemType itemType) {
		this->itemType = itemType;
	}
	void setData(int column, const QVariant &value) {
		if (column >= 0 && column < itemData.size()) {
			itemData[column] = value;
		}
	}
	QVariant icon() const {
		return itemIcon;
	}

	void setIcon(const QVariant &icon) {
		QIcon iconImage(icon.toString());
		itemIcon = iconImage;
	}
	void removeChild(TreeItem *child) {
		int index = childItems.indexOf(child);
		if (index != -1) {
			// 删除子TreeItem
			delete childItems.takeAt(index); //TODO 确定一下好不好用
		}
	}

private:
	QVector<TreeItem*> childItems;
	QVector<QVariant> itemData;
	QVariant itemIcon;
	TreeItem *parent;
	ItemType itemType;
};