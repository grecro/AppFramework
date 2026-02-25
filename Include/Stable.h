////////////////////////////////////////////////////////////////////////////////
#pragma clang system_header
#pragma once

////////////////////////////////////////////////////////////////////////////////
#include <QApplication>
#include <QBitArray>
#include <QButtonGroup>
#include <QColumnView>
#include <QComboBox>
#include <QDateTime>
#include <QDir>
#include <QDomDocument>
#include <QDoubleValidator>
#include <QDrag>
#include <QDragEnterEvent>
#include <QDragMoveEvent>
#include <QElapsedTimer>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFileSystemModel>
#include <QFontComboBox>
#include <QFontDatabase>
#include <QFontDialog>
#include <QFormLayout>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QGroupBox>
#include <QHash>
#include <QHeaderView>
#include <QIconEngine>
#include <QInputDialog>
#include <QIntValidator>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QListView>
#include <QMainWindow>
#include <QMap>
#include <QMenuBar>
#include <QMessageBox>
#include <QMimeData>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPointer>
#include <QProcess>
#include <QProxyStyle>
#include <QPushButton>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSaveFile>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QShortcut>
#include <QSortFilterProxyModel>
#include <QSplitter>
#include <QStack>
#include <QStandardItemModel>
#include <QStaticText>
#include <QStyleFactory>
#include <QStylePainter>
#include <QStyledItemDelegate>
#include <QSvgRenderer>
#include <QSyntaxHighlighter>
#include <QTableView>
#include <QTemporaryFile>
#include <QTextBoundaryFinder>
#include <QTextCharFormat>
#include <QTextDocumentFragment>
#include <QTextEdit>
#include <QTextLayout>
#include <QTextOption>
#include <QTextStream>
#include <QThread>
#include <QTimer>
#include <QToolButton>
#include <QTreeView>
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QTreeWidgetItemIterator>
#include <QUndoStack>
#include <QVBoxLayout>
#include <QVariant>
#include <QVector>
#include <QWidgetAction>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>

////////////////////////////////////////////////////////////////////////////////
#include <spdlog/fmt/fmt.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/qt_sinks.h>
#include <spdlog/spdlog.h>

template <>
struct fmt::formatter<QString> : fmt::formatter<std::string_view>
{
	template <typename FormatContext>
	auto format(const QString& qstr, FormatContext& ctx) const
	{
		QByteArray utf8 = qstr.toUtf8(); // must own the data
		return fmt::formatter<std::string_view>::format(std::string_view(utf8.constData(), utf8.size()), ctx);
	}
};

////////////////////////////////////////////////////////////////////////////////
#include <doctest/doctest.h>

// redefine private/protected to public so tests can access members
#ifndef TEST_BUILD
	#define TEST_BUILD 0
#endif
#if TEST_BUILD
	#define private   public
	#define protected public
#endif

// conversions to doctest can print various Qt types
inline std::ostream& operator<<(std::ostream& out, const QColor& value)
{
	out << QString("QColor(%1)").arg(value.name()).toStdString().c_str();
	return out;
}

inline std::ostream& operator<<(std::ostream& out, const QString& value)
{
	out << '"' << value.toStdString().c_str() << '"';
	return out;
}

////////////////////////////////////////////////////////////////////////////////
#define SINGLETON(a)                     \
                                         \
private:                                 \
	static a** getSingletonPointer()     \
	{                                    \
		static a* instance = nullptr;    \
		return &instance;                \
	}                                    \
                                         \
public:                                  \
	static a* get(void)                  \
	{                                    \
		a** ptr = getSingletonPointer(); \
		if (*ptr == NULL)                \
		{                                \
			*ptr = new (a)();            \
		}                                \
		return *ptr;                     \
	}                                    \
	static void destroy()                \
	{                                    \
		a** ptr = getSingletonPointer(); \
		delete *ptr;                     \
		*ptr = nullptr;                  \
	}
