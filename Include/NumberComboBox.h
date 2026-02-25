////////////////////////////////////////////////////////////////////////////////
#pragma once
#include "Stable.h"

////////////////////////////////////////////////////////////////////////////////
class IntComboBox : public QComboBox
{
	Q_OBJECT

public:
	explicit IntComboBox(QWidget* parent = nullptr);

	void setRange(int minimum, int maximum)
	{
		this->minimum = minimum;
		this->maximum = maximum;
	}

	int  value() const { return lastGood; }
	void setValue(int value);

	void onEditingFinished();
	void onTextEdited(const QString& text);

signals:
	void valueChanged(int value);

private:
	int minimum;
	int maximum;
	int lastGood;
};

////////////////////////////////////////////////////////////////////////////////
class RealComboBox : public QComboBox
{
	Q_OBJECT

public:
	explicit RealComboBox(QWidget* parent = nullptr);

	void setRange(qreal minimum, qreal maximum, int decimals = 2)
	{
		this->minimum  = minimum;
		this->maximum  = maximum;
		this->decimals = decimals;
	}

	qreal value() const { return lastGood; }
	void  setValue(qreal value);
	void  onEditingFinished();
	void  onTextEdited(const QString& text);

signals:
	void valueChanged(qreal value);

private:
	qreal minimum;
	qreal maximum;
	int   decimals;
	qreal lastGood;
};
