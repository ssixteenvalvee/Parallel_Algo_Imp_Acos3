#pragma once
#include <queue>
#include <condition_variable>
#include <mutex>
#include <utility>
#define MAX_Q_SIZE 1024

template<typename T>
class BlockingQueue {
private:
    std::queue<T> q_;
    std::mutex mtx_;
    std::condition_variable cv_full; // if full - producer sleeps.
    std::condition_variable cv_empty; // if empty - consumer sleeps
    bool finished = false;
    size_t maxSize = MAX_Q_SIZE;
public:
    BlockingQueue() = default;
    // no copy
    BlockingQueue(const BlockingQueue&) = delete;
    BlockingQueue& operator=(const BlockingQueue&) = delete;
    void push(T item) {
        std::unique_lock<std::mutex> lock(this->mtx_);
        cv_full.wait(lock, [this] { // condition_variable is like an alarm. It just rings. And lambda says the condition when it is time to wake up the thread and lock mutex.
            return (this->q_.size() < this->maxSize || finished);
        }); // so, if queue's full, the producer-thread will wait
        if (finished) return;
        q_.push(std::move(item));
        cv_empty.notify_one(); // if some thread is stuck when queue was empty (consumer in this case), we notify it that it can take some new data.
    }
    // важно держать в голове, что то, что выше и то, что ниже, работают вообще обособленно друг от друга.
    // push использует только producer, pop - только consumer. В конкретных случаях.
    // condition_variable - единственный способ передачи информации и сигнала, что можно работать дальше для каждого из потоков по "обе стороны". (Prod <==> Cons)
    bool pop(T& item) {
        std::unique_lock<std::mutex> lock(this->mtx_);
        cv_empty.wait(lock, [this] {
            return (!this->q_.empty() || finished); // if q empty -> the consumer-thread will wait
        });
        if (this->q_.empty() && finished) return false;
        item = std::move(this->q_.front()); // !!! передаём по ссылке item, перезаписываем. Т.е. если дадим пустую строку, в неё запишется front from q
        /* 
        std::move give inner buffer pointer to item. So we do not copy the string.
        In case if item is int, double etc. it just making a copy.
        */
        this->q_.pop();
        cv_full.notify_one(); // if some thread (producer in this case) is waiting for free place to store new data -> we notify it about it.
        return true;
    }
    void setFin() {
        std::unique_lock<std::mutex> lock(this->mtx_);
        this->finished = true;
        this->cv_empty.notify_all();
        this->cv_full.notify_all(); // it is necessary to notify all conditional_variables to re-check the lambda-condition-functions, so some threads may wake up and continue their work. Or end it.
    }

};