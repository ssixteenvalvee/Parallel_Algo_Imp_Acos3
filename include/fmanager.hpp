#pragma once
#include <unordered_map>
#include <fstream>
#include <mutex>

class FileManager {
private:
    std::unordered_map<char, std::ofstream> files;
    std::unordered_map<char, std::mutex>  mutexes;
    std::mutex on_map_mutex;
public:
    std::pair<std::ofstream, std::mutex> getFile();
    ~FileManager();
};