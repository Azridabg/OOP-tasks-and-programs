#pragma once
#include <iostream>
#include "Events.h"
#include "Date.cpp"
using namespace std;


class Task: public Event{
	Date finalTerm;

public:
	Task(const char* name_, const char* description_, size_t durationHours_, bool happensEveryMonth_,size_t day, size_t month, size_t year);
	friend bool operator<(const Task& firstTask, const Task& secondTask);
	friend bool operator>(const Task& firstTask, const Task& secondTask);
	void setDate(size_t day, size_t month, size_t year);
	friend ostream& operator<<(ostream& os, const Task& event);
	friend istream& operator>> (istream& is, Task& event);
};