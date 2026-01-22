#pragma once
#include <iostream>
#include "Date.cpp"
using namespace std;


class Event {
	char* name = nullptr;
	char* description = nullptr;
	size_t durationHours = 0;
	bool happensEveryMonth = false;
	void clear();

	Date date;

public:
	void swap(Event& other)noexcept;
	Event(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_);
	Event(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_, size_t day, size_t month, size_t year, size_t hour);
	Event(const Event& other);
	Event& operator=(const Event& other);
	bool getHappensEveryMonth()const;
	const char* getName()const;
	const char* getDescription()const;
	size_t getDurationHours()const;
	void setName(const char* name_);
	void setDesc(const char* desc_);
	void setDuration(size_t duration_);
	void setHappensEveryMonth(bool happensEveryMonth_);
	friend ostream& operator<<(ostream& os, const Event& event);
	friend istream& operator>> (istream& is, Event& event);
	bool operator==(const Event& rhs) const;


	~Event();
};