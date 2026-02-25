////////////////////////////////////////////////////////////////////////////////
#include "PaneLog.h"
#include "NotifySink.h"

////////////////////////////////////////////////////////////////////////////////
PaneLog::PaneLog()
{
	setObjectName("paneLog");
	setWordWrapMode(QTextOption::WordWrap);
	setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
	setCornerWidget(nullptr);
	setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));

	const qreal charHeight = fontMetrics().lineSpacing();
	QTextOption options;
	options.setTabStopDistance(charHeight * 2);
	document()->setDefaultTextOption(options);

	auto logger = spdlog::qt_logger_mt("logger", this);
	auto notifySink = std::make_shared<NotifySink>(this);
	logger->sinks().push_back(notifySink);
	connect(notifySink.get(), &NotifySink::notify, this, &PaneLog::showForError);
	spdlog::set_default_logger(logger);
	spdlog::set_level(spdlog::level::debug);
	spdlog::set_pattern("%H:%M:%S [%7l] %v");

	scroll(0, 99999);
}

////////////////////////////////////////////////////////////////////////////////
void PaneLog::showForError()
{
	if (!isVisible())
	{
		show();
		emit(visibilityChanged(true));
	}
}
