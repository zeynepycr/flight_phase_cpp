#ifndef FLIGHT_PHASE_MONITOR_HPP
#define FLIGHT_PHASE_MONITOR_HPP

#include "circular_buffer.hpp"
#include "model.hpp"
#include <cstddef>

/**
 * @brief Flight Phase Monitoring Component (FPMC)
 * 
 * A deterministic, real-time safe component for monitoring flight phases
 * based on sensor history using a sliding window approach.
 * 
 * Key Features:
 * - Maintains a fixed-size history of sensor samples (5 samples)
 * - Determines flight phase based on averaged sensor trends
 * - No dynamic memory allocation during runtime
 * - Deterministic execution time
 * - Thread-safe for single-writer, single-reader scenarios
 * 
 * Performance Requirements:
 * - Runs at 50 Hz (20ms cycle time)
 * - Target execution time: ≤ 1ms per update
 * - 100,000 consecutive updates must complete in < 100ms
 */
class FlightPhaseMonitor {
public:
    /// Window size for sensor history
    static constexpr std::size_t WINDOW_SIZE = 5;
    
    /**
     * @brief Construct a new Flight Phase Monitor
     * 
     * Initializes with an empty sensor history.
     */
    FlightPhaseMonitor() = default;
    
    /**
     * @brief Update the monitor with a new sensor sample
     * 
     * This function:
     * 1. Stores the new sample in the circular buffer
     * 2. Evaluates the current flight phase based on sensor history
     * 3. Returns the determined flight phase
     * 
     * The function performs input validation and computes averages
     * over all stored samples before determining the flight phase.
     * 
     * @param sample New sensor reading
     * @return Determined flight phase
     */
    FlightPhase update(const FlightSensorSample& sample);
    
    /**
     * @brief Evaluate the current flight phase (const version)
     * 
     * This is a pure function with no side effects.
     * It evaluates the flight phase based on the current sensor history
     * without modifying any state.
     * 
     * @return Current flight phase based on stored samples
     */
    FlightPhase evaluate() const;

private:
    /// Circular buffer storing sensor history
    CircularBuffer<FlightSensorSample, WINDOW_SIZE> history_;
    
    /**
     * @brief Validate a single sensor sample
     * 
     * Checks if all sensor values are within valid physical ranges.
     * 
     * @param sample Sensor sample to validate
     * @return true if all values are valid, false otherwise
     */
    bool validateSample(const FlightSensorSample& sample) const;
    
    /**
     * @brief Compute average altitude from sensor history
     * 
     * @return Average altitude in meters
     */
    float computeAverageAltitude() const;
    
    /**
     * @brief Compute average airspeed from sensor history
     * 
     * @return Average airspeed in km/h
     */
    float computeAverageAirspeed() const;
    
    /**
     * @brief Compute average vertical speed from sensor history
     * 
     * @return Average vertical speed in m/s
     */
    float computeAverageVerticalSpeed() const;
    
    /**
     * @brief Compute average pitch from sensor history
     * 
     * @return Average pitch in degrees
     */
    float computeAveragePitch() const;
    
    /**
     * @brief Check if any sample in history has sensor fault
     * 
     * @return true if any sample indicates sensor fault
     */
    bool hasSensorFault() const;
    
    /**
     * @brief Determine flight phase from averaged sensor values
     * 
     * Applies the flight phase determination logic using averaged
     * sensor values from the history window.
     * 
     * @param avg_altitude Average altitude
     * @param avg_airspeed Average airspeed
     * @param avg_vertical_speed Average vertical speed
     * @param avg_pitch Average pitch
     * @return Determined flight phase
     */
    FlightPhase determinePhase(
        float avg_altitude,
        float avg_airspeed,
        float avg_vertical_speed,
        float avg_pitch
    ) const;
    
    /**
     * @brief Check if a float is within a range with tolerance
     * 
     * @param value Value to check
     * @param min Minimum value (inclusive)
     * @param max Maximum value (inclusive)
     * @return true if value is within range
     */
    bool isWithinRange(float value, float min, float max) const;
};

#endif // FLIGHT_PHASE_MONITOR_HPP