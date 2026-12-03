#include "blockq.hpp"
#include "fmanager.hpp"
#include "writer.hpp"
#include <string>
#include <mutex>
#include <fstream>

using std::string, std::pair, std::mutex, std::ofstream;

Writer::Writer(BlockingQueue<std::pair<string, std::string>>& in, FileManager& file_manager) : inQ(in), fm(file_manager) {}

void Writer::run() {
    pair<string, string> kaboom;
    while (this->inQ.pop(kaboom)) {
        pair<ofstream&, mutex&> file_mutex = this->fm.getFile(kaboom.first);
        ofstream& out = file_mutex.first;
        mutex& mtx = file_mutex.second;
        std::lock_guard<std::mutex> lock(mtx);
        out << kaboom.second << std::endl;
        //lock.~lock_guard(); // по идее сам должен? // upd: да сам должен иначе вызывается еще раз и ломает все
    }
    /*
    if (this->active.fetch_sub(1) == 1)
        this->inQ.setFin();
    */
    return;
}