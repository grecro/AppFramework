////////////////////////////////////////////////////////////////////////////////
#pragma once
#include "Stable.h"

////////////////////////////////////////////////////////////////////////////////
namespace FileDialog
{
	QString     save(QWidget*             parent         = nullptr,
	                 const QString&       filter         = QString(),
	                 const QString&       startingFile   = QString(),
	                 QFileDialog::Options options        = QFileDialog::Options(),
	                 QString*             selectedFilter = nullptr);

	QString     open(QWidget*             parent       = nullptr,
	                 const QString&       filter       = QString(),
	                 const QString&       startingFile = QString(),
	                 QFileDialog::Options options      = QFileDialog::Options());

	QStringList openMultiple(QWidget*             parent       = nullptr,
	                         const QString&       filter       = QString(),
	                         const QString&       startingFile = QString(),
	                         QFileDialog::Options options      = QFileDialog::Options());

	QString     directory(QWidget*             parent      = nullptr,
	                      const QString&       startingDir = QString(),
	                      QFileDialog::Options options     = QFileDialog::ShowDirsOnly);
}
