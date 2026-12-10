#pragma once

#include <algorithm>
#include <stdexcept>
#include <utility>

using value_type = char;

class CircularBuffer {
    value_type* buffer = nullptr;
    int limit = 0;
    int first = 0;
    int length = 0;

    void check(int i) const {
        if (i < 0 || i >= length) {
            throw std::out_of_range("Bad index");
        }
    }

    int index(int i) const {
        return (static_cast<unsigned>(first) + i) % limit;
    }

public:
    CircularBuffer() = default;

    explicit CircularBuffer(int capacity) : limit(capacity) {
        if (capacity < 0) {
            throw std::invalid_argument("Negative capacity");
        }
        if (capacity > 0) {
            buffer = new value_type[capacity]();
        }
    }

    CircularBuffer(int capacity, const value_type& elem) : CircularBuffer(capacity) {
        resize(capacity, elem);
    }

    CircularBuffer(const CircularBuffer& other) : CircularBuffer(other.limit) {
        for (int i = 0; i < other.length; ++i) {
            push_back(other[i]);
        }
    }

    ~CircularBuffer() { delete[] buffer; }

    CircularBuffer& operator=(const CircularBuffer& other) {
        CircularBuffer copy(other);
        swap(copy);
        return *this;
    }

    void swap(CircularBuffer& other) {
        std::swap(buffer, other.buffer);
        std::swap(limit, other.limit);
        std::swap(first, other.first);
        std::swap(length, other.length);
    }

    value_type& operator[](int i) { return buffer[index(i)]; }
    const value_type& operator[](int i) const { return buffer[index(i)]; }

    value_type& at(int i) {
        check(i);
        return (*this)[i];
    }

    const value_type& at(int i) const {
        check(i);
        return (*this)[i];
    }

    value_type& front() { return at(0); }
    const value_type& front() const { return at(0); }
    value_type& back() { return at(length - 1); }
    const value_type& back() const { return at(length - 1); }

    int size() const { return length; }
    int capacity() const { return limit; }
    int reserve() const { return limit - length; }
    bool empty() const { return length == 0; }
    bool full() const { return length == limit; }
    bool is_linearized() const { return first == 0; }

    value_type* linearize() {
        if (first != 0) {
            std::rotate(buffer, buffer + first, buffer + limit);
            first = 0;
        }
        return buffer;
    }

    void rotate(int new_begin) {
        check(new_begin);
        if (full()) {
            first = index(new_begin);
        } else {
            linearize();
            std::rotate(buffer, buffer + new_begin, buffer + length);
        }
    }

    void set_capacity(int n) {
        CircularBuffer result(n);
        for (int i = 0; i < std::min(n, length); ++i) {
            result.push_back((*this)[i]);
        }
        swap(result);
    }

    void resize(int n, const value_type& item = value_type()) {
        if (n < 0) {
            throw std::invalid_argument("Negative size");
        }
        value_type value = item;
        if (n > limit) {
            set_capacity(n);
        }
        while (length < n) {
            push_back(value);
        }
        length = n;
        if (empty()) {
            first = 0;
        }
    }

    void push_back(const value_type& item = value_type()) {
        if (!limit) {
            return;
        }
        (*this)[length] = item;
        if (full()) {
            first = index(1);
        } else {
            ++length;
        }
    }

    void push_front(const value_type& item = value_type()) {
        if (!limit) {
            return;
        }
        first = first ? first - 1 : limit - 1;
        buffer[first] = item;
        if (!full()) {
            ++length;
        }
    }

    void pop_back() {
        check(0);
        resize(length - 1);
    }

    void pop_front() {
        check(0);
        --length;
        first = empty() ? 0 : index(1);
    }

    void insert(int pos, const value_type& item = value_type()) {
        if (pos < 0 || pos > length) {
            throw std::out_of_range("Bad position");
        }
        if (pos == length) {
            push_back(item);
            return;
        }
        value_type value = item;
        if (!full()) {
            ++length;
        }
        for (int i = length - 1; i > pos; --i) {
            (*this)[i] = (*this)[i - 1];
        }
        (*this)[pos] = value;
    }

    void erase(int begin, int end) {
        if (begin < 0 || end < begin || end > length) {
            throw std::out_of_range("Bad range");
        }
        for (int i = end; i < length; ++i) {
            (*this)[begin++] = (*this)[i];
        }
        resize(begin);
    }

    void clear() { resize(0); }
};

inline bool operator==(const CircularBuffer& a, const CircularBuffer& b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (int i = 0; i < a.size(); ++i) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

inline bool operator!=(const CircularBuffer& a, const CircularBuffer& b) {
    return !(a == b);
}
