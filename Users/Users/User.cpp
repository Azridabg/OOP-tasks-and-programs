#include "User.h"
#include "Utilis.cpp"
#include <iostream>
#include <fstream>
#include <utility>
#include <stdexcept>
#include <cstring>
#pragma warning(disable:4996)
using namespace std;

void User::clear() {
	delete[] email;
	email = nullptr;

	delete[] password;
	password = nullptr;
}
void User::swap(User& other) {
	std::swap(email, other.email);
	std::swap(password, other.password);
}

User::User(const char* email_, const char* password_) {
	if (email_ == nullptr || password_ == nullptr) {
		throw invalid_argument("The email or the password is nullptr, which is not acceptable! Please try again!");
	}

	if (strlen(email_) == 0 || strlen(password_) == 0) {
		throw invalid_argument("The email and the password must have at least 1 character!Please try again!");
	}

	if (!hasOneChar('@', email_)) {
		throw invalid_argument("The email must contail only one @ symbol.Please try again!");
	}

	email = new char[strlen(email_) + 1];
	strcpy(email, email_);

	password = new char[strlen(password_) + 1];
	strcpy(password, password_);
}
User::User(const User& other) {
	email = new char[strlen(other.email) + 1];
	strcpy(email, other.email);

	password = new char[strlen(other.password) + 1];
	strcpy(password, other.password);
}
User& User::operator=(const User& other) {
	if (this != &other) {           
		User temp(other);           
		swap(temp);            
	}
	return *this;
}
const char* User::getPassword() const{
	return password;
}
const char* User::getEmail() const {
	return email;
}
bool User::operator==(const User& other) {
	if (iequals(email, other.email)) {
		return true;
	}
	else {
		return false;
	}
}

User::~User() {
	clear();
}


ostream& operator<<(ostream& os, const User& user) {
	os << user.email << ' ' << user.password;
	return os;
}
istream& operator>>(istream& is, User& user) {
	char bufferEmail[256], bufferPassword[256];
	is >> bufferEmail >> bufferPassword;


	if (strlen(bufferEmail) == 0 || strlen(bufferPassword) == 0) {
		throw invalid_argument("The email and the password must have at least 1 character!Please try again!");
	}

	if (!hasOneChar('@', bufferEmail)) {
		throw invalid_argument("The email must contail only one @ symbol.Please try again!");
	}

	delete[] user.email;
	delete[] user.password;

	user.email = new char[strlen(bufferEmail) + 1];
	strcpy(user.email, bufferEmail);

	user.password = new char[strlen(bufferPassword) + 1];
	strcpy(user.password, bufferPassword);

	return is;
}