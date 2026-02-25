////////////////////////////////////////////////////////////////////////////////
#include "MainWindow.h"
#include "OpenSave.h"
#include "PaneLog.h"
#include "PaneMain.h"

////////////////////////////////////////////////////////////////////////////////
MainWindow::MainWindow()
{
	resize(1000, 800);
	setDocumentMode(false);
	setUnifiedTitleAndToolBarOnMac(true);

	splitterLog = new QSplitter(Qt::Vertical, this);
	splitterLog->setObjectName("splitterLog");
	splitterLog->setHandleWidth(4);
	splitterLog->addWidget(PaneMain::get());
	splitterLog->addWidget(PaneLog::get());
	splitterLog->setChildrenCollapsible(false);
	splitterLog->setCollapsible(0, false);
	splitterLog->setCollapsible(1, false);

	setCentralWidget(splitterLog);

	splitterLog->setSizes(QList<int>() << 700 << 150);

	PaneLog::get()->hide();
	spdlog::info("Startup...");

	loadSettings();
	showNormal();

	setupActions();
	menuFileNew();
}

////////////////////////////////////////////////////////////////////////////////
MainWindow::~MainWindow()
{
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::loadSettings()
{
	QSettings settings;
	restoreGeometry(settings.value("MainWindow/Geometry").toByteArray());
	restoreState(settings.value("MainWindow/State").toByteArray());
	splitterLog->restoreState(settings.value("LogSplitter/State").toByteArray());
	PaneLog::get()->setVisible(settings.value("LogVisible", false).toBool());
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::saveSettings()
{
	QSettings settings;
	settings.setValue("MainWindow/Geometry", saveGeometry());
	settings.setValue("MainWindow/State", saveState());
	settings.setValue("LogSplitter/State", splitterLog->saveState());
	settings.setValue("LogVisible", PaneLog::get()->isVisible());
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::setupActions()
{
	auto makeAction = [this](const QString& name, QMenu* menu, const QKeySequence& shortcut, auto callback) -> QAction*
	{
		auto* action = new QAction(name, this);

		if (!shortcut.isEmpty())
		{
			action->setShortcut(shortcut);
			action->setShortcutContext(Qt::WindowShortcut);
			action->setShortcutVisibleInContextMenu(true);
		}

		connect(action, &QAction::triggered, this, callback);

		if (menu != nullptr)
		{
			menu->addAction(action);
		}

		return action;
	};

	// file menu
	auto* fileMenu = menuBar()->addMenu("&File");
	makeAction("New", fileMenu, QKeySequence::New, &MainWindow::menuFileNew);
	makeAction("Open...", fileMenu, QKeySequence::Open, &MainWindow::menuFileOpen);
	makeAction("Save", fileMenu, QKeySequence::Save, &MainWindow::menuFileSave);
	makeAction("Save as...", fileMenu, QKeySequence::SaveAs, &MainWindow::menuFileSaveAs);
	fileMenu->addSeparator();
	makeAction("Exit", fileMenu, QKeySequence::Quit, &QMainWindow::close)->setMenuRole(QAction::QuitRole);
	addAction(makeAction("", nullptr, QKeySequence::Close, &QMainWindow::close));

	// view menu
	auto* viewMenu = menuBar()->addMenu("&View");
	auto logCode = [](bool checked)
	{
		PaneLog::get()->setVisible(checked);
	};
	auto* viewLogAction = makeAction("Show log", viewMenu, QKeySequence(Qt::CTRL | Qt::Key_QuoteLeft), logCode);
	viewLogAction->setCheckable(true);
	viewLogAction->setChecked(PaneLog::get()->isVisible());
	connect(PaneLog::get(), &PaneLog::visibilityChanged, viewLogAction, &QAction::setChecked);

	// help menu
	auto* helpMenu = menuBar()->addMenu("&Help");
	auto aboutCode = [this]()
	{
		QMessageBox::about(this, "AppFramework", "Copyright © 2025\nAll Rights Reserved");
	};
	auto aboutQtCode = [this]()
	{
		QMessageBox::aboutQt(this);
	};
	makeAction("About AppFramework", helpMenu, {}, aboutCode)->setMenuRole(QAction::AboutRole);
	makeAction("About Qt", helpMenu, {}, aboutQtCode)->setMenuRole(QAction::AboutQtRole);
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::setCurrentFilepath(const QString& filepath)
{
	currentFilepath = filepath;
	setProjectModified(false);
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::closeEvent(QCloseEvent* event)
{
	if (!confirmSaveChanges())
	{
		event->ignore();
		return;
	}

	saveSettings();
	QMainWindow::closeEvent(event);
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::setProjectModified(bool modified)
{
	setWindowModified(modified);
	updateTitle();
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::updateTitle()
{
	QString title = "Untitled";
	if (!currentFilepath.isEmpty())
	{
		title = QFileInfo(currentFilepath).completeBaseName();
	}
	if (isWindowModified())
	{
		title += "*";
	}
#ifndef Q_OS_MAC
	title = "AppFramework - " + title;
#endif
	setWindowTitle(title);
}

////////////////////////////////////////////////////////////////////////////////
bool MainWindow::confirmSaveChanges()
{
	if (!isWindowModified())
	{
		return true;
	}

	QMessageBox msgBox;
	msgBox.setText("The project has been modified.");
	msgBox.setInformativeText("Do you want to save your changes?");
	msgBox.setStandardButtons(QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
	msgBox.setDefaultButton(QMessageBox::Save);
	int result = msgBox.exec();
	switch (result)
	{
	case QMessageBox::Save:
		menuFileSave();
		return !currentFilepath.isEmpty();
	case QMessageBox::Discard:
		return true;
	case QMessageBox::Cancel:
	default:
		return false;
	}
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::menuFileNew()
{
	if (!confirmSaveChanges())
	{
		return;
	}

	// do new stuff

	setCurrentFilepath("");
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::menuFileOpen()
{
	if (!confirmSaveChanges())
	{
		return;
	}

	QString filepath = FileDialog::open(this, "AppFramework Projects (*.afw);;All Files (*.*)");
	if (filepath.isEmpty())
	{
		return;
	}

	// if load fails, return

	setCurrentFilepath(filepath);
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::menuFileSave()
{
	QString filepath = currentFilepath;
	if (filepath.isEmpty())
	{
		filepath = FileDialog::save(this, "AppFramework Projects (*.afw)", currentFilepath);
	}

	if (filepath.isEmpty())
	{
		return;
	}

	// if save fails, return

	setCurrentFilepath(filepath);
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::menuFileSaveAs()
{
	QString filepath = FileDialog::save(this, "AppFramework Projects (*.afw)", currentFilepath);
	if (filepath.isEmpty())
	{
		return;
	}

	// if save fails, return

	setCurrentFilepath(filepath);
}

////////////////////////////////////////////////////////////////////////////////
void MainWindow::menuFileRevert()
{
	if (currentFilepath.isEmpty())
	{
	    return;
	}

	if (QMessageBox::question(this, "Revert Project", "Are you sure you wish to revert to the saved file?\nThis will destroy any unsaved changes.") == QMessageBox::Yes)
	{
	    // load currentFilepath;
	}
}
