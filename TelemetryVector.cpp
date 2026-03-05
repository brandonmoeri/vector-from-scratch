#include "TelemetryVector.h"
#include <algorithm>

TelemetryVector::TelemetryVector()
    : data(nullptr), size(0), capacity(0), allocationCount(0) {
}

TelemetryVector::~TelemetryVector() {
    clear();
    if (data) {
        delete[] reinterpret_cast<char*>(data);
    }
}

TelemetryVector::TelemetryVector(const TelemetryVector& other)
    : data(nullptr), size(0), capacity(0), allocationCount(0) {
    reserve(other.size);
    for (size_t i = 0; i < other.size; ++i) {
        push_back(other.data[i]);
    }
}

TelemetryVector::TelemetryVector(TelemetryVector&& other) noexcept
    : data(other.data), size(other.size), capacity(other.capacity),
      allocationCount(other.allocationCount) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

TelemetryVector& TelemetryVector::operator=(const TelemetryVector& other) {
    if (this != &other) {
        clear();
        reserve(other.size);
        for (size_t i = 0; i < other.size; ++i) {
            push_back(other.data[i]);
        }
    }
    return *this;
}

void TelemetryVector::reallocate(size_t newCapacity) {
    if (newCapacity < size) {
        throw std::invalid_argument("New capacity must be >= size");
    }

    TelemetryEvent* newData = reinterpret_cast<TelemetryEvent*>(
        new char[newCapacity * sizeof(TelemetryEvent)]
    );

    // Move existing elements
    for (size_t i = 0; i < size; ++i) {
        new (newData + i) TelemetryEvent(std::move(data[i]));
        data[i].~TelemetryEvent();
    }

    if (data) {
        delete[] reinterpret_cast<char*>(data);
    }

    data = newData;
    capacity = newCapacity;
    ++allocationCount;
}

void TelemetryVector::grow() {
    size_t newCapacity = (capacity == 0) ? 1 : (capacity * 2);
    reallocate(newCapacity);
}

void TelemetryVector::push_back(const TelemetryEvent& event) {
    if (size >= capacity) {
        grow();
    }
    new (data + size) TelemetryEvent(event);
    ++size;
}

void TelemetryVector::push_back(TelemetryEvent&& event) {
    if (size >= capacity) {
        grow();
    }
    new (data + size) TelemetryEvent(std::move(event));
    ++size;
}

void TelemetryVector::pop_back() {
    if (size == 0) {
        throw std::out_of_range("Cannot pop from empty vector");
    }
    data[--size].~TelemetryEvent();
}

TelemetryEvent& TelemetryVector::operator[](size_t index) {
    if (index >= size) {
        throw std::out_of_range("Index out of bounds");
    }
    return data[index];
}

const TelemetryEvent& TelemetryVector::operator[](size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Index out of bounds");
    }
    return data[index];
}

void TelemetryVector::reserve(size_t newCapacity) {
    if (newCapacity > capacity) {
        reallocate(newCapacity);
    }
}

void TelemetryVector::clear() {
    for (size_t i = 0; i < size; ++i) {
        data[i].~TelemetryEvent();
    }
    size = 0;
}