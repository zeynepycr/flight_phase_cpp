# Flight Phase Monitoring Component (FPMC) - C++

A deterministic, real-time safe flight phase monitoring system with sensor history analysis using a fixed-size circular buffer.

## System Overview

The Flight Phase Monitoring Component (FPMC) maintains a sliding window of recent sensor samples and determines the current flight phase based on averaged sensor trends. This approach simulates noise filtering and trend-based decision making used in real avionics systems.

### Key Features

- **Sensor History**: Maintains last 5 sensor samples in a fixed-size circular buffer
- **Trend-Based Detection**: Determines flight phase from averaged sensor values
- **Deterministic**: No dynamic memory allocation, predictable execution time
- **Real-Time Safe**: Designed for 50 Hz operation with <1ms execution target
- **Thread-Safe**: Safe for single-writer, single-reader scenarios

## System Inputs

Each sensor sample contains:

| Parameter | Type | Valid Range |
|-----------|------|-------------|
| altitude_m | int | 0 – 45,000 |
| airspeed_kmh | int | 0 – 1,000 |
| vertical_speed_mps | float | -50.0 – +50.0 |
| pitch_deg | float | -90.0 – +90.0 |
| autopilot_enabled | bool | true / false |
| sensor_health_ok | bool | true / false |

## System Outputs

The system returns exactly one flight phase:

- **GROUND**: Aircraft on ground (low altitude and low speed)
- **TAKEOFF**: Aircraft taking off (low altitude, climbing, nose up)
- **CLIMB**: Aircraft climbing to altitude
- **CRUISE**: Aircraft in level flight at cruising altitude
- **DESCENT**: Aircraft descending from altitude
- **APPROACH**: Aircraft on approach (low altitude, descending)
- **FAULT**: Sensor fault or indeterminate state
- **INVALID_INPUT**: Input parameters out of valid range

## Logic Priority

The evaluation follows strict priority ordering:

1. **Input Validation** (highest priority)
   - All samples in history must have valid parameters
   - Returns `INVALID_INPUT` if any validation fails

2. **Sensor Health Check**
   - All samples must have `sensor_health_ok == true`
   - Returns `FAULT` if any sample indicates sensor fault

3. **Average Computation**
   - Computes averages over all stored samples:
     - Average altitude
     - Average airspeed
     - Average vertical speed
     - Average pitch

4. **Flight Phase Determination** (evaluated in order)
   - GROUND: avg_altitude < 50m AND avg_airspeed < 60 km/h
   - TAKEOFF: avg_altitude < 500m AND avg_vertical_speed > +3.0 m/s AND avg_pitch > +8°
   - CLIMB: avg_vertical_speed > +2.0 m/s
   - CRUISE: -1.0 ≤ avg_vertical_speed ≤ +1.0 m/s AND avg_altitude > 3000m
   - DESCENT: avg_vertical_speed < -2.0 m/s AND avg_altitude > 1000m
   - APPROACH: avg_altitude ≤ 1000m AND avg_vertical_speed < -1.0 m/s
   - Otherwise: FAULT

## Circular Buffer Design

### Implementation Details

The `CircularBuffer` class is a critical component that provides:

#### Fixed-Capacity Storage
- Compile-time fixed capacity (no dynamic allocation)
- Uses `std::array<T, Capacity>` for storage
- Capacity = 5 for sensor history

#### Deterministic Behavior
- **Push Operation**: O(1) complexity
  - Adds element at head position
  - Advances head with modulo wrap-around
  - Overwrites oldest element when full
  
- **Indexing**: O(1) complexity
  - Index 0 = oldest element
  - Index (size-1) = newest element
  - Temporal order preserved

#### Memory Layout

```
Empty buffer:
  head=0, size=0
  [ - | - | - | - | - ]

After push(A):
  head=1, size=1
  [ A | - | - | - | - ]
   oldest

After push(B), push(C), push(D), push(E):
  head=0 (wrapped), size=5
  [ A | B | C | D | E ]
   oldest         newest

After push(F) (overwrites A):
  head=1, size=5
  [ F | B | C | D | E ]
       oldest     newest
```

#### Why This Design?

1. **No Dynamic Allocation**: Essential for real-time systems
   - Eliminates allocation time variability
   - Prevents heap fragmentation
   - Enables static analysis

2. **Deterministic Overwrite**: When buffer is full
   - Oldest sample automatically replaced
   - No error conditions to handle
   - Consistent behavior

3. **Temporal Order**: Index 0 always oldest
   - Simplifies averaging calculations
   - Intuitive for trend analysis
   - Makes testing straightforward

## Building the Project

### Prerequisites

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.14 or higher
- Git (for GoogleTest download)

### Build Steps

```bash
# Clone the repository
git clone <repository-url>
cd flight_phase_cpp

# Create build directory
mkdir build
cd build

# Configure
cmake -DCMAKE_BUILD_TYPE=Release ..

# Build
cmake --build . --config Release

# Run tests
ctest --output-on-failure --verbose
```

### Alternative: Direct test execution

```bash
cd build
./flight_phase_tests
```

### Running Specific Tests

```bash
# Run only buffer tests
./flight_phase_tests --gtest_filter="CircularBufferTest.*"

# Run only nominal tests
./flight_phase_tests --gtest_filter="NominalTest.*"

# Run only performance tests
./flight_phase_tests --gtest_filter="PerformanceTest.*"

# Run with verbose output
./flight_phase_tests --gtest_color=yes
```

## Performance Constraints

### Real-Time Requirements

- **Operating Frequency**: 50 Hz (one update every 20ms)
- **Target Execution Time**: ≤ 1ms per update
- **Mandatory Requirement**: 100,000 consecutive updates in < 100ms (local)
  - CI environment: < 200ms (due to virtualization overhead)

### Performance Measurement

Performance is measured using `std::chrono::steady_clock` for monotonic timing:

```cpp
auto start = std::chrono::steady_clock::now();
for (int i = 0; i < 100000; ++i) {
    monitor.update(sample);
}
auto end = std::chrono::steady_clock::now();
auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
```

### Typical Performance

On a modern x86-64 system:
- **Single update**: ~1-5 µs (microseconds)
- **100k updates**: ~10-30 ms
- **Average**: ~0.1-0.3 µs per update (3,000-10,000x faster than 1ms target)

## Testing Strategy

### Test Categories

1. **Circular Buffer Tests** (`test_buffer.cpp`): 14 tests
   - Push and size operations
   - Wrap-around correctness
   - Overwrite behavior
   - Indexing temporal order
   - Edge cases

2. **Nominal Tests** (`test_nominal.cpp`): 11 tests
   - All 8 flight phases
   - Phase transitions
   - Averaging behavior
   - Single sample operation

3. **Boundary Tests** (`test_boundaries.cpp`): 18 tests
   - Threshold exact values
   - Maximum/minimum valid inputs
   - Phase transition boundaries

4. **Fault Tests** (`test_faults.cpp`): 15 tests
   - Sensor health failures
   - Invalid input conditions
   - Priority ordering
   - Edge case faults

5. **Performance Tests** (`test_performance.cpp`): 6 tests
   - 100k update benchmarks
   - Varied sample patterns
   - Timing determinism
   - Single update latency

### Test Naming Convention

All tests follow GIVEN-WHEN-THEN structure:

```cpp
TEST(CategoryTest, DescriptiveName) {
    // GIVEN - Setup and preconditions
    FlightPhaseMonitor monitor;
    
    // WHEN - Action being tested
    FlightPhase phase = monitor.update(sample);
    
    // THEN - Expected outcome
    EXPECT_EQ(phase, FlightPhase::EXPECTED);
}
```

## CI/CD Pipeline

### GitHub Actions Workflow

The CI pipeline runs on every push and pull request:

1. **Checkout**: Clones the repository
2. **Install Dependencies**: Sets up build tools
3. **Configure**: Runs CMake in Release mode
4. **Build**: Compiles the project
5. **Test**: Runs all tests via CTest
6. **Performance Verification**: Explicitly checks performance constraints

### Quality Gates

Pipeline fails if:
- ❌ Compilation errors occur
- ❌ Any test fails
- ❌ Performance constraints violated

### Running CI Locally

Simulate CI environment:

```bash
# Clean build
rm -rf build
mkdir build && cd build

# Configure in Release mode
cmake -DCMAKE_BUILD_TYPE=Release ..

# Build
cmake --build . --config Release

# Run tests
ctest --output-on-failure

# Check performance explicitly
./flight_phase_tests --gtest_filter="PerformanceTest.*"
```

## Design Assumptions

### Memory Management
- **No Dynamic Allocation**: All memory allocated at compile-time or on stack
- **Fixed Capacity**: Circular buffer size (5) is compile-time constant
- **No Exceptions**: Exception-free code path in critical sections

### Thread Safety
- **Single Writer**: Only one thread should call `update()`
- **Single Reader**: Only one thread should call `evaluate()`
- **No Concurrent Access**: No mutex protection provided (not needed for avionics)

### Floating-Point Arithmetic
- **Tolerance-Based Comparison**: Uses 1e-6 tolerance for float comparisons
- **Averages**: Computed using float arithmetic (sufficient precision)
- **Platform**: Assumes IEEE 754 compliant floating-point

### Sensor Timing
- **Regular Intervals**: Assumes samples arrive at regular 50 Hz intervals
- **No Timestamps**: Samples not timestamped (uses arrival order)
- **History Window**: Fixed 5-sample window (0.1 second at 50 Hz)

## Project Structure

```
flight_phase_cpp/
├── include/
│   ├── model.hpp                  # Data structures and constants
│   ├── circular_buffer.hpp        # Fixed-size circular buffer
│   └── flight_phase_monitor.hpp   # Main monitor class
│
├── src/
│   └── flight_phase_monitor.cpp   # Implementation
│
├── tests/
│   ├── test_buffer.cpp            # CircularBuffer tests (14)
│   ├── test_nominal.cpp           # Nominal scenarios (11)
│   ├── test_boundaries.cpp        # Boundary conditions (18)
│   ├── test_faults.cpp            # Fault scenarios (15)
│   └── test_performance.cpp       # Performance tests (6)
│
├── .github/workflows/
│   └── ci.yml                     # CI/CD pipeline
│
├── CMakeLists.txt                 # Build configuration
└── README.md                      # This file
```

## Usage Example

```cpp
#include "flight_phase_monitor.hpp"

int main() {
    // Create monitor
    FlightPhaseMonitor monitor;
    
    // Create sensor sample
    FlightSensorSample sample{
        10000,      // altitude_m
        850,        // airspeed_kmh
        0.0f,       // vertical_speed_mps
        0.0f,       // pitch_deg
        true,       // autopilot_enabled
        true        // sensor_health_ok
    };
    
    // Update monitor (stores sample and evaluates phase)
    FlightPhase phase = monitor.update(sample);
    
    // Check result
    if (phase == FlightPhase::CRUISE) {
        // Aircraft is cruising
    }
    
    // Can also evaluate without updating
    phase = monitor.evaluate();
    
    return 0;
}
```

## Comparison with Python Version (Task 5)

### Similarities
- Same flight phase logic and thresholds
- Same priority ordering (validation → health → phase)
- Same 8 output phases
- Similar test coverage approach

### Key Differences

| Aspect | Python (Task 5) | C++ (Task 6) |
|--------|----------------|--------------|
| **Input** | Single sample | 5-sample history |
| **Processing** | Direct evaluation | Averaged trends |
| **Memory** | Stateless function | Stateful circular buffer |
| **Allocation** | Python manages | Zero dynamic allocation |
| **Complexity** | Simpler | More complex (buffer management) |
| **Performance** | ~0.6 µs | ~1-5 µs (due to averaging) |
| **Use Case** | Single-point check | Trend analysis |

### Why the C++ Version is More Complex

1. **Sensor History Management**: Must implement circular buffer
2. **Memory Safety**: Manual management without runtime support
3. **Averaging**: Additional computation over multiple samples
4. **State Management**: Monitor maintains internal state
5. **C++ Complexity**: More verbose than Python

### Why the C++ Version is More Realistic

1. **Noise Filtering**: Real systems use sensor fusion
2. **Trend Detection**: Catches gradual transitions
3. **Fault Tolerance**: Bad samples averaged out
4. **Certification**: Closer to DO-178C requirements
5. **Embedded Systems**: Typical of actual avionics code

## Common Issues and Solutions

### Build Issues

**Issue: CMake not found**
```bash
# Ubuntu/Debian
sudo apt-get install cmake

# macOS
brew install cmake
```

**Issue: Compiler not found**
```bash
# Ubuntu/Debian
sudo apt-get install build-essential g++

# macOS
xcode-select --install
```

### Test Failures

**Issue: Performance test fails in CI**
- CI environment is virtualized, slower than local
- CI tolerance: 200ms (vs 100ms local)
- Check logs for actual timing

**Issue: GoogleTest download fails**
- Requires internet connection
- Firewall may block git:// protocol
- CMake will retry automatically

## Contributing

### Code Style
- C++17 standard
- Use `const` wherever possible
- Prefer stack allocation
- Clear variable names
- Document complex logic

### Testing Requirements
- All new features need tests
- GIVEN-WHEN-THEN naming
- One test = one failure reason
- Tests must be deterministic

## License

This is an educational/internship project for Sky Remote Systems.

## Contact

For questions or issues, please contact your mentor or project supervisor.

---

**Last Updated**: February 11, 2025  
**Version**: 1.0.0  
**Author**: Intern Project - Sky Remote Systems Task 6