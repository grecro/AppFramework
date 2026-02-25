////////////////////////////////////////////////////////////////////////////////
#include "OpenSave.h"

////////////////////////////////////////////////////////////////////////////////
QString FileDialog::save(QWidget* parent,
                                     const QString& filter,
                                     const QString& startingFile,
                                     QFileDialog::Options options,
                                     QString* selectedFilter)
{
	QSettings settings;
	QString key = "FilterDirectories/" + filter;

	QString actualDir = startingFile;
	if (actualDir.isEmpty())
	{
		actualDir = settings.value(key).toString();
	}

	if (actualDir.isEmpty())
	{
#ifdef WIN32
		QSettings microsoftSettings(QSettings::UserScope, "Microsoft", "Windows");
		microsoftSettings.beginGroup("CurrentVersion/Explorer/Shell Folders");
		actualDir = microsoftSettings.value("Personal").toString();
#else
		actualDir = QDir::homePath();
#endif
	}

	QString filepath = QFileDialog::getSaveFileName(parent, QString(), actualDir, filter, selectedFilter, options);
	if (!filepath.isEmpty())
	{
		filepath.replace('\\', '/');
		settings.setValue(key, QFileInfo(filepath).absolutePath());
	}

	return filepath;
}

////////////////////////////////////////////////////////////////////////////////
QString FileDialog::open(QWidget* parent,
                                     const QString& filter,
                                     const QString& startingFile,
                                     QFileDialog::Options options)
{
	QSettings settings;
	QString key = "FilterDirectories/" + filter;

	QString actualDir = startingFile;
	if (actualDir.isEmpty())
	{
		actualDir = settings.value(key).toString();
	}
	else
	{
		actualDir = QFileInfo(actualDir).absolutePath();
	}

	if (actualDir.isEmpty())
	{
#ifdef WIN32
		QSettings microsoftSettings(QSettings::UserScope, "Microsoft", "Windows");
		microsoftSettings.beginGroup("CurrentVersion/Explorer/Shell Folders");
		actualDir = microsoftSettings.value("Personal").toString();
#else
		actualDir = QDir::homePath();
#endif
	}

	QString filepath = QFileDialog::getOpenFileName(parent, QString(), actualDir, filter, NULL, options);
	if (!filepath.isEmpty())
	{
		filepath.replace('\\', '/');
		settings.setValue(key, QFileInfo(filepath).absolutePath());
	}

	return filepath;
}

////////////////////////////////////////////////////////////////////////////////
QStringList FileDialog::openMultiple(QWidget* parent,
                                          const QString& filter,
                                          const QString& startingFile,
                                          QFileDialog::Options options)
{
	QSettings settings;
	QString key = "FilterDirectories/" + filter;

	QString actualDir = startingFile;
	if (actualDir.isEmpty())
	{
		actualDir = settings.value(key).toString();
	}
	else
	{
		actualDir = QFileInfo(actualDir).absolutePath();
	}

	if (actualDir.isEmpty())
	{
#ifdef WIN32
		QSettings microsoftSettings(QSettings::UserScope, "Microsoft", "Windows");
		microsoftSettings.beginGroup("CurrentVersion/Explorer/Shell Folders");
		actualDir = microsoftSettings.value("Personal").toString();
#else
		actualDir = QDir::homePath();
#endif
	}

	QStringList filepaths = QFileDialog::getOpenFileNames(parent, QString(), actualDir, filter, NULL, options);
	for (int i = 0; i < filepaths.size(); ++i)
	{
		filepaths[i].replace('\\', '/');
	}

	if (!filepaths.isEmpty())
	{
		settings.setValue(key, QFileInfo(filepaths[0]).absolutePath());
	}

	return filepaths;
}

////////////////////////////////////////////////////////////////////////////////
#ifdef WIN32_FOLDER_BROWSE
TCHAR g_szDir[MAX_PATH] = {NULL};
static int __stdcall BrowseCallbackProc(HWND hwnd, UINT uMsg, LPARAM /*lp*/, LPARAM /*pData*/)
{
	if (uMsg == BFFM_INITIALIZED)
	{
		SendMessage(hwnd, BFFM_SETSELECTION, TRUE, (LPARAM)g_szDir);
		Sleep(500);
		PostMessage(hwnd, BFFM_SETSELECTION, TRUE, (LPARAM)g_szDir);
	}
	return 0;
}
#endif

////////////////////////////////////////////////////////////////////////////////
QString FileDialog::directory(QWidget* parent,
                                  const QString& startingDir,
                                  QFileDialog::Options options)
{
	QString actualDir = startingDir;
	if (actualDir.isEmpty())
	{
#ifdef WIN32
		QSettings microsoftSettings(QSettings::UserScope, "Microsoft", "Windows");
		microsoftSettings.beginGroup("CurrentVersion/Explorer/Shell Folders");
		actualDir = microsoftSettings.value("Personal").toString();
#else
		actualDir = QDir::homePath();
#endif
	}

	QString dirpath;

#ifdef WIN32_FOLDER_BROWSE
	UNUSED(options);

	BROWSEINFO bi = {0};
	if (parent != NULL)
		bi.hwndOwner = parent->winId();
	bi.lpszTitle = TEXT("Select a folder");
	bi.ulFlags = BIF_NEWDIALOGSTYLE | BIF_BROWSEINCLUDEURLS | BIF_VALIDATE;
	bi.lpfn = BrowseCallbackProc;
	dirpath.replace('/', '\\');
	dirpath.toWCharArray(g_szDir);

	LPITEMIDLIST pidl = SHBrowseForFolder(&bi);
	if (pidl != 0)
	{
		TCHAR strPath[MAX_PATH];
		if (SHGetPathFromIDList(pidl, strPath))
			strReturn = QString::fromWCharArray(strPath, -1);

		IMalloc* iMalloc = 0;
		if (SUCCEEDED(SHGetMalloc(&iMalloc)))
		{
			iMalloc->Free(pidl);
			iMalloc->Release();
		}
	}
#else
	dirpath = QFileDialog::getExistingDirectory(parent, startingDir, actualDir, options);
#endif

	if (!dirpath.isEmpty())
	{
		dirpath.replace('\\', '/');
	}

	return dirpath;
}
