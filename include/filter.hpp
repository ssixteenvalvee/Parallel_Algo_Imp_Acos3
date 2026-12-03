#pragma once
#include "blockq.hpp"
#include <string>
#include <atomic>

class Filter {
private:
    BlockingQueue<std::string>& inQ;
    BlockingQueue<std::pair<std::string, std::string>>& outQ;
    std::atomic<int>& active;
public:
    Filter(BlockingQueue<std::string>& in, BlockingQueue<std::pair<std::string, std::string>>& out, std::atomic<int>& active_filters);
    void run();
    /*
    get data from inQ.
    process it
    put it into next blockq - outQ.
    */
};