#pragma once

#include <QDialog>

class DictionaryMediator : public QDialog
{
	Q_OBJECT

public:
	static DictionaryMediator& getInstance()
	{
		static DictionaryMediator instance;
		return instance;
	}

	void setAUTOSARDictionaryData(const QString& clickedText, const QString& ports_text, const QVector<QString> &HeaderLabels, const QVector<QVector<QString>> &AddElements);

	QString getClickedText() const;
	QString getPortsText() const;
	QVector<QString> getHeaderLabels() const;
	QVector<QVector<QString>> getAddElements() const;

signals:
	void autosarDictionaryDataChanged();

private:
	QString clickedText;
	QString ports_text;
	QVector<QString> HeaderLabels;
	QVector<QVector<QString>> AddElements;

	DictionaryMediator() {};
	DictionaryMediator(const DictionaryMediator&) = delete; //yph 这两行的delete可能是单例模式，不允许用户使用该方法构造该类的对象
	DictionaryMediator& operator=(const DictionaryMediator&) = delete;
};