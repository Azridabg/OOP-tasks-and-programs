#pragma once
#include <iostream>
#include <fstream>
#include <cstring>
#include "Directory.h"
#include "FileObject.h"
#include "RegularFile.h"
using namespace std;


class FileSystem { 
	Directory* rootDirectory;
	Directory* currentDirectory;

public:
	FileSystem(Directory* rootDir);
	Directory* changeDirectory(const char* dirName);
	FileObject* findFile(const char* fileName, bool includeHiddenSystem = false) const;
	void saveToFileFullPaths(ostream& os)const;

};
