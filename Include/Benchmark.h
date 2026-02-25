////////////////////////////////////////////////////////////////////////////////
#pragma once
#include "Stable.h"

////////////////////////////////////////////////////////////////////////////////
class BenchmarkReporter : public QObject
{
	Q_OBJECT

public:
	explicit BenchmarkReporter(QObject* parent = nullptr);
	~BenchmarkReporter() override = default;

	static BenchmarkReporter& instance();

	void                      reportTime(const char* name, std::int64_t nanoseconds);
	void                      reportCount(const char* name);
	void                      onTimer();

private:
	QTimer*                                                       timer;
	std::unordered_map<const char*, std::pair<std::int64_t, int>> times;
	std::unordered_map<const char*, int>                          counts;
};

////////////////////////////////////////////////////////////////////////////////
class BenchmarkTime
{
public:
	explicit BenchmarkTime(const char* name);
	~BenchmarkTime();

private:
	const char*                           name;
	std::chrono::steady_clock::time_point start;
};

////////////////////////////////////////////////////////////////////////////////
class BenchmarkCalls
{
public:
	explicit BenchmarkCalls(const char* name);
};
