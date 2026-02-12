#ifndef CIRCULAR_BUFFER_HPP
#define CIRCULAR_BUFFER_HPP

#include <array>
#include <cstddef>

/**
 * @brief Fixed-capacity circular buffer with no dynamic allocation
 * 
 * This implementation uses a compile-time fixed capacity and provides
 * deterministic behavior suitable for real-time systems.
 * 
 * Features:
 * - No dynamic memory allocation (no new/delete/malloc/free)
 * - Fixed capacity determined at compile time
 * - Deterministic overwrite behavior (oldest element replaced)
 * - Temporal order preserved in indexing
 * - O(1) insertion and access
 * 
 * @tparam T Element type
 * @tparam Capacity Maximum number of elements
 */
template<typename T, std::size_t Capacity>
class CircularBuffer {
public:
    /**
     * @brief Construct an empty circular buffer
     */
    CircularBuffer() : head_(0), size_(0) {}
    
    /**
     * @brief Add a new element to the buffer
     * 
     * If the buffer is full, the oldest element is overwritten.
     * This operation is deterministic and has O(1) complexity.
     * 
     * @param item Element to add
     */
    void push(const T& item) {
        data_[head_] = item;
        head_ = (head_ + 1) % Capacity;
        
        if (size_ < Capacity) {
            ++size_;
        }
    }
    
    /**
     * @brief Access element by index (0 = oldest, size-1 = newest)
     * 
     * Index 0 returns the oldest element in the buffer.
     * Index size()-1 returns the newest element.
     * 
     * @param index Element index (must be < size())
     * @return Reference to the element
     */
    const T& operator[](std::size_t index) const {
        // Calculate the actual position in the circular buffer
        // Start from the oldest element (head - size) and add index
        std::size_t actual_index;
        if (size_ < Capacity) {
            // Buffer not full: oldest is at index 0
            actual_index = index;
        } else {
            // Buffer full: oldest is at head position
            actual_index = (head_ + index) % Capacity;
        }
        return data_[actual_index];
    }
    
    /**
     * @brief Get the number of elements currently in the buffer
     * 
     * @return Number of elements (0 to Capacity)
     */
    std::size_t size() const {
        return size_;
    }
    
    /**
     * @brief Check if the buffer is empty
     * 
     * @return true if buffer contains no elements
     */
    bool empty() const {
        return size_ == 0;
    }
    
    /**
     * @brief Check if the buffer is full
     * 
     * @return true if buffer is at capacity
     */
    bool full() const {
        return size_ == Capacity;
    }
    
    /**
     * @brief Get the maximum capacity of the buffer
     * 
     * @return Maximum number of elements
     */
    constexpr std::size_t capacity() const {
        return Capacity;
    }
    
    /**
     * @brief Clear all elements from the buffer
     */
    void clear() {
        head_ = 0;
        size_ = 0;
    }

private:
    std::array<T, Capacity> data_;  // Fixed-size storage (no dynamic allocation)
    std::size_t head_;               // Index where next element will be written
    std::size_t size_;               // Current number of elements
};

#endif // CIRCULAR_BUFFER_HPP