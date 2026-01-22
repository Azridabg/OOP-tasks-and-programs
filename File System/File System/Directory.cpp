#include "Directory.h"
#include "RegularFile.h"
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <utility>
#pragma warning(disable:4996)
using namespace std;

Directory* Directory::clone() const {
    return new Directory(*this);
}
void Directory::swap(Directory& other) noexcept {
    std::swap(name, other.name);
    std::swap(bytes, other.bytes);
    std::swap(attributes, other.attributes);
    std::swap(content, other.content);
}
void Directory::clear() {
    if (content) {
        for (size_t i = 0; i < count; ++i) {
            delete content[i];
        }
        delete[] content;
        content = nullptr;
        count = 0;
    }
}
const char* Directory::getName() const {
    return name;
}
size_t Directory::getSize() const {
        size_t size = 0;

        for (size_t i = 0; i < count; i++) {
            size += content[i]->getSize();
        }
        return size;
    }

Directory::Directory(const char* name_, size_t bytes_):FileObject(name_, bytes_) {}
Directory::Directory(const Directory& other): FileObject(other),count(other.count){
    if (other.content && count > 0) {
        content = new FileObject * [count];
        for (size_t i = 0; i < count; ++i) {
            content[i] = other.content[i]
                ? other.content[i]->clone()
                : nullptr;
        }
    }
    else {
        content = nullptr;
    }
}
Directory& Directory::operator=(Directory other) noexcept {
    swap(other);
    return *this;
}
Directory& Directory::operator+(FileObject* file) {
    if (!file) {
        throw invalid_argument("Cannot add null FileObject");
    }
    
    if (attributes.readOnly == false) {
    FileObject** newContent = new FileObject * [count + 1];
    for (size_t i = 0; i < count; ++i) {
        newContent[i] = content[i];
    }
    newContent[count] = file;
    delete[] content;
    content = newContent;
    ++count;
    return *this;
    }
    else {
        cout << "This directory is READ ONLY!" << endl;
    }
}
Directory& Directory::operator+(const char* nameAndExt) {
    if (attributes.readOnly == false) {
    const char* dot = strrchr(nameAndExt, '.');

    if (dot != nullptr) {
    size_t nameLen = dot - nameAndExt;


    char name[256];   
    strncpy(name, nameAndExt, nameLen);
    name[nameLen] = '\0';
    const char* ext = dot + 1;


    FileObject** newContent = new FileObject * [count + 1];
    for (size_t i = 0; i < count; ++i) {
        newContent[i] = content[i];
    }
    
    newContent[count] = new RegularFile(name, 1, ext);
    delete[] content;
    content = newContent;
    ++count;
    return *this;
    }
    }

    else {
        cout << "This directory is READ ONLY!" << endl;
    }
}
FileObject* Directory::operator[](const char* name_) const {
    if (!name) throw invalid_argument("Empty name");
    for (size_t i = 0; i < count; ++i) {
        if (strcmp(content[i]->getName(), name_) == 0) {
            return content[i];
        }
    }
    return nullptr;
}
void Directory::print() const {
    cout << "Name: " << (name ? name : "(null)")
        << ", Size: " << bytes << " bytes" << endl;


    cout << "Content of Directory: " << endl;

    for (int i = 0; i < count; i++) {
        if (content[i]->getHidden() != true && content[i]->getSystem() != true) {
            content[i]->print();
        }
    }

    cout << "Flags: ["
        << (attributes.hidden ? "Hidden" : "-")
        << (attributes.system ? "System" : "-")
        << (attributes.archive ? "Archieve" : "-")
        << (attributes.readOnly ? "ReadOnly" : "-")
        << "]"
        << endl;
}

FileObject** Directory::getContent() {
    return content;
}
size_t Directory::getCount() {
    return count;
}
Directory::~Directory() {
    clear();
}

FileObject* Directory::findFileRecursive(const char* fileName, bool includeHiddenSystem) const {
    for (int i = 0; i < count; ++i) {
        FileObject* file = content[i];

        if (!includeHiddenSystem && (file->getHidden() || file->getSystem()))
            continue;

        Directory* dir = dynamic_cast<Directory*>(file);
        if (dir) {
            
            FileObject* found = dir->findFileRecursive(fileName, includeHiddenSystem);
            if (found) return found;
        }
        else {
            const char* fileName_ = file->getName();
            if (strcmp(fileName_, fileName) == 0) {
                delete[] fileName_;
                return file;
            }
            delete[] fileName_;
        }
    }
    return nullptr;
}
void Directory::saveToFileFullPaths(ostream& os, char* currentPath, size_t maxLen) const {
    
    char tempPath[256];
    strncpy(tempPath, currentPath, maxLen - 1);
    tempPath[maxLen - 1] = '\0';

    size_t currLen = strlen(tempPath);

    
    if (!(currLen == 1 && tempPath[0] == '/')) {
        if (currLen + 1 < maxLen) {
            tempPath[currLen++] = '/';
            tempPath[currLen] = '\0';
        }
        const char* dirName = getName();
        size_t dirLen = strlen(dirName);
        if (currLen + dirLen < maxLen) {
            strncpy(tempPath + currLen, dirName, maxLen - currLen - 1);
            currLen += dirLen;
            tempPath[currLen] = '\0';
        }
    }

    for (int i = 0; i < count; ++i) {
        FileObject* file = content[i];
        Directory* dir = dynamic_cast<Directory*>(file);
        if (dir) {
            dir->saveToFileFullPaths(os, tempPath, maxLen);
        }
        else {
            if (file->getArchive()) { 
                
                char filePath[512];
                strncpy(filePath, tempPath, sizeof(filePath) - 1);
                filePath[sizeof(filePath) - 1] = '\0';
                size_t pathLen = strlen(filePath);

                if (!(pathLen == 1 && filePath[0] == '/')) {
                    if (pathLen + 1 < sizeof(filePath)) {
                        filePath[pathLen++] = '/';
                        filePath[pathLen] = '\0';
                    }
                }
                const char* fname = file->getName();
                size_t fnameLen = strlen(fname);
                if (pathLen + fnameLen < sizeof(filePath)) {
                    strncpy(filePath + pathLen, fname, sizeof(filePath) - pathLen - 1);
                    filePath[pathLen + fnameLen] = '\0';
                }
                os << filePath << " " << file->getSize() << std::endl;
                
            }
        }
    }
}
















