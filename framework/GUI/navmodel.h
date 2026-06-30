
#include <QAbstractListModel>
#include <QStringList>

// navmodel.h
#include <QAbstractItemModel>
#include <QStringList>

class NavModel : public QAbstractItemModel
{
	Q_OBJECT

public:
	NavModel(QObject *parent = nullptr);

	int rowCount(const QModelIndex &parent = QModelIndex()) const override;
	int columnCount(const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex index(int row, int column, const QModelIndex &parent = QModelIndex()) const override;
	QModelIndex parent(const QModelIndex &index) const override;
	QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;

	QStringList getNavItems() const;

private:
	QList<QString> navItems;
};
