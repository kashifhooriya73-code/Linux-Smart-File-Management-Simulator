
#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <map>

using namespace std;
namespace fs = std::filesystem;

struct FileRecord {
    string name;
    string path;
    string extension;
    string category;
    uintmax_t size;
};

struct SimulatorRecord {
    string name;
    uintmax_t size;
    string category;
};

vector<FileRecord> scannedFiles;
vector<SimulatorRecord> simulatorFiles;

const uintmax_t STORAGE_CAPACITY = 1024ULL * 1024 * 1024;
const string DATA_FILE = "simulator_records.txt";

string getCategory(string extension) {
    for (char &c : extension)
        c = tolower(static_cast<unsigned char>(c));

    if (extension == ".pdf" || extension == ".doc" ||
        extension == ".docx" || extension == ".txt" ||
        extension == ".ppt" || extension == ".pptx")
        return "Documents";

    if (extension == ".jpg" || extension == ".jpeg" ||
        extension == ".png" || extension == ".gif" ||
        extension == ".bmp")
        return "Images";

    if (extension == ".mp4" || extension == ".mkv" ||
        extension == ".avi" || extension == ".mov")
        return "Videos";

    if (extension == ".mp3" || extension == ".wav" ||
        extension == ".aac" || extension == ".flac")
        return "Audio";

    return "Other";
}

void saveRecords() {
    ofstream file(DATA_FILE);

    for (const auto &record : simulatorFiles) {
        file << record.name << '\n'
             << record.size << '\n'
             << record.category << '\n';
    }
}

void loadRecords() {
    ifstream file(DATA_FILE);
    SimulatorRecord record;

    while (getline(file, record.name)) {
        string sizeText;

        if (!getline(file, sizeText) ||
            !getline(file, record.category))
            break;

        try {
            record.size = stoull(sizeText);
            simulatorFiles.push_back(record);
        } catch (...) {
            break;
        }
    }
}

void scanDirectory() {
    string directory;

    cout << "\nEnter Linux directory path to scan: ";
    getline(cin, directory);

    if (!fs::exists(directory) || !fs::is_directory(directory)) {
        cout << "\nInvalid directory path!\n";
        return;
    }

    scannedFiles.clear();
    uintmax_t totalSize = 0;

    cout << "\nScanning directory (read only)...\n";

    try {
        for (const auto &entry :
             fs::recursive_directory_iterator(
                 directory, fs::directory_options::skip_permission_denied)) {

            if (!entry.is_regular_file())
                continue;

            FileRecord record;
            record.name = entry.path().filename().string();
            record.path = entry.path().string();
            record.extension = entry.path().extension().string();
            record.category = getCategory(record.extension);
            record.size = entry.file_size();

            totalSize += record.size;
            scannedFiles.push_back(record);
        }
    } catch (const fs::filesystem_error &e) {
        cout << "Some files could not be accessed: " << e.what() << '\n';
    }

    cout << "\nScan completed successfully!\n";
    cout << "Files found: " << scannedFiles.size() << '\n';
    cout << "Total directory storage: "
         << fixed << setprecision(2)
         << totalSize / (1024.0 * 1024) << " MB\n";
}

void displayScannedFiles() {
    if (scannedFiles.empty()) {
        cout << "\nNo scanned files. Scan a directory first.\n";
        return;
    }

    cout << "\n========== SCANNED FILES ==========\n";

    for (size_t i = 0; i < scannedFiles.size(); i++) {
        cout << "\nFile " << i + 1
             << "\nName: " << scannedFiles[i].name
             << "\nPath: " << scannedFiles[i].path
             << "\nCategory: " << scannedFiles[i].category
             << "\nSize: " << scannedFiles[i].size << " bytes\n";
    }
}

void detectDuplicates() {
    if (scannedFiles.empty()) {
        cout << "\nPlease scan a directory first.\n";
        return;
    }

    bool found = false;

    cout << "\n========== POSSIBLE DUPLICATES ==========\n";

    for (size_t i = 0; i < scannedFiles.size(); i++) {
        for (size_t j = i + 1; j < scannedFiles.size(); j++) {
            if (scannedFiles[i].name == scannedFiles[j].name &&
                scannedFiles[i].size == scannedFiles[j].size) {

                cout << "\nPossible duplicate files:\n";
                cout << "File 1: " << scannedFiles[i].path << '\n';
                cout << "File 2: " << scannedFiles[j].path << '\n';
                cout << "Matching name and size: "
                     << scannedFiles[i].size << " bytes\n";

                found = true;
            }
        }
    }

    if (!found)
        cout << "No possible duplicates found.\n";

    cout << "\nNote: Matching names and sizes do not prove "
            "that file contents are identical.\n";
}

void viewCategories() {
    if (scannedFiles.empty()) {
        cout << "\nPlease scan a directory first.\n";
        return;
    }

    map<string, int> categories;

    for (const auto &file : scannedFiles)
        categories[file.category]++;

    cout << "\n========== FILE CATEGORIES ==========\n";

    for (const auto &item : categories)
        cout << left << setw(15) << item.first
             << ": " << item.second << " files\n";
}

void storageSummary() {
    uintmax_t used = 0;

    for (const auto &file : simulatorFiles)
        used += file.size;

    cout << "\n========== STORAGE SUMMARY ==========\n";
    cout << "Simulated capacity: 1 GB\n";
    cout << "Used storage: "
         << fixed << setprecision(2)
         << used / (1024.0 * 1024) << " MB\n";

    if (used >= STORAGE_CAPACITY) {
        cout << "Free storage: 0 MB\n";
        cout << "Warning: Storage limit reached!\n";
    } else {
        cout << "Free storage: "
             << (STORAGE_CAPACITY - used) / (1024.0 * 1024)
             << " MB\n";
    }
}

void addRecord() {
    SimulatorRecord record;

    cout << "\nEnter file name: ";
    getline(cin, record.name);

    cout << "Enter file size in bytes: ";
    if (!(cin >> record.size) || record.size == 0) {
        cout << "Invalid file size!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    record.category = getCategory(fs::path(record.name).extension().string());

    uintmax_t used = 0;
    for (const auto &file : simulatorFiles)
        used += file.size;

    if (record.size > STORAGE_CAPACITY - used) {
        cout << "Not enough simulated storage space!\n";
        return;
    }

    simulatorFiles.push_back(record);
    saveRecords();

    cout << "\nRecord added successfully!\n";
    cout << "Category: " << record.category << '\n';
}

void searchRecord() {
    string searchName;
    cout << "\nEnter file name to search: ";
    getline(cin, searchName);

    bool found = false;

    for (const auto &record : simulatorFiles) {
        if (record.name == searchName) {
            cout << "\nRecord found!\n";
            cout << "Name: " << record.name << '\n';
            cout << "Size: " << record.size << " bytes\n";
            cout << "Category: " << record.category << '\n';
            found = true;
        }
    }

    if (!found)
        cout << "\nRecord not found.\n";
}

void deleteRecord() {
    string deleteName;
    cout << "\nEnter file name to delete: ";
    getline(cin, deleteName);

    for (auto it = simulatorFiles.begin();
         it != simulatorFiles.end(); ++it) {

        if (it->name == deleteName) {
            simulatorFiles.erase(it);
            saveRecords();
            cout << "\nSimulator record deleted successfully!\n";
            cout << "The actual Linux file was not deleted.\n";
            return;
        }
    }

    cout << "\nRecord not found.\n";
}

void displayRecords() {
    cout << "\n========== SIMULATOR RECORDS ==========\n";

    if (simulatorFiles.empty()) {
        cout << "No records available.\n";
        return;
    }

    for (size_t i = 0; i < simulatorFiles.size(); i++) {
        cout << "\nRecord " << i + 1
             << "\nName: " << simulatorFiles[i].name
             << "\nSize: " << simulatorFiles[i].size << " bytes"
             << "\nCategory: " << simulatorFiles[i].category << '\n';
    }
}

void showMenu() {
    cout << "\n\n============================================\n";
    cout << "   LINUX SMART FILE MANAGEMENT SIMULATOR\n";
    cout << "============================================\n";
    cout << "1.  Scan Linux Directory (Read Only)\n";
    cout << "2.  Display Scanned Files\n";
    cout << "3.  Detect Possible Duplicates\n";
    cout << "4.  View File Categories\n";
    cout << "5.  View Storage Summary\n";
    cout << "6.  Add Simulator Record\n";
    cout << "7.  Search Simulator Record\n";
    cout << "8.  Delete Simulator Record\n";
    cout << "9.  Display All Simulator Records\n";
    cout << "10. Exit\n";
    cout << "============================================\n";
    cout << "Enter your choice: ";
}

int main() {
    loadRecords();

    int choice;

    do {
        showMenu();

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1: scanDirectory(); break;
            case 2: displayScannedFiles(); break;
            case 3: detectDuplicates(); break;
            case 4: viewCategories(); break;
            case 5: storageSummary(); break;
            case 6: addRecord(); break;
            case 7: searchRecord(); break;
            case 8: deleteRecord(); break;
            case 9: displayRecords(); break;
            case 10:
                saveRecords();
                cout << "\nThank you for using Smart File Manager!\n";
                break;
            default:
                cout << "\nInvalid choice! Please select 1-10.\n";
        }

    } while (choice != 10);

    return 0;
}

#include <iostream>
#include <vector>
#include <string>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <limits>
#include <map>

using namespace std;
namespace fs = std::filesystem;

