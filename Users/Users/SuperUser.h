#pragma once
#include "Administrator.h"
#include <iostream>
using namespace std;


class SuperUser : public Admin {
    char** createdUsernames;    
    size_t createdCount;        
    size_t createdCapacity;     
    void expand();              

public:
    SuperUser(size_t competenceLevel_, size_t yearsExperience_, const char* email_, const char* password_);
    SuperUser(const SuperUser& other);
    SuperUser& operator=(const SuperUser& other);
    ~SuperUser();

    User operator()(const char* username, const char* password);        
    bool operator[](const char* username) const;                        

    friend ostream& operator<<(ostream& os, const SuperUser& su);
    friend istream& operator>>(istream& is, SuperUser& su);
};