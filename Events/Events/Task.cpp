#include "Task.h"
#include "Events.h"
#include "Date.cpp"
#include <iostream>
#include <stdexcept>
using namespace std;


Task::Task(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_, size_t day, size_t month, size_t year) : 
	Event(name_,description_,durationHours_,happensEveryMonth_) {
	finalTerm = Date(day, month, year);

}
bool operator<(const Task& firstTask, const Task& secondTask) {
	if (firstTask.finalTerm.day == secondTask.finalTerm.day && firstTask.finalTerm.month == secondTask.finalTerm.month && firstTask.finalTerm.year == secondTask.finalTerm.year) {
		return firstTask.getDurationHours() < secondTask.getDurationHours();
	}
	if (firstTask.finalTerm.year != secondTask.finalTerm.year)
		return firstTask.finalTerm.year < secondTask.finalTerm.year;

	if (firstTask.finalTerm.month != secondTask.finalTerm.month)
		return firstTask.finalTerm.month < secondTask.finalTerm.month;

	return firstTask.finalTerm.day < secondTask.finalTerm.day;

}
bool operator>(const Task& firstTask, const Task& secondTask) {
	if (firstTask.finalTerm.day == secondTask.finalTerm.day && firstTask.finalTerm.month == secondTask.finalTerm.month && firstTask.finalTerm.year == secondTask.finalTerm.year) {
		return firstTask.getDurationHours() > secondTask.getDurationHours();
	}
	if (firstTask.finalTerm.year != secondTask.finalTerm.year)
		return firstTask.finalTerm.year > secondTask.finalTerm.year;

	if (firstTask.finalTerm.month != secondTask.finalTerm.month)
		return firstTask.finalTerm.month > secondTask.finalTerm.month;

	return firstTask.finalTerm.day > secondTask.finalTerm.day;
}
void Task::setDate(size_t day_, size_t month_, size_t year_) {
	if (day_ < 1 || day_ > 31) {
		throw invalid_argument("The day must be between 1 and 31");
	}
	else if (month_ < 1 || month_ > 12) {
		throw invalid_argument("The month must be between 1 and 12");
	}
	else if (year_ < 2025) {
		throw invalid_argument("You cannot assign Tasks to the past!");
	}
	finalTerm.day = day_;
	finalTerm.month = month_;
	finalTerm.year = year_;
}
ostream& operator<<(ostream& os, const Task& event) {
	os << "Tasks name: " << event.getName() << endl; 
	os << "Tasks description: " << event.getDescription() << endl;
	os << "Tasks duration: " << event.getDurationHours() << endl;
	os << "Does it happen every month? - " << boolalpha << event.getHappensEveryMonth() << endl;
	os << "Tasks due to date: " << event.finalTerm.day << '.' << event.finalTerm.month << '.' << event.finalTerm.year << endl;
}
istream& operator>> (istream& is, Task& event) {
	char name_[128];
	char description_[256];
	size_t duration_;
	size_t happens_;
	size_t day_;
	size_t month_;
	size_t year_;

	is.getline(name_, 128);
	is.getline(description_, 256);
	is >> duration_;
	is >> happens_;
	is >> day_ >> month_ >> year_;
	is.ignore(numeric_limits<streamsize>::max(), '\n');

	event.setName(name_);
	event.setDesc(description_);
	event.setDuration(duration_);
	event.setHappensEveryMonth(happens_);
	event.setDate(day_, month_, year_);
	return is;
}