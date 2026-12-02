#include "producer.hpp"
#include "blockq.hpp"
#include <filesystem>
#include <string>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;
using std::string, std::cerr, std::endl;

Producer::Producer(const fs::path rawDataPath, BlockingQueue<string>& q) : rd_path(rawDataPath), Q1(q) {}

void Producer::run() {
    std::ifstream ifs(this->rd_path);
    if (!ifs.is_open()) {
        cerr << "[PROD] Could not open the file: " << this->rd_path.string() << endl;
        this->Q1.setFin();
        return;
    }
    string line;
    while (getline(ifs, line)) {
        this->Q1.push(std::move(line));
    }
    this->Q1.setFin();
    return;
}