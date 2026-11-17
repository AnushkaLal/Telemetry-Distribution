#ifndef STRUCTURES_HPP
#define STRUCTURES_HPP
#include <deque>
#include <mutex>
#include <condition_variable>
#include <cstddef>
using namespace std;

template <typename T>
class BoundedQueue {
    deque<T> data;
    size_t capacity, peak{0}, blocked{0};
    bool closed{false};
    mutable mutex m;
    condition_variable notEmpty, notFull;
public:
    explicit BoundedQueue(size_t cap) : capacity(cap ? cap : 1) {}
    bool push(const T& value) {
        unique_lock<mutex> lock(m);
        if (data.size() >= capacity) ++blocked;
        notFull.wait(lock, [&]{ return data.size() < capacity || closed; });
        if (closed) return false;
        data.push_back(value);
        if (data.size() > peak) peak = data.size();
        notEmpty.notify_one();
        return true;
    }
    bool pop(T& value) {
        unique_lock<mutex> lock(m);
        notEmpty.wait(lock, [&]{ return !data.empty() || closed; });
        if (data.empty()) return false;
        value = move(data.front()); data.pop_front();
        notFull.notify_one();
        return true;
    }
    void close() { lock_guard<mutex> lock(m); closed = true; notEmpty.notify_all(); notFull.notify_all(); }
    size_t peakOccupancy() const { lock_guard<mutex> lock(m); return peak; }
    size_t blockedPushes() const { lock_guard<mutex> lock(m); return blocked; }
    size_t currentSize() const { lock_guard<mutex> lock(m); return data.size(); }
};
#endif
