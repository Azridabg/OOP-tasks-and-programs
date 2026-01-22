#pragma once
#include <iostream>
#include <fstream>
using namespace std;

class User {
	char* email;
	char* password;
	void clear();
	void swap(User& other);

public:
	User(const char* email_, const char* password_);
	User(const User& other);
	User& operator=(const User& other);
	const char* getPassword() const;
	const char* getEmail() const;
	friend ostream& operator<<(ostream& os, const User& user);
	friend istream& operator>>(istream& is, User& user);
	bool operator==(const User& other);

    ~User();
};
