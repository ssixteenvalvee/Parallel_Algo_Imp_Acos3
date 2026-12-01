#pragma once
#include <deque>
#include <condition_variable>
#define MAX_Q_SIZE 1024

template<typename T>
class BlockingQueue {
private:
    std::deque<T> dq_;
    std::mutex mtx_;
    std::condition_variable cv_not_full; // if full - producer sleeps.
    std::condition_variable cv_not_empty; // if empty - consumer sleeps
    bool finished = false;
    size_t maxSize = MAX_Q_SIZE;
public:
    BlockingQueue() = default;
    // no copy
    BlockingQueue(const BlockingQueue&) = delete;
    BlockingQueue& operator=(const BlockingQueue&) = delete;
    void push(T item) {
        std::unique_lock<std::mutex> lock(this->mtx_);
        cv_full.wait(lock, [this] { // condition_variable is like an alarm. It just rings. And lambda says when it is should ring.
            return (dq_.size() < maxSize && finished == false);
        }) // so, if deque's empty, the consumer will w
        if (finished) return;
        dq_.push_back(item);
        cv_empty.notify_one(); // if some thread is stuck when deque was empty, we'll notify it that it is not now.
    }
    bool pop(T& item);
    void setFin();
};