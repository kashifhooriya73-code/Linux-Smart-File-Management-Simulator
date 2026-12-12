#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <cstdint>
#include <algorithm>
#include <iomanip>

using namespace std;
namespace fs = std::filesystem;

struct File {
    string name, path, category;
    uintmax_t size;
};

struct Record {
    string name, category;
    uintmax_t size;
};

const string DATA = "simulator_records.txt";
const uintmax_t CAPACITY = 1024ULL * 1024 * 1024;

string categoryOf(string ext) {
    transform(ext.begin(), ext.end(), ext.begin(), ::tolower);

    if (ext == ".pdf" || ext == ".doc" || ext == ".docx" ||
        ext == ".txt" || ext == ".ppt" || ext == ".pptx")
        return "Documents";
    if (ext == ".jpg" || ext == ".jpeg" || ext == ".png" ||
        ext == ".gif" || ext == ".bmp")
        return "Images";
    if (ext == ".mp4" || ext == ".mkv" || ext == ".avi" ||
        ext == ".mov")
        return "Videos";
    if (ext == ".mp3" || ext == ".wav" || ext == ".aac" ||
        ext == ".flac")
        return "Audio";
    return "Other";
}

vector<Record> loadRecords() {
    vector<Record> records;
    ifstream in(DATA);
    Record r;
    string sizeText;

    while (getline(in, r.name)) {
        if (!getline(in, sizeText) || !getline(in, r.category))
            break;
        try {
            r.size = stoull(sizeText);
            records.push_back(r);
        } catch (...) {
            break;
        }
    }
    return records;
}

void saveRecords(const vector<Record>& records) {
    ofstream out(DATA);
    for (const auto& r : records) {
        out << r.name << '\n' << r.size << '\n'
            << r.category << '\n';
    }
}

void quote(string s) {
    cout << '"';
    for (unsigned char c : s) {
        if (c == '"' || c == '\\') cout << '\\';
        if (c == '\n') cout << "\\n";
        else if (c == '\r') cout << "\\r";
        else cout << c;
    }
    cout << '"';
}

void printFile(const File& f) {
    cout << "{\"name\":"; quote(f.name);
    cout << ",\"path\":"; quote(f.path);
    cout << ",\"category\":"; quote(f.category);
    cout << ",\"size\":" << f.size << "}";
}

void printRecord(const Record& r) {
    cout << "{\"name\":"; quote(r.name);
    cout << ",\"category\":"; quote(r.category);
    cout << ",\"size\":" << r.size << "}";
}

vector<File> scan(const string& directory) {
    vector<File> files;

    if (!fs::exists(directory) || !fs::is_directory(directory))
        throw runtime_error("Invalid directory path.");

    for (const auto& entry : fs::recursive_directory_iterator(
             directory, fs::directory_options::skip_permission_denied)) {
        if (!entry.is_regular_file()) continue;

        File f;
        f.name = entry.path().filename().string();
        f.path = entry.path().string();
        f.category = categoryOf(entry.path().extension().string());
        f.size = entry.file_size();
        files.push_back(f);
    }
    return files;
}

int main(int argc, char* argv[]) {
    try {
        if (argc < 2) throw runtime_error("Missing command.");
        string cmd = argv[1];

        if (cmd == "scan") {
            if (argc < 3) throw runtime_error("Directory required.");
            auto files = scan(argv[2]);
            cout << "{\"files\":[";
            for (size_t i = 0; i < files.size(); ++i) {
                if (i) cout << ',';
                printFile(files[i]);
            }
            uintmax_t total = 0;
            for (const auto& f : files) total += f.size;
            cout << "],\"count\":" << files.size()
                 << ",\"total_size\":" << total << "}";
        }
        else if (cmd == "duplicates") {
            if (argc < 3) throw runtime_error("Directory required.");
            auto files = scan(argv[2]);
            cout << "{\"duplicates\":[";
            bool first = true;
            for (size_t i = 0; i < files.size(); ++i) {
                for (size_t j = i + 1; j < files.size(); ++j) {
                    if (files[i].name == files[j].name &&
                        files[i].size == files[j].size) {
                        if (!first) cout << ',';
                        first = false;
                        cout << "{\"file1\":";
                        printFile(files[i]);
                        cout << ",\"file2\":";
                        printFile(files[j]);
                        cout << "}";
                    }
                }
            }
            cout << "]}";
        }
        else if (cmd == "categories") {
            if (argc < 3) throw runtime_error("Directory required.");
            auto files = scan(argv[2]);
            map<string, int> counts;
            for (const auto& f : files) counts[f.category]++;
            cout << "{\"categories\":{";
            bool first = true;
            for (const auto& p : counts) {
                if (!first) cout << ',';
                first = false;
                quote(p.first);
                cout << ':' << p.second;
            }
            cout << "}}";
        }
        else if (cmd == "records") {
            auto records = loadRecords();
            cout << "{\"records\":[";
            for (size_t i = 0; i < records.size(); ++i) {
                if (i) cout << ',';
                printRecord(records[i]);
            }
            cout << "]}";
        }
        else if (cmd == "storage") {
            auto records = loadRecords();
            uintmax_t used = 0;
            for (const auto& r : records) used += r.size;
            cout << "{\"capacity\":" << CAPACITY
                 << ",\"used\":" << used
                 << ",\"free\":"
                 << (used >= CAPACITY ? 0 : CAPACITY - used)
                 << "}";
        }
        else if (cmd == "add") {
            if (argc < 4) throw runtime_error("Name and size required.");
            string name = argv[2];
            uintmax_t size = stoull(argv[3]);
            if (name.empty() || size == 0)
                throw runtime_error("Name and positive size required.");

            auto records = loadRecords();
            uintmax_t used = 0;
            for (const auto& r : records) used += r.size;
            if (used >= CAPACITY || size > CAPACITY - used)
                throw runtime_error("Not enough simulated storage.");

            records.push_back({name, categoryOf(fs::path(name).extension().string()), size});
            saveRecords(records);
            cout << "{\"success\":true}";
        }
        else if (cmd == "search") {
            if (argc < 3) throw runtime_error("Name required.");
            auto records = loadRecords();
            cout << "{\"records\":[";
            bool first = true;
            for (const auto& r : records) {
                if (r.name == argv[2]) {
                    if (!first) cout << ',';
                    first = false;
                    printRecord(r);
                }
            }
            cout << "]}";
        }
        else if (cmd == "delete") {
            if (argc < 3) throw runtime_error("Name required.");
            auto records = loadRecords();
            auto oldSize = records.size();
            records.erase(remove_if(records.begin(), records.end(),
                [&](const Record& r) { return r.name == argv[2]; }),
                records.end());
            saveRecords(records);
            cout << "{\"deleted\":" << oldSize - records.size() << "}";
        }
        else {
            throw runtime_error("Unknown command.");
        }
    }
    catch (const exception& e) {
        cout << "{\"error\":";
        quote(e.what());
        cout << "}";
        return 1;
    }
    return 0;
}
