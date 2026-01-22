#pragma once
#include "Events.h"
#include "Task.h"
#include "Date.cpp"
#include <iostream>
using namespace std;

class Meeting : public Event {
	char** guestsNames = nullptr;
	size_t count = 0;
	size_t cap = 0;
	void clear();
	void swap(Meeting& other)noexcept;
	void doubleGuestsCapacity();

	Date date;

public:
	Meeting() = default;
	Meeting(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_);
	Meeting(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_, size_t day, size_t month, size_t year, size_t hour);
	Meeting(const Meeting& other);
	Meeting& operator=(Meeting& other);
	Task operator()(const char* taskName,const char* description, size_t duration,bool happensEveryMonth, int d, int m, int y) const;
	void addGuest(const char* name);
	friend ostream& operator<<(ostream& os, const Meeting& m);
	friend istream& operator>>(istream& is, Meeting& m);

	~Meeting();
};