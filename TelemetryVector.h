#pragma once

#include <cstring>
#include <utility>
#include <stdexcept>
#include <iostream>

struct TelemetryEvent {
    double timestamp;
    double value;
    int sensorId;

    TelemetryEvent() : timestamp(0), value(0), sensorId(0) {}
    TelemetryEvent(double ts, double val, int id)
        : timestamp(ts), value(val), sensorId(id) {}
};

class TelemetryVector {
private:
    TelemetryEvent* data;
    size_t size;
    size_t capacity;
    size_t allocationCount;

    void reallocate(size_t newCapacity);
    void grow();

public:
    TelemetryVector();
    ~TelemetryVector();

    // Rule of Five
    TelemetryVector(const TelemetryVector& other);
    TelemetryVector(TelemetryVector&& other) noexcept;
    TelemetryVector& operator=(const TelemetryVector& other);

    // Core vector operations
    void push_back(const TelemetryEvent& event);
    void push_back(TelemetryEvent&& event);
    void pop_back();

    template<typename... Args>
    void emplace_back(Args&&... args);

    TelemetryEvent& operator[](size_t index);
    const TelemetryEvent& operator[](size_t index) const;

    size_t getSize() const { return size; }
    size_t getCapacity() const { return capacity; }
    size_t getAllocationCount() const { return allocationCount; }

    void reserve(size_t newCapacity);
    void clear();

    bool empty() const { return size == 0; }

    class Iterator {
    private:
        TelemetryEvent* ptr;
    public:
        Iterator(TelemetryEvent* p) : ptr(p) {}
        TelemetryEvent& operator*() { return *ptr; }
        TelemetryEvent* operator->() { return ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const Iterator& other) const { return ptr != other.ptr; }
    };

    Iterator begin() { return Iterator(data); }
    Iterator end() { return Iterator(data + size); }
};

template<typename... Args>
void TelemetryVector::emplace_back(Args&&... args) {
    if (size >= capacity) {
        grow();
    }
    new (data + size) TelemetryEvent(std::forward<Args>(args)...);
    ++size;
}