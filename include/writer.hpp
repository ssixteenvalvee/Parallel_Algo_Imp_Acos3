#pragma once
#include "blockq.hpp"
#include "fmanager.hpp"
#include <filesystem>
#include <string>
#include <unordered_map>
#include <atomic>

class Writer {
private:
    BlockingQueue<std::pair<std::string, std::string>>& inQ;
    FileManager& fm;
    //std::atomic<int>& active;
public:
    Writer(BlockingQueue<std::pair<std::string, std::string>>& in, FileManager& file_manager);
    void run();
    /*
    take char and string to add
    give file manager char
    take filestream wo write
    take mutex to lock
    lock mutex
    write
    unlock
    happy
    repeat
    */
};