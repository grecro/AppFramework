////////////////////////////////////////////////////////////////////////////////
#pragma once
#include "Stable.h"

////////////////////////////////////////////////////////////////////////////////
class NotifySink : public QObject, public spdlog::sinks::base_sink<std::mutex>
{
	Q_OBJECT

public:
	explicit NotifySink(QObject* parent = nullptr) :
		QObject(parent)
	{
	}

signals:
	void notify();

protected:
	void sink_it_(const spdlog::details::log_msg& msg) override
	{
		if (msg.level > spdlog::level::info)
		{
			QMetaObject::invokeMethod(this, &NotifySink::notify, Qt::QueuedConnection);
		}
	}

	void flush_() override {}
};
