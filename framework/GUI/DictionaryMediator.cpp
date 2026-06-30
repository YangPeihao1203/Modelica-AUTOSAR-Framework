#include "DictionaryMediator.h"

void DictionaryMediator::setAUTOSARDictionaryData(const QString& clickedText, const QString& ports_text, const QVector<QString> &HeaderLabels, const QVector<QVector<QString>> &AddElements)
{
	this->clickedText = clickedText;
	this->ports_text = ports_text;
	this->HeaderLabels = HeaderLabels;
	this->AddElements = AddElements;
}

QString DictionaryMediator::getClickedText() const
{
	return clickedText;
}

QString DictionaryMediator::getPortsText() const
{
	return ports_text;
}

QVector<QString> DictionaryMediator::getHeaderLabels() const
{
	return HeaderLabels;
}

QVector<QVector<QString>> DictionaryMediator::getAddElements() const
{
	return AddElements;
}