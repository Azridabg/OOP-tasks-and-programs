#pragma once
#include "Events.h"
#include "Meeting.h"
#include "Task.h"
#include <iostream>
using namespace std;


class CalendarMonth {
	size_t thisMonth = 0;
	Event** events = nullptr;
	Task** tasks = nullptr;
	Meeting** meetings = nullptr;
	size_t eventsCount = 0;
	size_t eventsCap = 0;
	size_t tasksCount = 0;
	size_t tasksCap = 0;
	size_t meetingsCount = 0;
	size_t meetingsCap = 0;
	void clear();
	void swap(CalendarMonth& other);

public:
	void monthConventer();

	CalendarMonth(const char* month);
	CalendarMonth(const CalendarMonth& other);
	CalendarMonth& operator=(const CalendarMonth) = delete;

	void doubleCaps(const char* whichCap);
	const Event& getEvent();
	const Task& getTask();
	const Meeting& getMeeting();
	void printDate();
	void printHour();
	~CalendarMonth();

};