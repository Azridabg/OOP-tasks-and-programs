#include <iostream>
#include <utility>
#include <stdexcept>
#include <cstring>
#include <cctype>
#include <stdexcept>
#pragma warning(disable:4996)
using namespace std;

bool hasOneChar(char character, const char* string) {
	int i = 0;
	int counter = 0;
	while (string[i] != '\0') {
		if (string[i] == character) {
			counter++;
		}

		if (counter > 1) {
			return false;
		}


		i++;
	}
	return counter == 1;
}

bool iequals(const char* firstString, const char* secondString) {
	if (firstString == nullptr || secondString == nullptr) {
		throw invalid_argument("The arguments in iequals function must not be nullptr!");
	}
	int i = 0;
	while (firstString[i] != '\0' && secondString[i] != '\0') {
		if (tolower(static_cast<unsigned char>(firstString[i])) !=
			tolower(static_cast<unsigned char>(secondString[i]))) {
			return false;
		}
		++i;
	}
	
	return firstString[i] == '\0' && secondString[i] == '\0';
}