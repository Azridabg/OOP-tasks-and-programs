#pragma once
#include <iostream>
#include <cstring>
#include "FileObject.h"
using namespace std;


constexpr size_t EXTENSION_LEN = 6;


class RegularFile : public FileObject {
private:
    char extension[EXTENSION_LEN];
public:
    RegularFile(const char* name, size_t bytes, const char* extension);
    void getFileName();
    void operator+(const char* content);
    RegularFile* clone() const override;
    const char* getName() const override;
    size_t getSize() const override;
    void print() const override;
};