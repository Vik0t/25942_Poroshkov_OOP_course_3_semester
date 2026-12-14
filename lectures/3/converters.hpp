#pragma once
#include "audio.hpp"
#include <algorithm>
#include <memory>
#include <utility>

class Converter : public Stream {
protected:
    std::unique_ptr<Stream> input;
    long long position = 0;

public:
    explicit Converter(std::unique_ptr<Stream> stream) : input(std::move(stream)) {}
};

class Mute : public Converter {
    long long begin, end;

public:
    Mute(std::unique_ptr<Stream> input, int from, int to)
        : Converter(std::move(input)), begin(1LL * from * rate), end(1LL * to * rate) {}

    bool read(Sample& value) override {
        if (!input->read(value)) return false;
        if (position >= begin && position < end) value = 0;
        ++position;
        return true;
    }
};

class Mix : public Converter {
    std::unique_ptr<Stream> other;
    long long start;

public:
    Mix(std::unique_ptr<Stream> input, std::unique_ptr<Stream> other, int offset)
        : Converter(std::move(input)), other(std::move(other)), start(1LL * offset * rate) {}

    bool read(Sample& value) override {
        if (!input->read(value)) return false;
        Sample second;
        if (position >= start && other->read(second)) {
            value = (int(value) + second) / 2;
        }
        ++position;
        return true;
    }
};

class Volume : public Converter {
    int percent;

public:
    Volume(std::unique_ptr<Stream> input, int percent)
        : Converter(std::move(input)), percent(percent) {}

    bool read(Sample& value) override {
        if (!input->read(value)) return false;
        long long result = 1LL * value * percent / 100;
        value = static_cast<Sample>(std::clamp(result, -32768LL, 32767LL));
        return true;
    }
};
