#include <iostream>
#include <io.h>        
#include <cstdio>     
#include <cstring>   

void searchFiles(const char* path, const char* mask, const char* word) {
    struct _finddata_t fileinfo;
    intptr_t handle;

    char fullPath[512];
    strcpy(fullPath, path);
    strcat(fullPath, "\\");
    strcat(fullPath, mask);

    handle = _findfirst(fullPath, &fileinfo);

    if (handle == -1) {
        std::cout << "No files found.\n";
        return;
    }

    do {
        if (!(fileinfo.attrib & _A_SUBDIR)) {

            char filePath[512];
            strcpy(filePath, path);
            strcat(filePath, "\\");
            strcat(filePath, fileinfo.name);

            FILE* file = fopen(filePath, "r");
            if (!file) {
                std::cout << "Failed to open file: " << filePath << std::endl;
                continue;
            }

            char line[1024];
            bool found = false;

            while (fgets(line, sizeof(line), file)) {
                if (strstr(line, word) != nullptr) {
                    found = true;
                    break;
                }
            }

            fclose(file);

            if (found) {
                std::cout << "Word '" << word << "' found in file: " << filePath << std::endl;
            }
        }
    } while (_findnext(handle, &fileinfo) == 0);

    _findclose(handle);
}

int main() {
    char path[256];
    char mask[64];
    char word[128];

    std::cout << "Enter the folder path: ";
    std::cin.getline(path, sizeof(path));

    std::cout << "Enter file mask (for example, *.txt): ";
    std::cin.getline(mask, sizeof(mask));

    std::cout << "Enter the word to search for: ";
    std::cin.getline(word, sizeof(word));

    searchFiles(path, mask, word);

    return 0;
}
