#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
using namespace std;
using namespace std::filesystem;

class FileInfo {
protected:
    string filename;
public:
    FileInfo(const string& name) : filename(name) {}
    virtual ~FileInfo() {}
    virtual void printDetails() const = 0;
};

class TextFileInfo : public FileInfo {
public:
    TextFileInfo(const string& name) : FileInfo(name) {}
    void printDetails() const {
        ifstream f(filename.c_str(), ios::binary | ios::ate);
        cout << "Text file: " << filename
             << " (" << f.tellg() << " bytes)\n";
    }
};

class ArchiveFileInfo : public FileInfo {
public:
    ArchiveFileInfo(const string& name) : FileInfo(name) {}
    void printDetails() const {
        ifstream f(filename.c_str(), ios::binary);
        char algo[5] = {0};
        unsigned short mode = 0;
        f.read(algo, 4);
        f.read((char*)&mode, 2);
        f.seekg(0, ios::end);
        streampos pos = f.tellg();
        long size = static_cast<long>(pos);
        cout << "Archive: algo='" << algo
             << "', mode=" << mode
             << ", payload=" << (size - 6) << " bytes\n";
    }
};


class ImageFileInfo : public FileInfo {
public:
    ImageFileInfo(const string& name) : FileInfo(name) {}
    void printDetails() const {
        ifstream f(filename.c_str(), ios::binary);
        unsigned short w = 0, h = 0;
        unsigned char c = 0;
        f.read((char*)&w, 2);
        f.read((char*)&h, 2);
        f.read((char*)&c, 1);
        f.seekg(0, ios::end);
        streampos pos = f.tellg();
        long size = static_cast<long>(pos);
        cout << "Image: " << w << "x" << h
             << ", channels=" << (int)c
             << ", payload=" << (size - 5) << " bytes\n";
    }
};


FileInfo* makeFileInfo(const string& name) {
    if (name.size() >= 4 && name.substr(name.size()-4) == ".txt")
        return new TextFileInfo(name);
    if (name.size() >= 8 && name.substr(name.size()-8) == ".archive")
        return new ArchiveFileInfo(name);
    if (name.size() >= 6 && name.substr(name.size()-6) == ".image")
        return new ImageFileInfo(name);
    return NULL;
}

int main() {
    const int MAX_FILES = 100;
    string files[MAX_FILES];
    int fileCount = 0;

    for (directory_iterator it(current_path()); it != directory_iterator(); ++it) {
        string n = it->path().filename().string();
        if (n.size() >= 4) {
            if (n.find(".txt") != string::npos ||
                n.find(".archive") != string::npos ||
                n.find(".image") != string::npos) {
                if (fileCount < MAX_FILES)
                    files[fileCount++] = n;
            }
        }
    }

    if (fileCount == 0) {
        cout << "No files found.\n";
        return 0;
    }

    for (int i = 0; i < fileCount; ++i)
        cout << i + 1 << ". " << files[i] << endl;

    cout << "Select file number: ";
    int choice;
    cin >> choice;

    if (choice < 1 || choice > fileCount) {
        cout << "Invalid choice.\n";
        return 0;
    }

    FileInfo* info = makeFileInfo(files[choice - 1]);
    if (info) {
        info->printDetails();
        delete info;
    } else {
        cout << "Unknown file type.\n";
    }

    return 0;
}
