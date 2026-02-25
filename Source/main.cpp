////////////////////////////////////////////////////////////////////////////////
#ifdef TEST_BUILD
	#define DOCTEST_CONFIG_IMPLEMENT
	#include <doctest/doctest.h>
#endif
#include "AppSettings.h"
#include "MainWindow.h"
#include "Resource.h"

////////////////////////////////////////////////////////////////////////////////
namespace
{
	void messageEater(QtMsgType type, const QMessageLogContext& context, const QString& msg)
	{
		spdlog::level::level_enum level = spdlog::level::off;
		switch (type)
		{
#ifndef NDEBUG
		case QtDebugMsg:
			level = spdlog::level::debug;
			break;
		case QtInfoMsg:
			level = spdlog::level::info;
			break;
		case QtWarningMsg:
			level = spdlog::level::warn;
			break;
#endif
		case QtCriticalMsg:
		case QtFatalMsg:
			level = spdlog::level::err;
			break;
		default:
			return;
			break;
		};

		spdlog::log(level, "{}", msg);
		if (context.function != nullptr)
		{
			spdlog::log(level, "\tin function: {}", context.function);
		}
		if (context.file != nullptr)
		{
			spdlog::log(level, "\tin file: {} (line {})", context.file, context.line);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
int main(int argc, char* argv[])
{
	QCoreApplication::setOrganizationName("AppFrameworkOrg");
	QCoreApplication::setOrganizationDomain("appframeworkorg.com");
	QCoreApplication::setApplicationName("AppFramework");
	QCoreApplication::setApplicationVersion("1.0.0");

	qInstallMessageHandler(messageEater);

	QApplication app(argc, argv);

#if TEST_BUILD

	doctest::Context context;
	context.applyCommandLine(argc, argv);
	context.setOption("no-intro", true);
	context.setOption("no-version", true);
	context.setOption("no-path-filenames", 1);
	return context.run();

#else

	app.setStyleSheet(Resource::stylesheet());

	AppSettings::get()->load();
	MainWindow::get()->show();

	auto result = QCoreApplication::exec();

	AppSettings::get()->save();

	return result;

#endif
}
