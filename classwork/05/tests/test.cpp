#include <gtest/gtest.h>
#include <stdexcept>
#include "add.hpp"

TEST(AddTest, Ordinary) {
    EXPECT_EQ(ordinary::add(2, 3), 5);
}

TEST(AddTest, Modified) {
    const int result = modified::add(2, 3);
    EXPECT_GE(result, 5);
    EXPECT_LE(result, 10);
    EXPECT_THROW(modified::add(-2, 1), std::invalid_argument);
}
