#include "utilityWork.h"
#include <stdexcept>
utilityWork::utilityWork(const char* name) {
	if (name == nullptr) throw invalid_argument("Name is nullptr!");
	name = name;
};
utilityWork::utilityWork(const utilityWork& other) {
	
}