#include <iostream>
#include <filesystem>
#include <string>
#include <fileapi.h>
#include <windows.h>
#include <vector>

using namespace std;
namespace fs = filesystem;

fs::path temp_path = getenv("TEMP");
vector<fs::path> files_to_delete; 
vector<fs::path> folders_to_delete; 
int files_size;

string convert_size(auto bytes) {
    const string units[10] = {"B", "KB", "MB", "GB", "TB"};
    double size = bytes;
    int i = 0;
    while (size >= 1024 && i < 4) {
        size /= 1024;
        i++;
    }
    char buffer[50];
    snprintf(buffer, sizeof(buffer), "%.2f %s", size, units[i].c_str());
    return buffer;
}

int main() {
    cout << "Scanning " << temp_path.string() << " ..." << "\n";
    auto options = fs::directory_options::skip_permission_denied;
    try {
        for (const auto & entry : fs::recursive_directory_iterator(temp_path, options)) {
            if (entry.is_regular_file()) {
                HANDLE t = CreateFileW(entry.path().c_str(), 0, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
                if (t != INVALID_HANDLE_VALUE) {
                    if (fs::last_write_time(entry) < fs::file_time_type::clock::now() - std::chrono::days(30)) {
                        files_to_delete.push_back(entry.path());
                        files_size += entry.file_size();
                    }
                    CloseHandle(t);
                }
            } else if (entry.is_directory() && fs::is_empty(entry)) {
                folders_to_delete.push_back(entry.path());
            }
        }
    } catch (const fs::filesystem_error& error) {
        cout << "Can't access " << temp_path << " :" << error.what() << "\n";
    }
    cout << convert_size(files_size) << " will be freed" << "\n";
    cout << "Files to delete: " << "\n";
    for (fs::path file : files_to_delete) {
        cout << file.string() << "\n";
    }
    for (fs::path folder : folders_to_delete) {
        cout << folder.string() << "\n";
    }
    cout << "Proceed ? y/n : ";
    char userinput;
    if (scanf("%c", &userinput) == 1 && userinput == 'y') {
        error_code ec;
        for (const auto & file : files_to_delete) {
            fs::remove(file, ec);
        }
        for (const auto & folder : folders_to_delete) {
            fs::remove(folder, ec);
        }
    } else {
        cout << "User aborted, exiting program...";
    }
}