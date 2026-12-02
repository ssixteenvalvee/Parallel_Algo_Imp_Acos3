#pragma once
#include <filesystem>
#include "blockq.hpp"
#include <string>

class Producer {
private:
    std::filesystem::path rd_path;
    BlockingQueue<std::string>& Q1;
public:
    Producer(const std::filesystem::path rawDataPath, BlockingQueue<std::string>& q);
    void run();
    /*
    set filestream
    parse line-by-line
    store into queue (if it is not full)
    when nothing left to parse -> set q's finished-flag in true
    */
};