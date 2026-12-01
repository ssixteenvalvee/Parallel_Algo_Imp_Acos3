#pragma once
#include "blockq.hpp"
#include <string>

class Filter {
private:
    BlockingQueue<std::string>& inQ;
    BlockingQueue<std::pair<char, std::string>>& outQ;
public:
    Filter(BlockingQueue<std::string>& in, BlockingQueue<std::pair<char, std::string>>& out);
    void run();
};