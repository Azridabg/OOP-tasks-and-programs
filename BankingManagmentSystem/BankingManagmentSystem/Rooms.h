#pragma once
using namespace std;
#include <iostream>

class Rooms {
protected:
	unsigned int capacity;
	bool hasTV;
	bool hasAirConditioner;
	bool hasStove;
	bool hasBalcony;
	unsigned int  rent;
public:
	Rooms(bool TV, bool AirConditioner, bool Stove, bool Balcony, unsigned int _capacity) :hasTV(TV), hasAirConditioner(AirConditioner), hasStove(Stove), hasBalcony(Balcony), capacity(_capacity) {}
	Rooms(const Rooms& other);
	Rooms(Rooms&& other) noexcept
    virtual ~Rooms() = default;

	virtual void findRent();
	virtual const char* getTypeName() const = 0;
};

class ThreeBed : public Rooms {
public:
	ThreeBed() : Rooms(true, true, false, false, 3) {}
	const char* getTypeName() const override { return "ThreeBed"; }
};
class FourBed : public Rooms {
	FourBed() : Rooms(true, true, false, true, 4) {}
	const char* getTypeName() const override { return "FourBed"; }
};

class VIP : public Rooms {
	VIP() : Rooms(true, true, true, true, 5) {}
	const char* getTypeName() const override { return "VIP"; }
};
