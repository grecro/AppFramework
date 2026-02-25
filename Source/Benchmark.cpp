////////////////////////////////////////////////////////////////////////////////
#if defined(TEST_BUILD)
#define private public
#define protected public
#endif

#include "Benchmark.h"

////////////////////////////////////////////////////////////////////////////////
BenchmarkReporter& BenchmarkReporter::instance()
{
	static BenchmarkReporter instance;
	return instance;
}

////////////////////////////////////////////////////////////////////////////////
BenchmarkReporter::BenchmarkReporter(QObject* parent) :
	QObject(parent)
{
	timer = new QTimer(this);
	timer->setSingleShot(true);
	timer->setInterval(5000);
	connect(timer, &QTimer::timeout, this, &BenchmarkReporter::onTimer);
}

////////////////////////////////////////////////////////////////////////////////
void BenchmarkReporter::onTimer()
{
	if (!times.empty())
	{
		for (auto iter = times.cbegin(); iter != times.cend(); ++iter)
		{
			double avgMs = double(iter->second.first) / double(iter->second.second) / 1e6;
			spdlog::debug("{}: {:.3f}ms ({} samples)", iter->first, avgMs, iter->second.second);
		}
		times.clear();
	}

	if (!counts.empty())
	{
		for (auto iter = counts.cbegin(); iter != counts.cend(); ++iter)
		{
			spdlog::debug("{}: {}", iter->first, iter->second);
		}
		counts.clear();
	}
}

////////////////////////////////////////////////////////////////////////////////
void BenchmarkReporter::reportTime(const char* name, std::int64_t nanoseconds)
{
	auto& entry = times[name];
	entry.first += nanoseconds;
	++entry.second;

	if (!timer->isActive())
	{
		timer->start();
	}
}

////////////////////////////////////////////////////////////////////////////////
void BenchmarkReporter::reportCount(const char* name)
{
	counts[name]++;
	if (!timer->isActive())
	{
		timer->start();
	}
}

////////////////////////////////////////////////////////////////////////////////
BenchmarkTime::BenchmarkTime(const char* name) :
	name(name),
	start(std::chrono::steady_clock::now())
{
}

////////////////////////////////////////////////////////////////////////////////
BenchmarkTime::~BenchmarkTime()
{
	auto end = std::chrono::steady_clock::now();
	auto nano = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
	BenchmarkReporter::instance().reportTime(name, nano);
}

////////////////////////////////////////////////////////////////////////////////
BenchmarkCalls::BenchmarkCalls(const char* name)
{
	BenchmarkReporter::instance().reportCount(name);
}

////////////////////////////////////////////////////////////////////////////////
TEST_CASE("BenchmarkReporter - Singleton")
{
	BenchmarkReporter& instance1 = BenchmarkReporter::instance();
	BenchmarkReporter& instance2 = BenchmarkReporter::instance();

	CHECK(&instance1 == &instance2);
	(void)instance1; // Suppress unused warning
	(void)instance2; // Suppress unused warning
}

TEST_CASE("BenchmarkReporter - Report Time")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.times.clear();
	reporter.counts.clear();
	reporter.timer->stop();

	const char* testName = "TestOperation";
	reporter.reportTime(testName, 1000000); // 1ms

	CHECK(reporter.times.size() == 1);
	CHECK(reporter.times[testName].first == 1000000);
	CHECK(reporter.times[testName].second == 1);
	CHECK(reporter.timer->isActive());

	// Report again - should accumulate
	reporter.reportTime(testName, 2000000); // 2ms
	CHECK(reporter.times[testName].first == 3000000);
	CHECK(reporter.times[testName].second == 2);
}

TEST_CASE("BenchmarkReporter - Report Count")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.times.clear();
	reporter.counts.clear();
	reporter.timer->stop();

	const char* testName = "TestFunction";
	reporter.reportCount(testName);

	CHECK(reporter.counts.size() == 1);
	CHECK(reporter.counts[testName] == 1);
	CHECK(reporter.timer->isActive());

	// Report again - should increment
	reporter.reportCount(testName);
	CHECK(reporter.counts[testName] == 2);

	// Different name
	const char* otherName = "OtherFunction";
	reporter.reportCount(otherName);
	CHECK(reporter.counts.size() == 2);
	CHECK(reporter.counts[otherName] == 1);
}

TEST_CASE("BenchmarkReporter - Timer Clear")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.times.clear();
	reporter.counts.clear();

	const char* timeName = "TimedOp";
	const char* countName = "CountedOp";

	reporter.reportTime(timeName, 5000000);
	reporter.reportCount(countName);

	CHECK(reporter.times.size() == 1);
	CHECK(reporter.counts.size() == 1);

	// Trigger timer manually (normally would be called after 5s delay)
	reporter.onTimer();

	// Should clear both maps after reporting
	CHECK(reporter.times.empty());
	CHECK(reporter.counts.empty());
}

TEST_CASE("BenchmarkReporter - Multiple Operations")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.times.clear();
	reporter.counts.clear();
	reporter.timer->stop();

	const char* op1 = "Operation1";
	const char* op2 = "Operation2";
	const char* op3 = "Operation3";

	// Mix of time and count reporting
	reporter.reportTime(op1, 1000000);
	reporter.reportTime(op2, 2000000);
	reporter.reportCount(op3);
	reporter.reportTime(op1, 1000000); // Accumulate

	CHECK(reporter.times.size() == 2);
	CHECK(reporter.counts.size() == 1);
	CHECK(reporter.times[op1].first == 2000000);
	CHECK(reporter.times[op1].second == 2);
	CHECK(reporter.counts[op3] == 1);
}

TEST_CASE("BenchmarkTime - Basic Timing")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.times.clear();
	reporter.timer->stop();

	const char* testName = "TimedBlock";

	{
		BenchmarkTime timer(testName);
		// Simulate some work
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	} // Destructor reports time

	CHECK(reporter.times.size() == 1);
	CHECK(reporter.times[testName].second == 1);
	// Should be at least 10ms (10,000,000 nanoseconds)
	CHECK(reporter.times[testName].first >= 10000000);
}

TEST_CASE("BenchmarkTime - Multiple Measurements")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.times.clear();
	reporter.timer->stop();

	const char* testName = "RepeatedOp";

	for (int i = 0; i < 3; ++i)
	{
		BenchmarkTime timer(testName);
		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}

	CHECK(reporter.times[testName].second == 3);
	// Should have accumulated time from all 3 iterations
	CHECK(reporter.times[testName].first >= 3000000);
}

TEST_CASE("BenchmarkCalls - Basic Count")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.counts.clear();
	reporter.timer->stop();

	const char* testName = "FunctionCall";

	BenchmarkCalls call(testName);

	CHECK(reporter.counts.size() == 1);
	CHECK(reporter.counts[testName] == 1);
	CHECK(reporter.timer->isActive());
}

TEST_CASE("BenchmarkCalls - Multiple Calls")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.counts.clear();
	reporter.timer->stop();

	const char* testName = "RepeatedCall";

	for (int i = 0; i < 5; ++i)
	{
		BenchmarkCalls call(testName);
	}

	CHECK(reporter.counts[testName] == 5);
}

TEST_CASE("BenchmarkTime - Nested Timing")
{
	auto& reporter = BenchmarkReporter::instance();
	reporter.times.clear();
	reporter.timer->stop();

	const char* outerName = "OuterOp";
	const char* innerName = "InnerOp";

	{
		BenchmarkTime outer(outerName);
		std::this_thread::sleep_for(std::chrono::milliseconds(5));
		{
			BenchmarkTime inner(innerName);
			std::this_thread::sleep_for(std::chrono::milliseconds(2));
		}
	}

	CHECK(reporter.times.size() == 2);
	CHECK(reporter.times[outerName].second == 1);
	CHECK(reporter.times[innerName].second == 1);
	// Outer should include inner's time
	CHECK(reporter.times[outerName].first > reporter.times[innerName].first);
}
