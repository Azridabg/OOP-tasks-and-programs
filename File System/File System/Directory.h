#pragma once
#include "FileObject.h"
#include "RegularFile.h"
#include <iostream>
#include <cstring>
#include <utility>
using namespace std;

class Directory : public FileObject {
	FileObject** content;
	void clear();
	void swap(Directory& other) noexcept;
	size_t count;
public:
	Directory(const char* name_, size_t bytes_);
	Directory(const Directory& other);
	Directory& operator=(Directory other) noexcept;

	Directory& operator+(FileObject* file);
	Directory& operator+(const char* nameAndExt);
	FileObject* operator[](const char* name) const;
	const char* getName() const override;
	size_t getSize() const override;
	void print() const override;
	Directory* clone() const override;

	FileObject** getContent();
	size_t getCount();
	virtual ~Directory();

	FileObject* findFileRecursive(const char* fileName, bool includeHiddenSystem) const;
	void saveToFileFullPaths(ostream& os, char* currentPath, size_t maxLen) const;

	
};
