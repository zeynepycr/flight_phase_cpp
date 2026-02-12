#include "flight_phase_monitor.hpp"
#include <gtest/gtest.h>

// Helper function to create a valid sample
inline FlightSensorSample createSample(
    int altitude, int airspeed, float vertical_speed, 
    float pitch, bool autopilot = true, bool sensor_ok = true
) {
    return FlightSensorSample{
        altitude, airspeed, vertical_speed, pitch, autopilot, sensor_ok
    };
}

// Test GROUND phase detection
TEST(NominalTest, DetectsGroundPhase) {
    // GIVEN a monitor with ground samples
    FlightPhaseMonitor monitor;
    
    // WHEN updating with low altitude and low speed samples
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10, 30, 0.0f, 0.0f));
    }
    
    // THEN phase should be GROUND
    EXPECT_EQ(phase, FlightPhase::GROUND);
}

// Test TAKEOFF phase detection
TEST(NominalTest, DetectsTakeoffPhase) {
    // GIVEN a monitor with takeoff samples
    FlightPhaseMonitor monitor;
    
    // WHEN updating with low altitude, climbing, nose up samples
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(200, 150, 5.0f, 15.0f));
    }
    
    // THEN phase should be TAKEOFF
    EXPECT_EQ(phase, FlightPhase::TAKEOFF);
}

// Test CLIMB phase detection
TEST(NominalTest, DetectsClimbPhase) {
    // GIVEN a monitor with climb samples
    FlightPhaseMonitor monitor;
    
    // WHEN updating with climbing samples
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(5000, 300, 8.0f, 5.0f));
    }
    
    // THEN phase should be CLIMB
    EXPECT_EQ(phase, FlightPhase::CLIMB);
}

// Test CRUISE phase detection
TEST(NominalTest, DetectsCruisePhase) {
    // GIVEN a monitor with cruise samples
    FlightPhaseMonitor monitor;
    
    // WHEN updating with level flight at altitude samples
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 850, 0.0f, 0.0f));
    }
    
    // THEN phase should be CRUISE
    EXPECT_EQ(phase, FlightPhase::CRUISE);
}

// Test DESCENT phase detection
TEST(NominalTest, DetectsDescentPhase) {
    // GIVEN a monitor with descent samples
    FlightPhaseMonitor monitor;
    
    // WHEN updating with descending samples
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(8000, 450, -5.0f, -3.0f));
    }
    
    // THEN phase should be DESCENT
    EXPECT_EQ(phase, FlightPhase::DESCENT);
}

// Test APPROACH phase detection
TEST(NominalTest, DetectsApproachPhase) {
    // GIVEN a monitor with approach samples
    FlightPhaseMonitor monitor;
    
    // WHEN updating with low altitude descending samples
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(500, 200, -3.0f, -2.0f));
    }
    
    // THEN phase should be APPROACH
    EXPECT_EQ(phase, FlightPhase::APPROACH);
}

// Test phase determination with single sample
TEST(NominalTest, WorksWithSingleSample) {
    // GIVEN a monitor with one sample
    FlightPhaseMonitor monitor;
    
    // WHEN updating once
    FlightPhase phase = monitor.update(createSample(10, 30, 0.0f, 0.0f));
    
    // THEN phase should be determined correctly
    EXPECT_EQ(phase, FlightPhase::GROUND);
}

// Test averaging behavior
TEST(NominalTest, AveragesMultipleSamples) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with samples that average to cruise
    // Sample 1: slight climb
    monitor.update(createSample(10000, 850, 0.5f, 0.5f));
    // Sample 2: slight descent
    monitor.update(createSample(10000, 850, -0.5f, -0.5f));
    // Sample 3-5: level
    monitor.update(createSample(10000, 850, 0.0f, 0.0f));
    monitor.update(createSample(10000, 850, 0.0f, 0.0f));
    FlightPhase phase = monitor.update(createSample(10000, 850, 0.0f, 0.0f));
    
    // THEN average vertical speed should be near 0, resulting in CRUISE
    EXPECT_EQ(phase, FlightPhase::CRUISE);
}

// Test phase transition from ground to takeoff
TEST(NominalTest, TransitionsFromGroundToTakeoff) {
    // GIVEN a monitor starting on ground
    FlightPhaseMonitor monitor;
    for (int i = 0; i < 5; ++i) {
        monitor.update(createSample(10, 30, 0.0f, 0.0f));
    }
    
    // WHEN transitioning to takeoff
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(200, 150, 5.0f, 15.0f));
    }
    
    // THEN phase should become TAKEOFF
    EXPECT_EQ(phase, FlightPhase::TAKEOFF);
}

// Test phase transition from climb to cruise
TEST(NominalTest, TransitionsFromClimbToCruise) {
    // GIVEN a monitor in climb
    FlightPhaseMonitor monitor;
    for (int i = 0; i < 5; ++i) {
        monitor.update(createSample(5000, 500, 8.0f, 5.0f));
    }
    
    // WHEN leveling off at cruise altitude
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 850, 0.0f, 0.0f));
    }
    
    // THEN phase should become CRUISE
    EXPECT_EQ(phase, FlightPhase::CRUISE);
}