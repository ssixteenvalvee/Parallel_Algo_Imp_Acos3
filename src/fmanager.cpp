#include "fmanager.hpp"
#include <unordered_map>
#include <string>
#include <mutex>
#include <filesystem>

using std::string, std::pair, std::ofstream, std::mutex;
namespace fs = std::filesystem;

std::pair<std::ofstream&, std::mutex&> FileManager::getFile(string s) { // return references
    string filename = s + ".txt";
    std::lock_guard<mutex> lock(this->on_this_mutex);
    if (this->files.find(s) == this->files.end()) {
        fs::path filepath = CONTACTS_PATH / filename; // contacts path in fmanager.hpp
        this->files.try_emplace(s, filepath);
        this->mutexes.try_emplace(s); // мьютексы нельзя копировать и присваивать, поэтому с помощью try_emplace можно создать его прямо в мапе
        // не задействуя другие области памяти.
        // try_emplace принимает аргументы для конструктора по сути и создаёт прямо в мапе, без копирования и присваивания. профит.
        return {this->files[s], this->mutexes[s]};
    }
    return {this->files[s], this->mutexes[s]};
    // here, the lock_guard should call the destructor
}

FileManager::~FileManager() {
    for (auto& key_value : this->files) {
        key_value.second.close();
    }
}