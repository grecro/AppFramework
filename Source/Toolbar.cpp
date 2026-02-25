////////////////////////////////////////////////////////////////////////////////
#include "Toolbar.h"
#include "Resource.h"

////////////////////////////////////////////////////////////////////////////////
Toolbar::Toolbar(QWidget* parent) :
	QWidget(parent)
{
	setAttribute(Qt::WA_StyledBackground, true);

	setContentsMargins(5, 0, 5, 0);

	layout = new QHBoxLayout(this);
	layout->setContentsMargins(0, 5, 0, 5);
	layout->setSpacing(0);
	setLayout(layout);

	auto* shadow = new QGraphicsDropShadowEffect(this);
	shadow->setBlurRadius(24);
	shadow->setOffset(0, 4);
	shadow->setColor(QColor(0, 0, 0, 64));
	setGraphicsEffect(shadow);
}

////////////////////////////////////////////////////////////////////////////////
QButtonGroup* Toolbar::startGroup(bool checkable, bool exclusive)
{
	checkableGroup = checkable;
	currentGroup = new QButtonGroup(this);
	currentGroup->setExclusive(exclusive);
	return currentGroup;
}

////////////////////////////////////////////////////////////////////////////////
void Toolbar::endGroup()
{
	if (currentGroup == nullptr)
	{
		return;
	}

	auto buttons = currentGroup->buttons();
	if (buttons.size() > 1)
	{
		for (auto* button : buttons)
		{
			button->setObjectName("middle");
		}
		buttons[0]->setObjectName("left");
		buttons.back()->setObjectName("right");
	}

	currentGroup = nullptr;
	nextSpace = true;
}

////////////////////////////////////////////////////////////////////////////////
QToolButton* Toolbar::makeButton(const QString& icon, const QString& tooltip, const QKeySequence& shortcut)
{
	if (nextSpace)
	{
		layout->addSpacing(10);
	}

	auto* button = new QToolButton(this);
	button->setObjectName("solo");
	if (!shortcut.isEmpty())
	{
		button->setToolTip(tooltip + "\n" + shortcut.toString());
	}
	else
	{
		button->setToolTip(tooltip);
	}
	button->setToolButtonStyle(Qt::ToolButtonIconOnly);
	button->setCheckable(currentGroup != nullptr && checkableGroup);
	button->setIcon(Resource::icon(icon));
	if (!shortcut.isEmpty())
	{
		button->setShortcut(shortcut);
	}
	layout->addWidget(button);

	if (currentGroup != nullptr)
	{
		currentGroup->addButton(button);
	}

	nextSpace = (currentGroup == nullptr);

	return button;
}

////////////////////////////////////////////////////////////////////////////////
void Toolbar::addStretch(int stretch)
{
	layout->addStretch(stretch);
}
