#include "converters.hpp"
#include <gtest/gtest.h>

class Constant : public Stream {
    Sample value;
    int count;
public:
    Constant(Sample value, int count) : value(value), count(count) {}

    bool read(Sample& result) override {
        if (!count) return false;
        --count;
        result = value;
        return true;
    }
};

TEST(Audio, MuteEnd) {
    Mute mute(std::make_unique<Constant>(100, rate+1), 0, 1);
    Sample value;
    for (int i = 0; i < rate; ++i) {
        ASSERT_TRUE(mute.read(value));
        ASSERT_EQ(value, 0);
    }
    EXPECT_TRUE(mute.read(value));
    EXPECT_EQ(value, 100);
    EXPECT_FALSE(mute.read(value));
}

TEST(Audio, ShortMix) {
    Mix mix(std::make_unique<Constant>(10, 2), std::make_unique<Constant>(-20, 1), 0);
    Sample value;
    ASSERT_TRUE(mix.read(value));
    EXPECT_EQ(value, -5);
    ASSERT_TRUE(mix.read(value));
    EXPECT_EQ(value, 10);
    EXPECT_FALSE(mix.read(value));
}

TEST(Audio, VolumeLimit) {
    Volume volume(std::make_unique<Constant>(-20000, 1), 200);
    Sample value;
    ASSERT_TRUE(volume.read(value));
    EXPECT_EQ(value, -32768);
}
