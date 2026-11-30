#pragma once

#include <chrono>
#include <string>

using namespace std;

class Timer {
public:
	Timer();

	void start();
	void stop();
	void setSeconds(int seconds);
	int seconds() const;
	string format() const;

private:
	int seconds_;
	bool running_;
	chrono::steady_clock::time_point started_at_;
};
