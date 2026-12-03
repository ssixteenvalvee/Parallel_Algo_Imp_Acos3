#include <iostream>
#include <thread>
#include <vector>
#include <atomic>
#include "blockq.hpp"
#include "producer.hpp"
#include "filter.hpp"
#include "writer.hpp"
#include "fmanager.hpp"
#include <filesystem>

std::filesystem::path RAWDATA_PATH = "raw_data.txt"; 

int main() {
    BlockingQueue<std::string> q1; 
    BlockingQueue<std::pair<std::string, std::string>> q2;
    FileManager fm;


    const int NUM_FILTERS = 4;
    const int NUM_WRITERS = 2;
    std::atomic<int> active_filters(NUM_FILTERS);

    std::filesystem::create_directories(CONTACTS_PATH);
    Producer producer(RAWDATA_PATH, q1);
    
    std::vector<Filter> filters;
    for (int i = 0; i < NUM_FILTERS; ++i) {
        filters.emplace_back(q1, q2, active_filters);
    }

    std::vector<Writer> writers;
    for (int i = 0; i < NUM_WRITERS; ++i) {
        writers.emplace_back(q2, fm); 
    }

    std::vector<std::thread> threads;
    threads.emplace_back(&Producer::run, &producer);
    for (auto& f : filters) {
        threads.emplace_back(&Filter::run, &f);
    }
    for (auto& w : writers) {
        threads.emplace_back(&Writer::run, &w);
    }
    for (auto& t : threads) {
        t.join();
    }
    std::cout << "Success." << std::endl;
    return 0;
}