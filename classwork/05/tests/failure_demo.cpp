#include <gtest/gtest.h>

TEST(DemoTest, ExpectContinues) {
    EXPECT_EQ(1, 2);
    EXPECT_EQ(3, 4);
}

TEST(DemoTest, AssertStops) {
    ASSERT_EQ(1, 2);
    EXPECT_EQ(3, 4);
}
