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

// Test GROUND phase at exact altitude threshold
TEST(BoundaryTest, GroundPhaseAtAltitudeThreshold) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN altitude is just below 50m threshold
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(49, 30, 0.0f, 0.0f));
    }
    
    // THEN should be GROUND
    EXPECT_EQ(phase, FlightPhase::GROUND);
}

// Test not GROUND when altitude at threshold
TEST(BoundaryTest, NotGroundWhenAltitudeAtThreshold) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN altitude is at 50m with high speed
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(50, 100, 0.0f, 0.0f));
    }
    
    // THEN should not be GROUND
    EXPECT_NE(phase, FlightPhase::GROUND);
}

// Test GROUND phase at exact airspeed threshold
TEST(BoundaryTest, GroundPhaseAtAirspeedThreshold) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN airspeed is just below 60 km/h
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(30, 59, 0.0f, 0.0f));
    }
    
    // THEN should be GROUND
    EXPECT_EQ(phase, FlightPhase::GROUND);
}

// Test TAKEOFF at altitude boundary
TEST(BoundaryTest, TakeoffAtAltitudeBoundary) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN altitude is just below 500m
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(499, 150, 4.0f, 10.0f));
    }
    
    // THEN should be TAKEOFF
    EXPECT_EQ(phase, FlightPhase::TAKEOFF);
}

// Test not TAKEOFF when altitude exceeds threshold
TEST(BoundaryTest, NotTakeoffWhenAltitudeExceedsThreshold) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN altitude is at 500m
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(500, 150, 4.0f, 10.0f));
    }
    
    // THEN should be CLIMB, not TAKEOFF
    EXPECT_EQ(phase, FlightPhase::CLIMB);
}

// Test CLIMB at vertical speed boundary
TEST(BoundaryTest, ClimbAtVerticalSpeedBoundary) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN vertical speed is just above 2.0 m/s
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(5000, 300, 2.1f, 3.0f));
    }
    
    // THEN should be CLIMB
    EXPECT_EQ(phase, FlightPhase::CLIMB);
}

// Test CRUISE at altitude boundary
TEST(BoundaryTest, CruiseAtAltitudeBoundary) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN altitude is just above 3000m
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(3001, 500, 0.0f, 0.0f));
    }
    
    // THEN should be CRUISE
    EXPECT_EQ(phase, FlightPhase::CRUISE);
}

// Test CRUISE at upper vertical speed boundary
TEST(BoundaryTest, CruiseAtUpperVerticalSpeedBoundary) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN vertical speed is at +1.0 m/s
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 850, 1.0f, 0.5f));
    }
    
    // THEN should be CRUISE
    EXPECT_EQ(phase, FlightPhase::CRUISE);
}

// Test CRUISE at lower vertical speed boundary
TEST(BoundaryTest, CruiseAtLowerVerticalSpeedBoundary) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN vertical speed is at -1.0 m/s
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 850, -1.0f, -0.5f));
    }
    
    // THEN should be CRUISE
    EXPECT_EQ(phase, FlightPhase::CRUISE);
}

// Test DESCENT at altitude boundary
TEST(BoundaryTest, DescentAtAltitudeBoundary) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN altitude is just above 1000m
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(1001, 400, -3.0f, -2.0f));
    }
    
    // THEN should be DESCENT
    EXPECT_EQ(phase, FlightPhase::DESCENT);
}

// Test APPROACH at altitude boundary
TEST(BoundaryTest, ApproachAtAltitudeBoundary) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN altitude is at 1000m descending
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(1000, 250, -2.0f, -3.0f));
    }
    
    // THEN should be APPROACH
    EXPECT_EQ(phase, FlightPhase::APPROACH);
}

// Test maximum valid altitude
TEST(BoundaryTest, MaximumValidAltitude) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN altitude is at maximum (45000m)
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(45000, 900, 0.0f, 0.0f));
    }
    
    // THEN should not be INVALID_INPUT
    EXPECT_NE(phase, FlightPhase::INVALID_INPUT);
}

// Test maximum valid airspeed
TEST(BoundaryTest, MaximumValidAirspeed) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN airspeed is at maximum (1000 km/h)
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(10000, 1000, 0.0f, 0.0f));
    }
    
    // THEN should not be INVALID_INPUT
    EXPECT_NE(phase, FlightPhase::INVALID_INPUT);
}

// Test minimum valid vertical speed
TEST(BoundaryTest, MinimumValidVerticalSpeed) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN vertical speed is at minimum (-50.0 m/s)
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(5000, 400, -50.0f, -30.0f));
    }
    
    // THEN should not be INVALID_INPUT
    EXPECT_NE(phase, FlightPhase::INVALID_INPUT);
}

// Test maximum valid vertical speed
TEST(BoundaryTest, MaximumValidVerticalSpeed) {
    // GIVEN a monitor
    FlightPhaseMonitor monitor;
    
    // WHEN vertical speed is at maximum (+50.0 m/s)
    FlightPhase phase = FlightPhase::FAULT;
    for (int i = 0; i < 5; ++i) {
        phase = monitor.update(createSample(5000, 400, 50.0f, 30.0f));
    }
    
    // THEN should not be INVALID_INPUT
    EXPECT_NE(phase, FlightPhase::INVALID_INPUT);
}