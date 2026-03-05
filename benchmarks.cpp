#include "TelemetryVector.h"
#include <vector>
#include <chrono>
#include <iostream>
#include <iomanip>

void benchmarkTelemetryVector() {
    std::cout << "\n=== TelemetryVector Benchmark ===" << std::endl;

    auto start = std::chrono::high_resolution_clock::now();

    TelemetryVector tv;
    const size_t EVENT_COUNT = 1000000;

    for (size_t i = 0; i < EVENT_COUNT; ++i) {
        tv.emplace_back(static_cast<double>(i), i * 1.5, i % 100);
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Events inserted: " << tv.getSize() << std::endl;
    std::cout << "Final capacity: " << tv.getCapacity() << std::endl;
    std::cout << "Total allocations: " << tv.getAllocationCount() << std::endl;
    std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
    std::cout << "Memory used: " << (tv.getCapacity() * sizeof(TelemetryEvent)) / (1024 * 1024) << " MB" << std::endl;
}

void benchmarkStdVector() {
    std::cout << "\n=== std::vector Benchmark ===" << std::endl;

    auto start = std::chrono::high_resolution_clock::now();

    std::vector<TelemetryEvent> sv;
    const size_t EVENT_COUNT = 1000000;

    for (size_t i = 0; i < EVENT_COUNT; ++i) {
        sv.emplace_back(static_cast<double>(i), i * 1.5, i % 100);
    }

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "Events inserted: " << sv.size() << std::endl;
    std::cout << "Final capacity: " << sv.capacity() << std::endl;
    std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
    std::cout << "Memory used: " << (sv.capacity() * sizeof(TelemetryEvent)) / (1024 * 1024) << " MB" << std::endl;
}

int main() {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Telemetry Vector Benchmark - 10 Million Events\n";
    std::cout << "Event size: " << sizeof(TelemetryEvent) << " bytes\n";

    benchmarkTelemetryVector();
    benchmarkStdVector();

    return 0;
}