#include "RegularFile.h"
#include <cstring>
#include <iostream>
#include <stdexcept>
#pragma warning(disable:4996)
using namespace std;

RegularFile::RegularFile(const char* name_, size_t bytes_, const char* extension_): FileObject(name_, bytes_) {

	if (strlen(extension_) < 1 || strlen(extension_) > 5) {
		throw invalid_argument("Extension must be between 1-5");
	}

	strncpy(extension, extension_, sizeof(extension) - 1);
	extension[sizeof(extension) - 1] = '\0';
};

void RegularFile::getFileName() {
	cout << name << "." << extension << endl;
}

void RegularFile::operator+(const char* content) {
	if (!attributes.readOnly) {
		bytes += strlen(content);
	}
}

RegularFile* RegularFile::clone() const{
	return new RegularFile(*this);
}
size_t RegularFile::getSize() const {
	return bytes;
}
void RegularFile::print() const {
	cout << "Name: " << (name ? name : "(null)")
		<< ", Size: " << bytes << " bytes"
		<< ", Extension: " << extension << endl 
		<< "Flags: ["
		<< (attributes.hidden ? "Hidden" : "-")
		<< (attributes.system ? "System" : "-")
		<< (attributes.archive ? "Archieve" : "-")
		<< (attributes.readOnly ? "ReadOnly" : "-")
		<< "]"
		<< endl;
}
const char* RegularFile::getName() const {
	size_t nameLen = strlen(name);
	size_t extLen = strlen(extension);

	char* fullName = new char[nameLen + extLen + 2];
	strcpy(fullName, name);
	fullName[nameLen] = '.';
	strcpy(fullName + nameLen + 1, extension);
	
	return fullName; 
}