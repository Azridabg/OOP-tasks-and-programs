#pragma once
#include <iostream>
#include <cstring>
using namespace std;


struct Attributes {
    bool hidden = false;
    bool system = false;
    bool archive = false;
    bool readOnly = false;
};


class FileObject {
protected:
    char* name;
    size_t bytes;
    Attributes attributes;
    void clear();
    void swap(FileObject& other) noexcept;
public:
    FileObject(const char* name, size_t bytes);
    FileObject(const FileObject& other);
    FileObject& operator=(FileObject& other);
    virtual void print() const;
    virtual FileObject* clone() const = 0;
    virtual const char* getName() const =0;
    virtual size_t getSize() const =0;

    bool getHidden() const;
    bool getSystem() const;
    bool getArchive() const;
    bool getReadOnly() const;

    void setHidden(bool value);
    void setSystem(bool value);
    void setArchive(bool value);
    void setReadOnly(bool value);


    virtual ~FileObject();
};