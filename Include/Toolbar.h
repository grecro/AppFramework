////////////////////////////////////////////////////////////////////////////////
#pragma once
#include "Stable.h"

////////////////////////////////////////////////////////////////////////////////
class Toolbar : public QWidget
{
	Q_OBJECT

public:
	explicit Toolbar(QWidget* parent = nullptr);

	QButtonGroup* startGroup(bool checkable = false, bool exclusive = false);
	void          endGroup();

	void          addStretch(int stretch = 1);

	QToolButton*  makeButton(const QString& icon, const QString& tooltip, const QKeySequence& shortcut = {});

private:
	QHBoxLayout*  layout         = nullptr;
	QButtonGroup* currentGroup   = nullptr;
	bool          checkableGroup = false;
	bool          nextSpace      = false;
};
