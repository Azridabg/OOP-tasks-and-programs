#pragma once
#include <string>
#include "Rooms.h"
#include "utilityWork.h"
class Hotel {
	string name;
	unsigned int revenue;
	unsigned int capacity;
	unsigned int rooms;
	Rooms** roomsArr;
	utilityWork** workers;
	bool failed;
public:
	bool isFailed()const;
};