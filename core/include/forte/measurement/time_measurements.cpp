#include "time_measurements.h"
#include "util/devlog.h"
#include <fstream>
#include <iostream>
#include <filesystem>

using namespace std;
using namespace std::chrono;

TimeMeasurementManager::TimeMeasurementManager() :
	startSteady(steady_clock::now())
{
}

void TimeMeasurementManager::save(const string &folder) {
	time_t rawtime;
	struct tm * timeinfo;
	std::lock_guard<std::mutex> modify(access_mutex);

	time(&rawtime);
	timeinfo = localtime(&rawtime);
	char buffer [80];
	strftime(buffer, 80, "%y%m%d%H%M%S", timeinfo);
	auto measurementDir = folder;
	if(!filesystem::is_directory(filesystem::status(measurementDir))){
		filesystem::create_directory(measurementDir);
	}
	ofstream out(measurementDir + "/" + buffer + ".csv");
	out << "Event,Direction,Timestamp\n";
	cout << "Save " << instruments.size() << " instances!\n";

	for (auto &instr : instruments) {
		out << "#" << instr->name << "\n";
		cout << instr->name << "\n";

		for (auto &entry : instr->recordedEvents){
			//for (int j = 0; j < instr->index; j++) {
			auto value = std::chrono::duration_cast<std::chrono::nanoseconds>(entry.timestamp - startSteady);
			out << entry.eventID << "," << entry.direction << "," << value.count() << "\n";
		}
		for (const auto& [name, alg] : instr->algorithms){
			out << "##" << name << "\n";
			out << "### alg exec count: " << alg.timePoints.size() << "\n";
			for (const auto& [start, stop] : alg.timePoints){
				auto algDur = std::chrono::duration_cast<std::chrono::nanoseconds>(stop - start);
				out << algDur.count() << "\n";
			}
		}
	}
}

	void TimeInstrument::track_event(size_t eventId, TimeInstrument::Direction dir){
		auto now = steady_clock::now();
		recordedEvents.at(index) = { now, eventId, dir };
		index++;
	}

	void TimeInstrument::track_Alg(std::string alg, std::chrono::steady_clock::time_point  start, std::chrono::steady_clock::time_point  stop){
		algorithms[alg].timePoints.push_back(std::make_pair(start, stop));

	}


	TimeMeasurementManager *TimeMeasurementManager::instance;
