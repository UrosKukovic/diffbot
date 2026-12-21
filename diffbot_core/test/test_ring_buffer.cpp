#include "diffbot_core/ring_buffer.hpp"

#include <gtest/gtest.h>

TEST(RingBufferTest, ZeroCapacityThrows) {
    EXPECT_THROW(diffbot_core::RingBuffer<double>(0), std::invalid_argument);
}

TEST(RingBufferTest, NewBufferIsEmpty) {
    diffbot_core::RingBuffer<double> buffer(5);
    EXPECT_EQ(buffer.capacity(), 5);
    EXPECT_EQ(buffer.size(), 0);
    EXPECT_TRUE(buffer.empty());
}

TEST(RingBufferTest, PartiallyFilledKeepsInsertionOrder) {
    diffbot_core::RingBuffer<double> buffer(3);

    buffer.push(10);
    buffer.push(20);

    EXPECT_FALSE(buffer.empty());
    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 20);
}

TEST(RingBufferTest, ExactlyFullKeepsAllValues) {
    diffbot_core::RingBuffer<double> buffer(3);

    buffer.push(10);
    buffer.push(20);
    buffer.push(30);

    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 20);
    EXPECT_EQ(buffer[2], 30);
}

TEST(RingBufferTest, PushWhenFullOverwritesOldest) {
    diffbot_core::RingBuffer<double> buffer(3);

    buffer.push(10);
    buffer.push(20);
    buffer.push(30);
    buffer.push(40);

    EXPECT_EQ(buffer.size(), 3);
    EXPECT_EQ(buffer[0], 20);
    EXPECT_EQ(buffer[1], 30);
    EXPECT_EQ(buffer[2], 40);
}

TEST(RingBufferTest, KeepsNewestValuesAfterSeveralLaps) {
    diffbot_core::RingBuffer<double> buffer(3);

    for(std::size_t i=1;i<=10;i++) {
        buffer.push(i*10);
    }

    EXPECT_EQ(buffer[0], 80);
    EXPECT_EQ(buffer[2], 100);
}

TEST(RingBufferTest, CapacityOneKeepsOnlyNewest) {
    diffbot_core::RingBuffer<double> buffer(1);

    buffer.push(10);
    buffer.push(20);

    EXPECT_EQ(buffer[0], 20);
    EXPECT_EQ(buffer.size(), 1);
}
