#pragma once
#include <queue>
#include <condition_variable>
#define MAX_Q_SIZE 1024

template<typename T>
class BlockingQueue {
private:
    std::queue<T> q_;
    std::mutex mtx_;
    std::condition_variable cv_not_empty_;
    std::condition_variable cv_not_full_;
    bool finished = false;
    size_t maxSize = MAX_Q_SIZE;
public:
    BlockingQueue() = default;
    // no copy
    BlockingQueue(const BlockingQueue&) = delete;
    BlockingQueue& operator=(const BlockingQueue&) = delete;
    void push(T item);
    bool pop(T& item);
    void setFin();
};