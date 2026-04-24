# Filter Algorithms

A collection of commonly used digital filter algorithms implemented in C++.

## Features

- **Header-only friendly**: Easy to integrate into your project
- **Modern C++11**: Clean, efficient implementation
- **Well documented**: Each algorithm includes usage examples
- **Unit tested**: Comprehensive test coverage
- **Zero dependencies**: No external libraries required

## Implemented Filters

### 1. Kalman Filter (卡尔曼滤波)
- Standard multi-dimensional Kalman filter
- Simplified 1D version for single signal processing
- Optimal estimation for linear systems with Gaussian noise

### 2. Moving Average Filters (移动平均滤波)
- Simple Moving Average (SMA)
- Weighted Moving Average (WMA)
- Exponential Moving Average (EMA)

### 3. Low Pass Filters (低通滤波)
- First-order low pass filter
- Second-order Butterworth low pass filter

### 4. Median Filters (中值滤波)
- Standard median filter
- Adaptive median filter

## Quick Start

### Build

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Usage Example

```cpp
#include "filter/low_pass.h"
#include <iostream>

int main() {
    // Create a low pass filter with 10Hz cutoff at 100Hz sample rate
    filter::LowPassFilter1 lpf;
    lpf.setCutoffFrequency(10.0, 100.0);

    // Process some data
    double noisy_input = 1.0;
    double filtered_output = lpf.process(noisy_input);

    std::cout << "Filtered: " << filtered_output << std::endl;
    return 0;
}
```

## Running Examples

After building:

```bash
./examples/example_kalman
./examples/example_moving_average
./examples/example_low_pass
./examples/example_median
./examples/example_comparison
```

## Running Tests

```bash
cd build
cmake .. -DBUILD_TESTS=ON
ctest
```

## Project Structure

```
filter-algorithms/
├── include/filter/      # Header files
│   ├── filter_base.h    # Base classes
│   ├── kalman.h
│   ├── moving_average.h
│   ├── low_pass.h
│   └── median_filter.h
├── src/                 # Implementation files
├── examples/            # Usage examples
├── tests/               # Unit tests
└── docs/                # Documentation
```

## Algorithm Selection Guide

| Scenario | Recommended Filter |
|----------|-------------------|
| Gaussian noise | Kalman, Low Pass, Moving Average |
| Impulse/salt-pepper noise | Median Filter |
| High frequency noise | Low Pass Filter |
| Real-time state estimation | Kalman Filter |
| Simple smoothing | Exponential Moving Average |

## License

MIT License - See LICENSE file for details

## Contributing

Contributions are welcome! Please feel free to submit issues or pull requests.
