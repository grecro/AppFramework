////////////////////////////////////////////////////////////////////////////////
#include "PaneMain.h"
#include "Toolbar.h"

////////////////////////////////////////////////////////////////////////////////
PaneMain::PaneMain()
{
	setObjectName("PaneMain");

	auto* layout = new QVBoxLayout(this);
	layout->setContentsMargins(20, 0, 20, 20);
	layout->setSpacing(0);
	setLayout(layout);

	toolbar = new Toolbar(this);
	layout->addWidget(toolbar);
	layout->addStretch(1);

	setupToolbar();
}

////////////////////////////////////////////////////////////////////////////////
void PaneMain::setupToolbar()
{
	toolbar->startGroup(true, true);
	toolbar->makeButton("paragraph", "Paragraph");
	toolbar->makeButton("text-h-one", "Header 1");
	toolbar->makeButton("text-h-two", "Header 2");
	toolbar->makeButton("text-h-three", "Header 3");
	toolbar->endGroup();

	toolbar->startGroup(true, false);
	toolbar->makeButton("text-b-bold", "Bold", QKeySequence::Bold);
	toolbar->makeButton("text-italic", "Italic", QKeySequence::Italic);
	toolbar->makeButton("text-underline", "Underline", QKeySequence::Underline);
	toolbar->makeButton("text-strikethrough", "Strikethrough");
	toolbar->makeButton("text-superscript", "Superscript");
	toolbar->endGroup();

	toolbar->addStretch();
}
