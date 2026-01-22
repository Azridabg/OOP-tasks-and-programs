#pragma once
#include <iostream>
#include "User.h"
using namespace std;


class Admin : public User {
	size_t competenceLevel;
	size_t yearsExperience;

public:
	Admin(size_t competenceLevel_, size_t yearsExperience_, const char* email_, const char* password_);
	size_t getCompetenceLevel() const;
	size_t getYearsExperience() const;
	bool operator<(const Admin& other) const;
	bool operator>(const Admin& other) const;
	Admin& operator++();
	Admin& operator--();
	friend ostream& operator<<(ostream& os, const Admin& user);
	friend istream& operator>>(istream& is, Admin& user);
};