#pragma once

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

class BitArray {
    std::vector<bool> bits;

    void checkSize(const BitArray& other) const {
        if (size() != other.size()) {
            throw std::invalid_argument("Different sizes");
        }
    }

public:
    BitArray() = default;
    BitArray(const BitArray&) = default;
    ~BitArray() = default;
    BitArray& operator=(const BitArray&) = default;

    explicit BitArray(int n, unsigned long value = 0) {
        resize(n);
        for (int i = 0; i < n && value; ++i) {
            bits[i] = value & 1UL;
            value >>= 1;
        }
    }

    void swap(BitArray& other) {
        bits.swap(other.bits);
    }

    void resize(int n, bool value = false) {
        if (n < 0) {
            throw std::invalid_argument("Negative size");
        }
        bits.resize(n, value);
    }

    void clear() { bits.clear(); }

    void push_back(bool bit) {
        if (size() == std::numeric_limits<int>::max()) {
            throw std::length_error("Too many bits");
        }
        bits.push_back(bit);
    }

    BitArray& operator&=(const BitArray& b) {
        checkSize(b);
        for (int i = 0; i < size(); ++i) {
            bits[i] = bits[i] && b[i];
        }
        return *this;
    }

    BitArray& operator|=(const BitArray& b) {
        checkSize(b);
        for (int i = 0; i < size(); ++i) {
            bits[i] = bits[i] || b[i];
        }
        return *this;
    }

    BitArray& operator^=(const BitArray& b) {
        checkSize(b);
        for (int i = 0; i < size(); ++i) {
            bits[i] = bits[i] != b[i];
        }
        return *this;
    }

    BitArray& operator<<=(int n) {
        if (n < 0) {
            throw std::invalid_argument("Negative shift");
        }
        for (int i = size() - 1; i >= 0; --i) {
            bits[i] = i >= n && bits[i - n];
        }
        return *this;
    }

    BitArray& operator>>=(int n) {
        if (n < 0) {
            throw std::invalid_argument("Negative shift");
        }
        for (int i = 0; i < size(); ++i) {
            bits[i] = i < size() - n && bits[i + n];
        }
        return *this;
    }

    BitArray operator<<(int n) const {
        BitArray copy(*this);
        copy <<= n;
        return copy;
    }

    BitArray operator>>(int n) const {
        BitArray copy(*this);
        copy >>= n;
        return copy;
    }

    BitArray& set(int n, bool value = true) {
        bits.at(n) = value;
        return *this;
    }

    BitArray& set() {
        std::fill(bits.begin(), bits.end(), true);
        return *this;
    }

    BitArray& reset(int n) { return set(n, false); }

    BitArray& reset() {
        std::fill(bits.begin(), bits.end(), false);
        return *this;
    }

    bool any() const { return std::find(bits.begin(), bits.end(), true) != bits.end(); }
    bool none() const { return !any(); }

    BitArray operator~() const {
        BitArray copy(*this);
        copy.bits.flip();
        return copy;
    }

    int count() const { return std::count(bits.begin(), bits.end(), true); }
    bool operator[](int i) const { return bits.at(i); }
    int size() const { return static_cast<int>(bits.size()); }
    bool empty() const { return bits.empty(); }

    std::string to_string() const {
        std::string result;
        for (int i = size() - 1; i >= 0; --i) {
            result += bits[i] ? '1' : '0';
        }
        return result;
    }

    friend bool operator==(const BitArray& a, const BitArray& b) {
        return a.bits == b.bits;
    }
};

inline bool operator!=(const BitArray& a, const BitArray& b) { return !(a == b); }

inline BitArray operator&(const BitArray& a, const BitArray& b) {
    BitArray result(a);
    result &= b;
    return result;
}

inline BitArray operator|(const BitArray& a, const BitArray& b) {
    BitArray result(a);
    result |= b;
    return result;
}

inline BitArray operator^(const BitArray& a, const BitArray& b) {
    BitArray result(a);
    result ^= b;
    return result;
}
