////////////////////////////////////////////////////////////////////////////////
#pragma once
#include "Stable.h"

class AppSettingsDialog;

////////////////////////////////////////////////////////////////////////////////
class MainWindow : public QMainWindow
{
	Q_OBJECT
	SINGLETON(MainWindow)

public:
	explicit MainWindow();
	~MainWindow() final;

	void setProjectModified(bool modified = true);

private:
	void closeEvent(QCloseEvent* event) override;
	void setupActions();
	void updateTitle();
	bool confirmSaveChanges();
	void setCurrentFilepath(const QString& filepath);
	void saveSettings();
	void loadSettings();
	void menuFileNew();
	void menuFileOpen();
	void menuFileSave();
	void menuFileSaveAs();
	void menuFileRevert();
	void menuFileExport();

private:
	QString            currentFilepath;

	QSplitter*         splitterLog    = nullptr;
	AppSettingsDialog* settingsDialog = nullptr;
};
