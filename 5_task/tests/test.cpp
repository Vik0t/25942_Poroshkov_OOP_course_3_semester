#include <gtest/gtest.h>
#include "add.hpp"
#include "modified_add.hpp"

TEST(AddTest, PositiveNumbers) {
    EXPECT_EQ(ordinary::add(2, 3), 5);
}

TEST(AddTest, OtherNumericTypes) {
    EXPECT_EQ(ordinary::add<long>(2, 3), 5L);
    EXPECT_DOUBLE_EQ(ordinary::add<double>(2.5, 3.5), 6.0);
}

TEST(ModifiedAddTest, ResultWithinBounds) {
    const int result = modified::add(2, 3);
    EXPECT_GE(result, 5);
    EXPECT_LE(result, 10);
}

TEST(ModifiedAddTest, LargeIntegerBounds) {
    for (int i = 0; i < 32; ++i) {
        const auto result = modified::add(3'000'000'000LL, 2'000'000'000LL);
        EXPECT_GE(result, 5'000'000'000LL);
        EXPECT_LE(result, 10'000'000'000LL);
    }
}

TEST(ModifiedAddTest, FloatingPointBounds) {
    for (int i = 0; i < 32; ++i) {
        const double result = modified::add(0.75, 0.75);
        EXPECT_GE(result, 1.5);
        EXPECT_LE(result, 3.0);
    }
}

TEST(ModifiedAddTest, RejectsInvalidBounds) {
    EXPECT_THROW(modified::add(0, 0), std::invalid_argument);
    EXPECT_THROW(modified::add(-2, 1), std::invalid_argument);
    EXPECT_THROW(modified::add(0.25, 0.25), std::invalid_argument);
}

TEST(DemoTest, ExpectContinues) {
    EXPECT_EQ(1, 2);
    EXPECT_EQ(3, 4);
}

TEST(DemoTest, AssertStops) {
    ASSERT_EQ(1, 2);
    EXPECT_EQ(3, 4);
}
