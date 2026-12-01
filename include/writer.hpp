#pragma once
#include "blockq.hpp"
#include "fmanager.hpp"
#include <filesystem>
#include <string>
#include <unordered_map>

class Writer {
private:
    BlockingQueue<std::pair<char, std::string>>& inQ;
    FileManager& fm;
public:
    Writer(BlockingQueue<std::pair<char, std::string>>& in, FileManager& file_manager);
    void run();
};