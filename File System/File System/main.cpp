#include "FileObject.h"
#include "RegularFile.h"
#include "Directory.h"
#include "FileSystem.h"
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

int main() {
	Directory file("Directory1", 200);
	RegularFile* file1 = new RegularFile("firstFile", 400, "txt");
	file1->setArchive(true);
	file + file1;
	file.print();

	FileSystem fsys(&file);

	ofstream fout("textfile.txt");
	fsys.saveToFileFullPaths(fout);
	fout.close();
	return 0;
}