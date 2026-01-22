#include "SuperUser.h"
#include <utility>
#include <cstring>
using namespace std;

void SuperUser::expand() {
    size_t newCapacity = createdCapacity * 2;
    char** newArr = new char* [newCapacity];
    for (size_t i = 0; i < createdCount; ++i) {
        newArr[i] = new char[strlen(createdUsernames[i]) + 1];
        strcpy(newArr[i], createdUsernames[i]);
    }
    for (size_t i = 0; i < createdCount; ++i)
        delete[] createdUsernames[i];
    delete[] createdUsernames;
    createdUsernames = newArr;
    createdCapacity = newCapacity;
}
SuperUser::SuperUser(size_t competenceLevel_, size_t yearsExperience_, const char* email_, const char* password_): Admin(competenceLevel_, yearsExperience_, email_, password_), createdCount(0), createdCapacity(8)
{
    createdUsernames = new char* [createdCapacity];
}
SuperUser::SuperUser(const SuperUser& other)
    : Admin(other), createdCount(other.createdCount), createdCapacity(other.createdCapacity)
{
    createdUsernames = new char* [createdCapacity];
    for (size_t i = 0; i < createdCount; ++i) {
        createdUsernames[i] = new char[strlen(other.createdUsernames[i]) + 1];
        strcpy(createdUsernames[i], other.createdUsernames[i]);
    }
}
SuperUser& SuperUser::operator=(const SuperUser& other) {
    if (this != &other) {
        Admin::operator=(other);

        for (size_t i = 0; i < createdCount; ++i)
            delete[] createdUsernames[i];
        delete[] createdUsernames;

        createdCount = other.createdCount;
        createdCapacity = other.createdCapacity;
        createdUsernames = new char* [createdCapacity];
        for (size_t i = 0; i < createdCount; ++i) {
            createdUsernames[i] = new char[strlen(other.createdUsernames[i]) + 1];
            strcpy(createdUsernames[i], other.createdUsernames[i]);
        }
    }
    return *this;
}
SuperUser::~SuperUser() {
    for (size_t i = 0; i < createdCount; ++i)
        delete[] createdUsernames[i];
    delete[] createdUsernames;
}
User SuperUser::operator()(const char* username, const char* password) {
    if (createdCount == createdCapacity)
        expand();
    createdUsernames[createdCount] = new char[strlen(username) + 1];
    strcpy(createdUsernames[createdCount], username);
    ++createdCount;
    return User(username, password);
}
bool SuperUser::operator[](const char* username) const {
    for (size_t i = 0; i < createdCount; ++i)
        if (strcmp(createdUsernames[i], username) == 0)
            return true;
    return false;
}
ostream& operator<<(ostream& os, const SuperUser& su) {
    os << static_cast<const Admin&>(su) << endl;
    os << "Created users (" << su.createdCount << "): ";
    for (size_t i = 0; i < su.createdCount; ++i)
        os << su.createdUsernames[i] << " ";
    return os;
}
istream& operator>>(istream& is, SuperUser& su) {
    is >> static_cast<Admin&>(su);
    size_t n;
    is >> n;
    
    for (size_t i = 0; i < su.createdCount; ++i)
        delete[] su.createdUsernames[i];
    su.createdCount = 0;
    
    for (size_t i = 0; i < n; ++i) {
        char buffer[256];
        is >> buffer;
        su(buffer, "defaultpass");
    }
    return is;
}
