#include "Events.h"
#include "Date.cpp"
#include <iostream>
#include <cstring>
#include <utility>
#include <stdexcept>
#include <limits>
#pragma warning(disable:4996)
using namespace std;

void Event::clear() {
	delete[] name;
	name = nullptr;
	delete[] description;
	description = nullptr;
	durationHours = 0;
	happensEveryMonth = false;
}
void Event::swap(Event& other) noexcept {
	std::swap(name, other.name);
	std::swap(description, other.description);
	std::swap(durationHours, other.durationHours);
	std::swap(happensEveryMonth, other.happensEveryMonth);
}
Event::Event(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_) {
	if (name_ == nullptr) {
		throw invalid_argument("The name cannot be nullptr!");
	}
	else if (description_ == nullptr) {
		throw invalid_argument("The description cannot be nullptr!");
	}
	else if (durationHours_ < 1) {
		throw invalid_argument("The duration hours cannot be 0 or under!");
	}

	name = new char[strlen(name_) + 1];
	strcpy(name, name_);
	description = new char[strlen(description_) + 1];
	strcpy(description, description_);
	durationHours = durationHours_;
	happensEveryMonth = happensEveryMonth_;
}
Event::Event(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_, size_t day, size_t month, size_t year, size_t hour) {
	if (name_ == nullptr) {
		throw invalid_argument("The name cannot be nullptr!");
	}
	else if (description_ == nullptr) {
		throw invalid_argument("The description cannot be nullptr!");
	}
	else if (durationHours_ < 1) {
		throw invalid_argument("The duration hours cannot be 0 or under!");
	}

	name = new char[strlen(name_) + 1];
	strcpy(name, name_);
	description = new char[strlen(description_) + 1];
	strcpy(description, description_);
	durationHours = durationHours_;
	happensEveryMonth = happensEveryMonth_;

	date = Date(day, month, year, hour);
}
Event::Event(const Event& other):durationHours(other.durationHours), happensEveryMonth(other.happensEveryMonth) {
	name = new char[strlen(other.name) + 1];
	strcpy(name, other.name);
	description = new char[strlen(other.description) + 1];
	strcpy(description, other.description);
}
Event& Event::operator=(const Event& other) {
	if (this != &other) {
		Event temp(other);
		swap(temp);
	}
	return *this;
}
bool Event::getHappensEveryMonth()const {
	return happensEveryMonth;
}
const char* Event::getName()const {
	return name;
}
const char* Event::getDescription()const {
	return description;
}
size_t Event::getDurationHours()const {
	return durationHours;
}
void Event::setName(const char* name_) { 
	if (name_ == nullptr) {
		throw invalid_argument("Name cannot be nullptr!");
	}
	char* tmp = new char[strlen(name_) + 1];
	strcpy(tmp, name_);
	delete[] name;
	name = tmp;
}
void Event::setDesc(const char* desc_) {
	if (desc_ == nullptr) {
		throw invalid_argument("Description cannot be nullptr!");
	}
	char* tmp = new char[strlen(desc_) + 1];
	strcpy(tmp, desc_);
	delete[] description;
	description = tmp;
}
void Event::setDuration(size_t duration_) { durationHours = duration_;}
void Event::setHappensEveryMonth(bool happensEveryMonth_) { happensEveryMonth = happensEveryMonth_; }
ostream& operator<<(ostream& os, const Event& event) {
	os << boolalpha;
	os << event.getName() << " " << event.getDescription() << " " << event.getDurationHours() << " " << event.getHappensEveryMonth() << endl;
	return os;
}
istream& operator>> (istream& is, Event& event) {
	is.ignore(numeric_limits<streamsize>::max(), '\n');


	char newName[64];
	is.getline(newName, sizeof(newName));

	char newDesc[128];
	is.getline(newDesc, sizeof(newDesc));

	size_t newDurationHours = 0;
	is >> newDurationHours;

	bool newHappensEveryMonth = false;
	is >> newHappensEveryMonth;

	event.setName(newName);
	event.setDesc(newDesc);
	event.setDuration(newDurationHours);
	event.setHappensEveryMonth(newHappensEveryMonth);

	return is;
}
bool Event::operator==(const Event& rhs) const {
	if (strcmp(name, rhs.getName()) == 0 && strcmp(description, rhs.getDescription()) == 0 && durationHours == rhs.getDurationHours() && happensEveryMonth == rhs.getHappensEveryMonth()) {
		return true;
	}
	return false;
}