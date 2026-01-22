#include <iostream>
#include <stdexcept>
using namespace std;


class Date {
public:
	size_t day, month, year;
	size_t hour;
	Date() = default;
	Date(size_t day_, size_t month_, size_t year_) {
		if (day_ < 1 || day_ > 31) {
			throw invalid_argument("The day must be between 1 and 31");
		}
		else if (month_ < 1 || month_ > 12) {
			throw invalid_argument("The month must be between 1 and 12");
		}
		else if (year_ < 2025) {
			throw invalid_argument("You cannot assign Tasks to the past!");
		}
	day = day_;
	month = month_;
	year = year_;
	}
	Date(size_t day_, size_t month_, size_t year_, size_t hour_) {
		if (day_ < 1 || day_ > 31) {
			throw invalid_argument("The day must be between 1 and 31");
		}
		else if (month_ < 1 || month_ > 12) {
			throw invalid_argument("The month must be between 1 and 12");
		}
		else if (year_ < 2025) {
			throw invalid_argument("You cannot assign Tasks to the past!");
		}

		if (hour_ < 1 || hour > 24) {
			throw invalid_argument("The hour must be between 1 and 24!");
		}
		day = day_;
		month = month_;
		year = year_;
		hour = hour_;
	}


};