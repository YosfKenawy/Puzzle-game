#include "core/timer.h"

using namespace std;

Timer::Timer() : seconds_(0), running_(false) {}

void Timer::start() {
	if (running_) return;
	running_ = true;
	started_at_ = chrono::steady_clock::now();
}

void Timer::stop() {
	if (!running_) return;
	seconds_ = seconds();
	running_ = false;
}

void Timer::setSeconds(int seconds) {
	seconds_ = seconds;
	if (running_) started_at_ = chrono::steady_clock::now();
}

int Timer::seconds() const {
	if (!running_) return seconds_;
	auto elapsed = chrono::steady_clock::now() - started_at_;
	return seconds_ +
		static_cast<int>(
		chrono::duration_cast<chrono::seconds>(elapsed).count());
}

string Timer::format() const {
	int total = seconds();
	int minutes = total / 60;
	int rest = total % 60;
	return to_string(minutes) + ":" + (rest < 10 ? "0" : "") +
		to_string(rest);
}
