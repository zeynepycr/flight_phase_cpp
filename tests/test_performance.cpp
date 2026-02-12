#include "flight_phase_monitor.hpp"
#include <gtest/gtest.h>
#include <chrono>
#include <iostream>

inline FlightSensorSample createSample(
    int altitude, int airspeed, float vertical_speed, 
    float pitch, bool autopilot = true, bool sensor_ok = true
) {
    return FlightSensorSample{
        altitude, airspeed, vertical_speed, pitch, autopilot, sensor_ok
    };
}

// Test performance: 100,000 updates in under 100ms (strict local target)
TEST(PerformanceTest, Update100kUnder100ms) {
    // GIVEN a monitor and a representative sample
    FlightPhaseMonitor monitor;
    FlightSensorSample sample = createSample(10000, 850, 0.0f, 0.0f);
    
    const int iterations = 100000;
    const double max_time_ms = 100.0;  // Strict local requirement
    
    // WHEN executing 100k updates
    auto start = std::chrono::steady_clock::now();
    
    for (int i = 0; i < iterations; ++i) {
        monitor.update(sample);
    }
    
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double elapsed_ms = duration.count() / 1000.0;
    
    // Log performance
    std::cout << "\n[Performance] " << iterations << " updates in " 
              << elapsed_ms << "ms (avg: " 
              << (elapsed_ms / iterations * 1000.0) << "µs per update)\n";
    
    // THEN should complete in under 100ms (local strict requirement)
    // Note: CI environment allows up to 200ms due to variability
    EXPECT_LT(elapsed_ms, max_time_ms) 
        << "Local performance target violated: " << elapsed_ms 
        << "ms (target: <" << max_time_ms << "ms)";
}

// Test performance with varied samples
TEST(PerformanceTest, VariedSamples100k) {
    // GIVEN a monitor and varied samples
    FlightPhaseMonitor monitor;
    
    FlightSensorSample samples[] = {
        createSample(10, 30, 0.0f, 0.0f),         // GROUND
        createSample(200, 150, 5.0f, 15.0f),      // TAKEOFF
        createSample(5000, 300, 8.0f, 5.0f),      // CLIMB
        createSample(10000, 850, 0.0f, 0.0f),     // CRUISE
        createSample(8000, 450, -5.0f, -3.0f),    // DESCENT
        createSample(500, 200, -3.0f, -2.0f),     // APPROACH
        createSample(10000, 850, 0.0f, 0.0f, true, false),  // FAULT
        createSample(-100, 500, 0.0f, 0.0f),      // INVALID
    };
    const int num_samples = sizeof(samples) / sizeof(samples[0]);
    
    const int iterations = 100000;
    const double max_time_ms = 100.0;
    
    // WHEN cycling through different scenarios
    auto start = std::chrono::steady_clock::now();
    
    for (int i = 0; i < iterations; ++i) {
        monitor.update(samples[i % num_samples]);
    }
    
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double elapsed_ms = duration.count() / 1000.0;
    
    std::cout << "[Performance] " << iterations << " varied updates in " 
              << elapsed_ms << "ms\n";
    
    // THEN should complete in under 100ms
    EXPECT_LT(elapsed_ms, max_time_ms)
        << "Varied sample performance violated: " << elapsed_ms << "ms";
}

// Test performance with worst-case invalid input
TEST(PerformanceTest, InvalidInput100k) {
    // GIVEN a monitor and invalid sample
    FlightPhaseMonitor monitor;
    FlightSensorSample sample = createSample(50000, 500, 0.0f, 0.0f);  // Invalid
    
    const int iterations = 100000;
    const double max_time_ms = 100.0;
    
    // WHEN executing with invalid input
    auto start = std::chrono::steady_clock::now();
    
    for (int i = 0; i < iterations; ++i) {
        monitor.update(sample);
    }
    
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double elapsed_ms = duration.count() / 1000.0;
    
    std::cout << "[Performance] " << iterations << " invalid input updates in " 
              << elapsed_ms << "ms\n";
    
    // THEN should still meet performance requirement
    EXPECT_LT(elapsed_ms, max_time_ms)
        << "Invalid input performance violated: " << elapsed_ms << "ms";
}

// Test performance with sensor faults
TEST(PerformanceTest, SensorFault100k) {
    // GIVEN a monitor and fault sample
    FlightPhaseMonitor monitor;
    FlightSensorSample sample = createSample(10000, 850, 0.0f, 0.0f, true, false);
    
    const int iterations = 100000;
    const double max_time_ms = 100.0;
    
    // WHEN executing with sensor faults
    auto start = std::chrono::steady_clock::now();
    
    for (int i = 0; i < iterations; ++i) {
        monitor.update(sample);
    }
    
    auto end = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    double elapsed_ms = duration.count() / 1000.0;
    
    std::cout << "[Performance] " << iterations << " sensor fault updates in " 
              << elapsed_ms << "ms\n";
    
    // THEN should meet performance requirement
    EXPECT_LT(elapsed_ms, max_time_ms)
        << "Sensor fault performance violated: " << elapsed_ms << "ms";
}

// Test determinism: consistent timing across runs
TEST(PerformanceTest, DeterministicTiming) {
    // GIVEN a monitor and sample
    FlightSensorSample sample = createSample(10000, 850, 0.0f, 0.0f);
    
    const int iterations = 10000;
    const int num_runs = 5;
    double timings[num_runs];
    
    // WHEN running multiple batches
    for (int run = 0; run < num_runs; ++run) {
        FlightPhaseMonitor monitor;
        
        auto start = std::chrono::steady_clock::now();
        for (int i = 0; i < iterations; ++i) {
            monitor.update(sample);
        }
        auto end = std::chrono::steady_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        timings[run] = duration.count() / 1000.0;
    }
    
    // Calculate average and variance
    double avg = 0.0;
    for (int i = 0; i < num_runs; ++i) {
        avg += timings[i];
    }
    avg /= num_runs;
    
    double max_deviation = 0.0;
    for (int i = 0; i < num_runs; ++i) {
        double deviation = std::abs(timings[i] - avg);
        if (deviation > max_deviation) {
            max_deviation = deviation;
        }
    }
    
    std::cout << "[Performance] Determinism test - avg: " << avg 
              << "ms, max deviation: " << max_deviation << "ms\n";
    
    // THEN timing should be reasonably consistent (within 50% variance)
    double max_allowed_variance = avg * 0.5;
    EXPECT_LT(max_deviation, max_allowed_variance)
        << "Timing not deterministic enough: deviation " << max_deviation 
        << "ms from average " << avg << "ms";
}

// Test single update performance (should be well under 1ms)
TEST(PerformanceTest, SingleUpdateUnder1ms) {
    // GIVEN a monitor with some history
    FlightPhaseMonitor monitor;
    for (int i = 0; i < 4; ++i) {
        monitor.update(createSample(10000, 850, 0.0f, 0.0f));
    }
    
    FlightSensorSample sample = createSample(10000, 850, 0.0f, 0.0f);
    
    // WHEN measuring single update time
    auto start = std::chrono::steady_clock::now();
    monitor.update(sample);
    auto end = std::chrono::steady_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
    double elapsed_us = duration.count() / 1000.0;
    
    std::cout << "[Performance] Single update: " << elapsed_us << "µs\n";
    
    // THEN should be well under 1ms (1000µs)
    EXPECT_LT(elapsed_us, 1000.0)
        << "Single update too slow: " << elapsed_us << "µs";
}