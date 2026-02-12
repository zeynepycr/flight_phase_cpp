#include "circular_buffer.hpp"
#include <gtest/gtest.h>

// Test basic push and size operations
TEST(CircularBufferTest, PushIncreasesSize) {
    // GIVEN an empty buffer
    CircularBuffer<int, 5> buffer;
    
    // WHEN pushing one element
    buffer.push(10);
    
    // THEN size should be 1
    EXPECT_EQ(buffer.size(), 1);
    EXPECT_FALSE(buffer.empty());
}

// Test buffer starts empty
TEST(CircularBufferTest, StartsEmpty) {
    // GIVEN a newly created buffer
    CircularBuffer<int, 5> buffer;
    
    // THEN it should be empty
    EXPECT_TRUE(buffer.empty());
    EXPECT_EQ(buffer.size(), 0);
}

// Test buffer capacity
TEST(CircularBufferTest, CapacityIsCorrect) {
    // GIVEN a buffer with capacity 5
    CircularBuffer<int, 5> buffer;
    
    // THEN capacity should be 5
    EXPECT_EQ(buffer.capacity(), 5);
}

// Test indexing preserves temporal order
TEST(CircularBufferTest, IndexingPreservesTemporalOrder) {
    // GIVEN a buffer with 3 elements
    CircularBuffer<int, 5> buffer;
    buffer.push(10);
    buffer.push(20);
    buffer.push(30);
    
    // WHEN accessing by index
    // THEN index 0 should be oldest (10), index 2 should be newest (30)
    EXPECT_EQ(buffer[0], 10);  // Oldest
    EXPECT_EQ(buffer[1], 20);
    EXPECT_EQ(buffer[2], 30);  // Newest
}

// Test wrap-around behavior
TEST(CircularBufferTest, WrapAroundCorrectly) {
    // GIVEN a buffer at capacity
    CircularBuffer<int, 3> buffer;
    buffer.push(1);
    buffer.push(2);
    buffer.push(3);
    
    // WHEN pushing more elements (should overwrite oldest)
    buffer.push(4);
    buffer.push(5);
    
    // THEN buffer should contain 3, 4, 5 (oldest to newest)
    EXPECT_EQ(buffer.size(), 3);
    EXPECT_EQ(buffer[0], 3);  // Oldest after wraparound
    EXPECT_EQ(buffer[1], 4);
    EXPECT_EQ(buffer[2], 5);  // Newest
}

// Test overwrite behavior when buffer is full
TEST(CircularBufferTest, OverwritesOldestWhenFull) {
    // GIVEN a full buffer
    CircularBuffer<int, 5> buffer;
    for (int i = 1; i <= 5; ++i) {
        buffer.push(i);
    }
    
    // WHEN pushing a new element
    buffer.push(99);
    
    // THEN size should still be 5 and oldest element should be overwritten
    EXPECT_EQ(buffer.size(), 5);
    EXPECT_TRUE(buffer.full());
    EXPECT_EQ(buffer[0], 2);   // Old 1 was overwritten
    EXPECT_EQ(buffer[4], 99);  // New element at the end
}

// Test buffer becomes full
TEST(CircularBufferTest, BecomesFull) {
    // GIVEN a buffer with capacity 3
    CircularBuffer<int, 3> buffer;
    
    // WHEN filling the buffer
    buffer.push(1);
    buffer.push(2);
    EXPECT_FALSE(buffer.full());
    
    buffer.push(3);
    
    // THEN buffer should be full
    EXPECT_TRUE(buffer.full());
    EXPECT_EQ(buffer.size(), 3);
}

// Test clear operation
TEST(CircularBufferTest, ClearEmptiesBuffer) {
    // GIVEN a buffer with elements
    CircularBuffer<int, 5> buffer;
    buffer.push(1);
    buffer.push(2);
    buffer.push(3);
    
    // WHEN clearing
    buffer.clear();
    
    // THEN buffer should be empty
    EXPECT_TRUE(buffer.empty());
    EXPECT_EQ(buffer.size(), 0);
}

// Test with custom struct
struct TestData {
    int value;
    float data;
};

TEST(CircularBufferTest, WorksWithCustomStruct) {
    // GIVEN a buffer of custom structs
    CircularBuffer<TestData, 3> buffer;
    
    // WHEN pushing structs
    buffer.push({10, 1.5f});
    buffer.push({20, 2.5f});
    
    // THEN structs should be accessible
    EXPECT_EQ(buffer[0].value, 10);
    EXPECT_FLOAT_EQ(buffer[0].data, 1.5f);
    EXPECT_EQ(buffer[1].value, 20);
    EXPECT_FLOAT_EQ(buffer[1].data, 2.5f);
}

// Test deterministic behavior after multiple wrap-arounds
TEST(CircularBufferTest, DeterministicAfterMultipleWraparounds) {
    // GIVEN a small buffer
    CircularBuffer<int, 3> buffer;
    
    // WHEN pushing many elements (multiple wrap-arounds)
    for (int i = 1; i <= 10; ++i) {
        buffer.push(i);
    }
    
    // THEN buffer should contain last 3 elements in correct order
    EXPECT_EQ(buffer.size(), 3);
    EXPECT_EQ(buffer[0], 8);
    EXPECT_EQ(buffer[1], 9);
    EXPECT_EQ(buffer[2], 10);
}

// Test sequential access pattern
TEST(CircularBufferTest, SequentialAccessPattern) {
    // GIVEN a buffer with sequential data
    CircularBuffer<int, 5> buffer;
    for (int i = 0; i < 5; ++i) {
        buffer.push(i * 10);
    }
    
    // WHEN accessing sequentially
    // THEN all elements should be in temporal order
    for (std::size_t i = 0; i < buffer.size(); ++i) {
        EXPECT_EQ(buffer[i], static_cast<int>(i * 10));
    }
}