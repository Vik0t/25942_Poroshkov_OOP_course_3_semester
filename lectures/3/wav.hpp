#pragma once
#include "audio.hpp"
#include <fstream>

class WavInput : public Stream {
    std::ifstream file;
    std::uint32_t remaining = 0;

    std::uint32_t number(int bytes) {
        std::uint32_t value = 0;
        for (int i = 0; i < bytes; ++i) {
            int ch = file.get();
            if (ch == EOF) throw FormatError();
            value |= std::uint32_t(ch) << (8 * i);
        }
        return value;
    }

    std::string tag() {
        char data[4];
        if (!file.read(data, 4)) throw FormatError();
        return std::string(data, 4);
    }

public:
    explicit WavInput(const std::string& path) : file(path, std::ios::binary) {
        if (!file) throw FileError(path);
        if (tag() != "RIFF") throw FormatError();
        std::uint32_t length = number(4);
        if (tag() != "WAVE" || length < 4) throw FormatError();
        length -= 4;
        bool pcm = false;
        while (length >= 8) {
            std::string name = tag();
            std::uint32_t bytes = number(4);
            length -= 8;
            if (bytes > length) throw FormatError();
            if (name == "fmt ") {
                if (bytes < 16 || number(2) != 1 || number(2) != 1 || number(4) != rate ||
                    number(4) != 2 * rate || number(2) != 2 || number(2) != 16) {
                    throw FormatError();
                }
                pcm = true;
                bytes -= 16;
                length -= 16;
            } else if (name == "data") {
                if (!pcm || bytes % 2) throw FormatError();
                remaining = bytes / 2;
                std::streampos start = file.tellg();
                file.seekg(0, std::ios::end);
                if (file.tellg() - start < bytes) throw FormatError();
                file.seekg(start);
                return;
            }
            bytes += bytes % 2;
            if (bytes > length) throw FormatError();
            file.seekg(bytes, std::ios::cur);
            length -= bytes;
        }
        throw FormatError();
    }

    std::uint32_t size() const { return remaining; }

    bool read(Sample& sample) override {
        if (!remaining) return false;
        sample = static_cast<Sample>(number(2));
        --remaining;
        return true;
    }
};

class WavOutput {
    std::ofstream file;
    std::string path;

    void write(std::uint32_t value, int bytes) {
        for (int i = 0; i < bytes; ++i) {
            file.put(static_cast<char>(value & 255));
            value >>= 8;
        }
    }

public:
    WavOutput(const std::string& path, std::uint32_t count)
        : file(path, std::ios::binary), path(path) {
        if (!file) throw FileError(path);
        file << "RIFF";
        write(36 + 2 * count, 4);
        file << "WAVEfmt ";
        write(16, 4);
        write(1, 2);
        write(1, 2);
        write(rate, 4);
        write(2 * rate, 4);
        write(2, 2);
        write(16, 2);
        file << "data";
        write(2 * count, 4);
    }

    void save(Stream& source) {
        Sample sample;
        while (source.read(sample)) {
            write(static_cast<std::uint16_t>(sample), 2);
        }
        file.close();
        if (!file) throw FileError(path);
    }
};
