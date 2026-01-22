#include "FileObject.h"
#include "RegularFile.h"
#include "FileSystem.h"
#include <cstring>
#include <iostream>
#include <stdexcept>
using namespace std;


FileSystem::FileSystem(Directory* rootDir) {
        if (!rootDir) {
            rootDirectory = nullptr;
            currentDirectory = nullptr;
            return;
        }
    
        rootDirectory = rootDir;
        currentDirectory = rootDir;
    }
Directory* FileSystem::changeDirectory(const char* dirName) {
    if (strcmp(dirName, "/") == 0) {
        currentDirectory = rootDirectory;
        return currentDirectory;
    }
    else {
        
        for (int i = 0; i < currentDirectory->getCount(); ++i) {
            FileObject* file = currentDirectory->getContent()[i];
            Directory* subDir = dynamic_cast<Directory*>(file);
            if (subDir) {
                const char* name = subDir->getName(); 
                bool match = strcmp(name, dirName) == 0;
                
                if (match) {
                    currentDirectory = subDir;
                    return currentDirectory;
                }
            }
        }
        return nullptr;
    }
};
FileObject* FileSystem::findFile(const char* fileName, bool includeHiddenSystem)const {
    if (!currentDirectory) return nullptr;
    return currentDirectory->findFileRecursive(fileName, includeHiddenSystem);
}
void FileSystem::saveToFileFullPaths(ostream& os) const {
    if (!rootDirectory) return; 

    char path[256] = "/";
    rootDirectory->saveToFileFullPaths(os, path, sizeof(path));
}


