#include "flight_phase_monitor.hpp"
#include <cmath>

FlightPhase FlightPhaseMonitor::update(const FlightSensorSample& sample) {
    // Store the new sample in the circular buffer
    history_.push(sample);
    
    // Evaluate and return the current flight phase
    return evaluate();
}

FlightPhase FlightPhaseMonitor::evaluate() const {
    // If no samples yet, return FAULT
    if (history_.empty()) {
        return FlightPhase::FAULT;
    }
    
    // Priority 1: Input validation
    // Check all samples for validity
    for (std::size_t i = 0; i < history_.size(); ++i) {
        if (!validateSample(history_[i])) {
            return FlightPhase::INVALID_INPUT;
        }
    }
    
    // Priority 2: Sensor health check
    if (hasSensorFault()) {
        return FlightPhase::FAULT;
    }
    
    // Priority 3: Compute averages from sensor history
    float avg_altitude = computeAverageAltitude();
    float avg_airspeed = computeAverageAirspeed();
    float avg_vertical_speed = computeAverageVerticalSpeed();
    float avg_pitch = computeAveragePitch();
    
    // Priority 4: Determine flight phase from averages
    return determinePhase(avg_altitude, avg_airspeed, avg_vertical_speed, avg_pitch);
}

bool FlightPhaseMonitor::validateSample(const FlightSensorSample& sample) const {
    using namespace Constants;
    
    // Validate altitude
    if (!isWithinRange(static_cast<float>(sample.altitude_m), 
                       static_cast<float>(ALTITUDE_MIN), 
                       static_cast<float>(ALTITUDE_MAX))) {
        return false;
    }
    
    // Validate airspeed
    if (!isWithinRange(static_cast<float>(sample.airspeed_kmh), 
                       static_cast<float>(AIRSPEED_MIN), 
                       static_cast<float>(AIRSPEED_MAX))) {
        return false;
    }
    
    // Validate vertical speed
    if (!isWithinRange(sample.vertical_speed_mps, 
                       VERTICAL_SPEED_MIN, 
                       VERTICAL_SPEED_MAX)) {
        return false;
    }
    
    // Validate pitch
    if (!isWithinRange(sample.pitch_deg, PITCH_MIN, PITCH_MAX)) {
        return false;
    }
    
    return true;
}

float FlightPhaseMonitor::computeAverageAltitude() const {
    float sum = 0.0f;
    for (std::size_t i = 0; i < history_.size(); ++i) {
        sum += static_cast<float>(history_[i].altitude_m);
    }
    return sum / static_cast<float>(history_.size());
}

float FlightPhaseMonitor::computeAverageAirspeed() const {
    float sum = 0.0f;
    for (std::size_t i = 0; i < history_.size(); ++i) {
        sum += static_cast<float>(history_[i].airspeed_kmh);
    }
    return sum / static_cast<float>(history_.size());
}

float FlightPhaseMonitor::computeAverageVerticalSpeed() const {
    float sum = 0.0f;
    for (std::size_t i = 0; i < history_.size(); ++i) {
        sum += history_[i].vertical_speed_mps;
    }
    return sum / static_cast<float>(history_.size());
}

float FlightPhaseMonitor::computeAveragePitch() const {
    float sum = 0.0f;
    for (std::size_t i = 0; i < history_.size(); ++i) {
        sum += history_[i].pitch_deg;
    }
    return sum / static_cast<float>(history_.size());
}

bool FlightPhaseMonitor::hasSensorFault() const {
    for (std::size_t i = 0; i < history_.size(); ++i) {
        if (!history_[i].sensor_health_ok) {
            return true;
        }
    }
    return false;
}

FlightPhase FlightPhaseMonitor::determinePhase(
    float avg_altitude,
    float avg_airspeed,
    float avg_vertical_speed,
    float avg_pitch
) const {
    using namespace Constants;
    
    // GROUND: Low altitude and low speed
    if (avg_altitude < GROUND_ALTITUDE_THRESHOLD && 
        avg_airspeed < GROUND_AIRSPEED_THRESHOLD) {
        return FlightPhase::GROUND;
    }
    
    // TAKEOFF: Low altitude with positive climb and nose up
    if (avg_altitude < TAKEOFF_ALTITUDE_THRESHOLD && 
        avg_vertical_speed > TAKEOFF_VERTICAL_SPEED_THRESHOLD && 
        avg_pitch > TAKEOFF_PITCH_THRESHOLD) {
        return FlightPhase::TAKEOFF;
    }
    
    // CLIMB: Positive vertical speed above threshold
    if (avg_vertical_speed > CLIMB_VERTICAL_SPEED_THRESHOLD) {
        return FlightPhase::CLIMB;
    }
    
    // CRUISE: Level flight at high altitude
    if (isWithinRange(avg_vertical_speed, 
                      CRUISE_VERTICAL_SPEED_MIN, 
                      CRUISE_VERTICAL_SPEED_MAX) && 
        avg_altitude > CRUISE_ALTITUDE_THRESHOLD) {
        return FlightPhase::CRUISE;
    }
    
    // DESCENT: Negative vertical speed at higher altitude
    if (avg_vertical_speed < DESCENT_VERTICAL_SPEED_THRESHOLD && 
        avg_altitude > DESCENT_ALTITUDE_THRESHOLD) {
        return FlightPhase::DESCENT;
    }
    
    // APPROACH: Low altitude with descent
    if (avg_altitude <= APPROACH_ALTITUDE_THRESHOLD && 
        avg_vertical_speed < APPROACH_VERTICAL_SPEED_THRESHOLD) {
        return FlightPhase::APPROACH;
    }
    
    // Default: If no phase matches, return FAULT
    return FlightPhase::FAULT;
}

bool FlightPhaseMonitor::isWithinRange(float value, float min, float max) const {
    using namespace Constants;
    return (value >= (min - FLOAT_TOLERANCE)) && (value <= (max + FLOAT_TOLERANCE));
}