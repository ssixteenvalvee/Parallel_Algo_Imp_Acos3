#pragma once
#include <unordered_map>
#include <fstream>
#include <mutex>
#include <string>
#include <filesystem>

inline std::filesystem::path CONTACTS_PATH = "contacts_sorted";

class FileManager {
private:
    std::unordered_map<std::string, std::ofstream> files;
    std::unordered_map<std::string, std::mutex> mutexes;
    std::mutex on_this_mutex;
public:
    FileManager() = default;
    std::pair<std::ofstream&, std::mutex&> getFile(std::string s); // by surname
    ~FileManager();
};