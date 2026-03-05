# TelemetryVector: Custom Vector Implementation

This project implements a custom vector class, `TelemetryVector`, designed to store `TelemetryEvent` objects efficiently. It mimics the behavior of `std::vector` but with manual memory management and placement new for performance.

## Features

- **Dynamic Array**: Automatically resizes as elements are added.
- **Rule of Five**: Supports copy and move semantics.
- **Emplace Back**: Efficient in-place construction of elements.
- **Iterators**: Basic iterator support for range-based loops.
- **Benchmarks**: Compare performance against `std::vector`.

## Structure

- [`TelemetryVector.h`](TelemetryVector.h): Header file defining the `TelemetryVector` class and `TelemetryEvent` struct.
- [`TelemetryVector.cpp`](TelemetryVector.cpp): Implementation of the vector methods.
- [`benchmarks.cpp`](benchmarks.cpp): Benchmarking code to compare with `std::vector`.

## Building and Running

Compile the project using a C++ compiler (e.g., g++). Ensure C++11 or later is supported.

### Compile Benchmarks

```bash
g++ -std=c++11 benchmarks.cpp TelemetryVector.cpp -o benchmarks
```

### Run Benchmarks

```bash
./benchmarks
```

This will output performance metrics for inserting 1,000,000 `TelemetryEvent` objects into both `TelemetryVector` and `std::vector`.

## Example Usage

```cpp
#include "TelemetryVector.h"

int main() {
    TelemetryVector tv;
    tv.emplace_back(1.0, 2.5, 42);
    tv.emplace_back(2.0, 3.0, 43);
    
    for (auto& event : tv) {
        std::cout << "Timestamp: " << event.timestamp << std::endl;
    }
    
    return 0;
}
```

## Notes

- Memory is managed manually using `new` and `delete[]` with placement new.
- Allocation count is tracked for performance analysis.
- Not thread-safe; use appropriate synchronization for multi-threaded environments.