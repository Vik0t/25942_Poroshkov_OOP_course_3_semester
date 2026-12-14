#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>

using Sample = std::int16_t;
constexpr int rate = 44100;

struct Error : std::runtime_error {
    int code;
    Error(int code, const std::string& message) : std::runtime_error(message), code(code) {}
};

struct ArgumentsError : Error {
    ArgumentsError() : Error(1, "Use -h or -c config output.wav input.wav ...") {}
};

struct FileError : Error {
    explicit FileError(const std::string& path) : Error(2, "File error: " + path) {}
};

struct FormatError : Error {
    FormatError() : Error(3, "Expected WAV PCM mono, 16 bit, 44100 Hz") {}
};

struct ConfigError : Error {
    explicit ConfigError(const std::string& message) : Error(4, "Config: " + message) {}
};

class Stream {
public:
    virtual ~Stream() = default;
    virtual bool read(Sample& value) = 0;
};
