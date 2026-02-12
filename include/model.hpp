#ifndef MODEL_HPP
#define MODEL_HPP

#include <cstddef>

/**
 * @brief Flight phase enumeration
 * 
 * Represents all possible flight phases that can be determined
 * by the monitoring system.
 */
enum class FlightPhase {
    GROUND,
    TAKEOFF,
    CLIMB,
    CRUISE,
    DESCENT,
    APPROACH,
    FAULT,
    INVALID_INPUT
};

/**
 * @brief Flight sensor sample data structure
 * 
 * Contains all sensor readings at a single point in time.
 * All values must be within their valid physical ranges.
 */
struct FlightSensorSample {
    int altitude_m;              // Valid range: 0 - 45,000
    int airspeed_kmh;            // Valid range: 0 - 1,000
    float vertical_speed_mps;    // Valid range: -50.0 - +50.0
    float pitch_deg;             // Valid range: -90.0 - +90.0
    bool autopilot_enabled;
    bool sensor_health_ok;
};

/**
 * @brief Constants for valid input ranges
 */
namespace Constants {
    // Valid input ranges
    constexpr int ALTITUDE_MIN = 0;
    constexpr int ALTITUDE_MAX = 45000;
    
    constexpr int AIRSPEED_MIN = 0;
    constexpr int AIRSPEED_MAX = 1000;
    
    constexpr float VERTICAL_SPEED_MIN = -50.0f;
    constexpr float VERTICAL_SPEED_MAX = 50.0f;
    
    constexpr float PITCH_MIN = -90.0f;
    constexpr float PITCH_MAX = 90.0f;
    
    // Flight phase determination thresholds
    constexpr float GROUND_ALTITUDE_THRESHOLD = 50.0f;
    constexpr float GROUND_AIRSPEED_THRESHOLD = 60.0f;
    
    constexpr float TAKEOFF_ALTITUDE_THRESHOLD = 500.0f;
    constexpr float TAKEOFF_VERTICAL_SPEED_THRESHOLD = 3.0f;
    constexpr float TAKEOFF_PITCH_THRESHOLD = 8.0f;
    
    constexpr float CLIMB_VERTICAL_SPEED_THRESHOLD = 2.0f;
    
    constexpr float CRUISE_VERTICAL_SPEED_MIN = -1.0f;
    constexpr float CRUISE_VERTICAL_SPEED_MAX = 1.0f;
    constexpr float CRUISE_ALTITUDE_THRESHOLD = 3000.0f;
    
    constexpr float DESCENT_VERTICAL_SPEED_THRESHOLD = -2.0f;
    constexpr float DESCENT_ALTITUDE_THRESHOLD = 1000.0f;
    
    constexpr float APPROACH_ALTITUDE_THRESHOLD = 1000.0f;
    constexpr float APPROACH_VERTICAL_SPEED_THRESHOLD = -1.0f;
    
    // Floating point comparison tolerance
    constexpr float FLOAT_TOLERANCE = 1e-6f;
}

#endif // MODEL_HPP