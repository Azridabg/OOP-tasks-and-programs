#include "FileObject.h"
#include <cstring>
#include <utility>
#include <iostream>
#include <stdexcept>
#pragma warning(disable:4996)
using namespace std;

void FileObject::clear() {
    delete[] name;
    name = nullptr;
    bytes = 0;
    attributes = Attributes{};
}
void FileObject::swap(FileObject& other) noexcept {
    std::swap(name, other.name);
    std::swap(bytes, other.bytes);
    std::swap(attributes, other.attributes);
}

FileObject::FileObject(const char* name_, size_t bytes_)
{
    if (!name_ || name_[0] == '\0') {
        throw invalid_argument("FileObject name cannot be empty or nullptr");
    }
    else if (bytes_ < 1) {
        throw invalid_argument("FileObject bytes must be over 1");
    }
    name = new char[strlen(name_) + 1];
    strcpy(name, name_);
    bytes = bytes_;
}

FileObject::FileObject(const FileObject& other)
    : name(nullptr), bytes(other.bytes), attributes(other.attributes)
{
    name = new char[strlen(other.name) + 1];
    strcpy(name, other.name);
}

FileObject& FileObject::operator=(FileObject& other) {
    swap(other);
    return *this;
}

 FileObject::~FileObject() {
    clear();
}

 void FileObject::print() const {
    cout << "Name: " << (name ? name : "(null)")
        << ", Size: " << bytes << " bytes"
        << ", Flags: ["
        << (attributes.hidden ? "Hidden" : "-")
        << (attributes.system ? "System" : "-")
        << (attributes.archive ? "Archieve" : "-")
        << (attributes.readOnly ? "ReadOnly" : "-")
        << "]"
        << endl;
}  

 bool FileObject::getHidden() const{
     return attributes.hidden;
 }
 bool FileObject::getSystem() const{
     return attributes.system;
 }
 bool FileObject::getArchive() const{
     return attributes.archive;
 }
 bool FileObject::getReadOnly() const{
     return attributes.readOnly;
 }

 void FileObject::setHidden(bool value){
     attributes.hidden = value;
 }
 void FileObject::setSystem(bool value){
     attributes.system = value;
 }
 void FileObject::setArchive(bool value){
     attributes.archive= value;
 }
 void FileObject::setReadOnly(bool value){
     attributes.readOnly = value;
 }