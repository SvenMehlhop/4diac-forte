#pragma once

#include <chrono>
#include <string>
#include <array>
#include <mutex>
#include <vector>
#include <unordered_map>

struct TimeInstrument
{
	struct Algorithm
	{
		std::string name;
		std::vector<std::pair<std::chrono::steady_clock::time_point, std::chrono::steady_clock::time_point>> timePoints;
	};

	enum Direction
	{
		IN,
		OUT
	};
	struct Entry
	{
		std::chrono::steady_clock::time_point timestamp;
		size_t eventID;
		Direction direction;
	};

	void track_event(size_t eventId, Direction dir);
	void track_Alg(std::string alg, std::chrono::steady_clock::time_point start, std::chrono::steady_clock::time_point stop);

private:
	TimeInstrument(std::string n) : name(n) {}
	friend class TimeMeasurementManager;

	constexpr static const unsigned MEASUREMENT_COUNT = 1000000;

	int index = 0;
	std::array<Entry, MEASUREMENT_COUNT> recordedEvents;
	std::string name;
	std::unordered_map<std::string, Algorithm> algorithms;
};

struct TimeMeasurementManager
{
	static TimeInstrument *getTimeInstrument(const std::string &name)
	{
		auto &inst = getInstance();
		std::lock_guard<std::mutex> modify(inst.access_mutex);
		auto ret = new TimeInstrument(name);
		inst.instruments.push_back(ret);
		return ret;
	}
	static TimeMeasurementManager &getInstance()
	{
		if (!instance)
			instance = new TimeMeasurementManager();
		return *instance;
	}
	// TimeMeasurementManager::saveAll("/foo/bar");
	static void saveAll(const std::string &folder) { getInstance().save(folder); }

private:
	void save(const std::string &);
	std::mutex access_mutex;
	static TimeMeasurementManager *instance;
	std::vector<TimeInstrument *> instruments;
	std::chrono::steady_clock::time_point startSteady;

	TimeMeasurementManager();
};
