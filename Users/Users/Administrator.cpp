#include "User.h"
#include "Administrator.h"
#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace std;



Admin::Admin(size_t competenceLevel_, size_t yearsExperience_, const char* email_, const char* password_) : User(email_, password_){

	if (yearsExperience_ < 1 || yearsExperience > 5) {
		throw invalid_argument("The years of experience must be between 1 and 5 inclusivly!");
	}

	competenceLevel = competenceLevel_;
	yearsExperience = yearsExperience_;
}
size_t Admin::getCompetenceLevel() const {
	return competenceLevel;
}
size_t Admin::getYearsExperience() const {
	return yearsExperience;
}
bool Admin::operator<(const Admin& other) const {
	if (competenceLevel != other.competenceLevel)
		return competenceLevel < other.competenceLevel;
	return yearsExperience < other.yearsExperience;
}
bool Admin::operator>(const Admin& other) const {
	return other < *this;
}
Admin& Admin::operator++() {
	++competenceLevel;
	return *this;
}
Admin& Admin::operator--() {
	--competenceLevel;
	return *this;
}
ostream& operator<<(ostream& os, const Admin& user) {
	os << static_cast<const User&>(user);

	os << " " << user.competenceLevel << " " << user.yearsExperience;
	return os;
}
istream& operator>>(istream& is, Admin& user) {
	if (!is) {
		throw invalid_argument("Invalid input stream!");
	}

	is >> static_cast<User&>(user);

	size_t competenceLevel_;
	size_t yearsExperience_;

	is >> competenceLevel_ >> yearsExperience_;

	if (yearsExperience_ < 1 || yearsExperience_ > 5) {
		throw invalid_argument("years of Experience must be between 1 and 5 inclusively!");
	}
	user.yearsExperience = yearsExperience_;
	user.competenceLevel = competenceLevel_;

	return is;
}