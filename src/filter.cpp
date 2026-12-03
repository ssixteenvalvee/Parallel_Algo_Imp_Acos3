#include "filter.hpp"
#include "blockq.hpp"
#include <string>
#include <sstream>
#include <atomic>

using std::string;

Filter::Filter(BlockingQueue<std::string>& in, BlockingQueue<std::pair<string, std::string>>& out, std::atomic<int>& active_filters) : inQ(in), outQ(out), active(active_filters) {}

// the template is like Иванов;Иван;Иванович;+79001112233
// we sort by surname
// surname;name;middle_name;contact
void Filter::run() {
    string contact;
    while (this->inQ.pop(contact)) { // mutex && cv_empty
        if (contact.empty()) continue;
        std::string s = contact.substr(0, 2); 
        std::stringstream ss(contact);
        string sur, name, patronymic, phnum; // отчество это патронумик лол
        getline(ss, sur, ';');
        getline(ss, name, ';');
        getline(ss, patronymic, ';');
        getline(ss, phnum, ';');
        string result = "ФИО:" + sur + " " + name + " " + patronymic + "\nТел.: " + phnum + "\n";
        std::pair<string, string> toWriter = {s, result};
        this->outQ.push(toWriter); // mutex && cv_full
    }
    if (this->active.fetch_sub(1) == 1)
        this->outQ.setFin();
    return;
}