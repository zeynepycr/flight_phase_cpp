#include "flight_phase_monitor.hpp"
#include <gtest/gtest.h>

inline FlightSensorSample createSample(
    int altitude, int airspeed, float vertical_speed, 
    float pitch, bool autopilot = true, bool sensor_ok = true
) {
    return FlightSensorSample{
        altitude, airspeed, vertical_speed, pitch, autopilot, sensor_ok
    };
}

// Test FAULT when sensor health is not ok
TEST(FaultTest, FaultWhenSensorHealthNotOk) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with sensor fault
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 500, 0.0f, 0.0f, true, false));
    }
    
    // THEN should be FAULT
    EXPECT_EQ(phase, FlightPhase::FAULT);
}

// Test FAULT overrides valid cruise condition
TEST(FaultTest, FaultOverridesValidCruiseCondition) {
    // GIVEN a monitor with valid cruise samples
    FlightPhaseMonitor monitor;
    for (int i = 0; i < 4; ++i) {
        monitor.update(createSample(35000, 900, 0.0f, 0.0f, true, true));
    }
    
    // WHEN one sample has sensor fault
    FlightPhase phase = monitor.update(createSample(35000, 900, 0.0f, 0.0f, true, false));
    
    // THEN should be FAULT
    EXPECT_EQ(phase, FlightPhase::FAULT);
}

// Test FAULT when no phase matches
TEST(FaultTest, FaultWhenNoPhaseMatches) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with conditions that don't match any phase
    // (altitude between descent and approach, not descending enough)
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(2000, 300, -0.5f, 0.0f));
    }
    
    // THEN should be FAULT
    EXPECT_EQ(phase, FlightPhase::FAULT);
}

// Test INVALID_INPUT when altitude is negative
TEST(FaultTest, InvalidInputWhenAltitudeNegative) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with negative altitude
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(-100, 500, 0.0f, 0.0f));
    }
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test INVALID_INPUT when altitude exceeds maximum
TEST(FaultTest, InvalidInputWhenAltitudeExceedsMaximum) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with excessive altitude
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(50000, 500, 0.0f, 0.0f));
    }
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test INVALID_INPUT when airspeed is negative
TEST(FaultTest, InvalidInputWhenAirspeedNegative) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with negative airspeed
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, -50, 0.0f, 0.0f));
    }
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test INVALID_INPUT when airspeed exceeds maximum
TEST(FaultTest, InvalidInputWhenAirspeedExceedsMaximum) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with excessive airspeed
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 1500, 0.0f, 0.0f));
    }
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test INVALID_INPUT when vertical speed too negative
TEST(FaultTest, InvalidInputWhenVerticalSpeedTooNegative) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with excessive negative vertical speed
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 500, -60.0f, 0.0f));
    }
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test INVALID_INPUT when vertical speed too positive
TEST(FaultTest, InvalidInputWhenVerticalSpeedTooPositive) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with excessive positive vertical speed
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(5000, 500, 60.0f, 10.0f));
    }
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test INVALID_INPUT when pitch too negative
TEST(FaultTest, InvalidInputWhenPitchTooNegative) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with excessive negative pitch
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 500, 0.0f, -100.0f));
    }
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test INVALID_INPUT when pitch too positive
TEST(FaultTest, InvalidInputWhenPitchTooPositive) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with excessive positive pitch
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(5000, 500, 5.0f, 95.0f));
    }
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test INVALID_INPUT overrides sensor fault (higher priority)
TEST(FaultTest, InvalidInputOverridesSensorFault) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN updating with both invalid input and sensor fault
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(-500, 500, 0.0f, 0.0f, true, false));
    }
    
    // THEN should be INVALID_INPUT (higher priority)
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test one invalid sample in history causes INVALID_INPUT
TEST(FaultTest, OneInvalidSampleCausesInvalidInput) {
    // GIVEN a monitor with valid samples
    FlightPhaseMonitor monitor;
    for (int i = 0; i < 4; ++i) {
        monitor.update(createSample(10000, 500, 0.0f, 0.0f));
    }
    
    // WHEN adding one invalid sample
    FlightPhase phase = monitor.update(createSample(50000, 500, 0.0f, 0.0f));
    
    // THEN should be INVALID_INPUT
    EXPECT_EQ(phase, FlightPhase::INVALID_INPUT);
}

// Test FAULT for ambiguous state
TEST(FaultTest, FaultForAmbiguousState) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN at low altitude but not descending enough for approach
    FlightPhase phase = FlightPhase::GROUND;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(800, 200, -0.5f, 0.0f));
    }
    
    // THEN should be FAULT
    EXPECT_EQ(phase, FlightPhase::FAULT);
}