#include "Events.h"
#include "Meeting.h"
#include "Task.h"
#include "Date.cpp"
#include <iostream>
#include <utility>
#include <stdexcept>
#include <cstring>
using namespace std;

void Meeting::clear() {
	for (int i = 0; i < count; i++) {
		delete[] guestsNames[i];
	}
	delete[] guestsNames;
	guestsNames = nullptr;
	count = 0;
	cap = 0;
}
void Meeting::swap(Meeting& other)noexcept {
	using std::swap;
	Event::swap(other);
	swap(guestsNames, other.guestsNames);
	swap(count, other.count);
	swap(cap, other.cap);
}
void Meeting::doubleGuestsCapacity() {
	char** temp = new char*[cap*2];

	for (size_t i = 0; i < count; i++) {
		temp[i] = guestsNames[i];
	}

	delete[] guestsNames;
	guestsNames = temp;
	cap *= 2;
}

Meeting::Meeting(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_):
	Event(name_,description_,durationHours_,happensEveryMonth_), cap(50) {

}
Meeting::Meeting(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_, size_t day, size_t month, size_t year, size_t hour) :
	Event(name_, description_, durationHours_, happensEveryMonth_), cap(50) {
	date = Date(day, month, year, hour);
}
Meeting::Meeting(const Meeting& other):Event(other){
	guestsNames = new char*[other.cap];

	for (size_t i = 0; i < other.count; i++) {
		guestsNames[i] = new char[strlen(other.guestsNames[i]) + 1];
		strcpy(guestsNames[i], other.guestsNames[i]);
	}
	cap = other.cap;
	count = other.count;
}
Meeting& Meeting::operator=(Meeting& other) {
	this->swap(other); 
	return *this;
}

Task Meeting::operator()(const char* taskName, const char* description, size_t duration, bool happensEveryMonth, int d, int m, int y) const {
	return Task(taskName, description, duration, happensEveryMonth, d, m, y);
}
void Meeting::addGuest(const char* name) {
	if (count == cap) doubleGuestsCapacity();
	if (name == nullptr) {
		throw invalid_argument("The name cannot be nullptr!");
	}
	try {
		guestsNames[count] = new char[strlen(name) + 1];
		strcpy(guestsNames[count], name);
		count++;
	}
	catch (exception& e) {
		cout << e.what();
	}
	
}
ostream& operator<<(ostream& os, const Meeting& m) {
	os << static_cast<const Event&>(m);
	os << "Names of guests: " << endl;
	for (size_t i = 0; i < m.count; i++) {
		os << "Name: " << m.guestsNames[i] << endl;
	}

	return os;
}
istream& operator>>(istream& is, Meeting& m) {
	is >> static_cast<Event&>(m);


	return is;
}