////////////////////////////////////////////////////////////////////////////////
#include "NumberComboBox.h"

////////////////////////////////////////////////////////////////////////////////
IntComboBox::IntComboBox(QWidget* parent) :
	QComboBox(parent),
	minimum(std::numeric_limits<int>::lowest()),
	maximum(std::numeric_limits<int>::max()),
	lastGood(0)
{
	setEditable(true);

	connect(lineEdit(), &QLineEdit::editingFinished, this, &IntComboBox::onEditingFinished);
	connect(this, &QComboBox::currentTextChanged, this, &IntComboBox::onTextEdited);
}

////////////////////////////////////////////////////////////////////////////////
void IntComboBox::setValue(int value)
{
	lastGood = value;
	onEditingFinished();
}

////////////////////////////////////////////////////////////////////////////////
void IntComboBox::onTextEdited(const QString& text)
{
	bool ok = false;
	int val = text.toInt(&ok);
	if (!ok)
	{
		return;
	}

	val = std::clamp(val, minimum, maximum);
	if (val != lastGood)
	{
		lastGood = val;
		emit valueChanged(lastGood);
	}
}

////////////////////////////////////////////////////////////////////////////////
void IntComboBox::onEditingFinished()
{
	setCurrentText(QString::number(lastGood));
}

////////////////////////////////////////////////////////////////////////////////
RealComboBox::RealComboBox(QWidget* parent) :
	QComboBox(parent),
	minimum(std::numeric_limits<int>::lowest()),
	maximum(std::numeric_limits<int>::max()),
	decimals(2),
	lastGood(0)
{
	setEditable(true);

	connect(lineEdit(), &QLineEdit::editingFinished, this, &RealComboBox::onEditingFinished);
	connect(this, &QComboBox::currentTextChanged, this, &RealComboBox::onTextEdited);
}

////////////////////////////////////////////////////////////////////////////////
void RealComboBox::setValue(qreal value)
{
	lastGood = value;
	onEditingFinished();
}

////////////////////////////////////////////////////////////////////////////////
void RealComboBox::onTextEdited(const QString& text)
{
	bool ok = false;
	qreal val = text.toDouble(&ok);
	if (!ok)
	{
		return;
	}

	val = std::clamp(val, minimum, maximum);
	if (val != lastGood)
	{
		lastGood = val;
		emit valueChanged(lastGood);
	}
}

////////////////////////////////////////////////////////////////////////////////
void RealComboBox::onEditingFinished()
{
	setCurrentText(QString::number(lastGood, 'f', decimals));
}

////////////////////////////////////////////////////////////////////////////////
TEST_CASE("IntComboBox clamps values within range")
{
	IntComboBox combo;
	combo.setRange(0, 10);

	combo.onTextEdited("5");
	CHECK(combo.value() == 5);

	combo.onTextEdited("-3");
	CHECK(combo.value() == 0);

	combo.onTextEdited("42");
	CHECK(combo.value() == 10);
}

////////////////////////////////////////////////////////////////////////////////
TEST_CASE("IntComboBox ignores invalid input and preserves last good value")
{
	IntComboBox combo;
	combo.setRange(-10, 10);

	combo.onTextEdited("3");
	CHECK(combo.value() == 3);

	combo.onTextEdited("not-a-number");
	CHECK(combo.value() == 3);
}

////////////////////////////////////////////////////////////////////////////////
TEST_CASE("IntComboBox formatting on editing finished reflects last good value")
{
	IntComboBox combo;
	combo.setRange(0, 100);

	combo.onTextEdited("25");
	combo.onEditingFinished();
	CHECK(combo.currentText() == "25");
}

////////////////////////////////////////////////////////////////////////////////
TEST_CASE("RealComboBox clamps values within range")
{
	RealComboBox combo;
	combo.setRange(0.0, 10.0, 2);

	combo.onTextEdited("3.5");
	CHECK(doctest::Approx(combo.value()) == 3.5);

	combo.onTextEdited("-1.0");
	CHECK(doctest::Approx(combo.value()) == 0.0);

	combo.onTextEdited("42.0");
	CHECK(doctest::Approx(combo.value()) == 10.0);
}

////////////////////////////////////////////////////////////////////////////////
TEST_CASE("RealComboBox formatting respects decimals on editing finished")
{
	RealComboBox combo;
	combo.setRange(0.0, 10.0, 3);

	combo.onTextEdited("1.23444");
	combo.onEditingFinished();
	CHECK(combo.currentText() == "1.234");
}
