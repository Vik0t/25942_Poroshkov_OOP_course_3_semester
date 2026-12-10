#include "CircularBuffer.hpp"
#include <cassert>
#include <string>

template<class Error, class F>
void checkError(F action) {
    try {
        action();
        assert(false);
    } catch (const Error&) {}
}

std::string read(const CircularBuffer& b) {
    std::string result;
    for (int i = 0; i < b.size(); ++i) {
        result += b[i];
    }
    return result;
}

int main() {
    CircularBuffer a;
    a.push_back('x');
    a.push_front('a');
    assert(a.empty() && a.linearize() == nullptr);
    checkError<std::invalid_argument>([] { CircularBuffer bad(-2); });
    checkError<std::invalid_argument>([&] { a.resize(-1); });
    checkError<std::out_of_range>([&] { a.pop_front(); });
    checkError<std::out_of_range>([&] { a.pop_back(); });
    checkError<std::out_of_range>([&] { a.insert(1); });
    checkError<std::out_of_range>([&] { a.erase(1, 0); });

    a.set_capacity(3);
    a.push_front('b');
    a.push_front('a');
    a.push_back('c');
    assert(a.full() && read(a) == "abc");
    a.push_back('d');
    assert(read(a) == "bcd");
    a.push_front('a');
    assert(!a.is_linearized());
    const CircularBuffer b(a);
    assert(b == a && b.front() == 'a' && b.back() == 'c');
    assert(std::string(a.linearize(), 3) == "abc");
    assert(a.is_linearized());
    a.rotate(1);
    assert(read(a) == "bca" && a != b);
    a.pop_back();
    a.rotate(1);
    assert(read(a) == "cb" && a.reserve() == 1 && a != b);
    a.front() = 'a';
    a.back() = 'd';
    a.insert(1, 'b');
    a.insert(2, 'c');
    assert(a == b);
    a.erase(0, 2);
    a.insert(1, 'd');
    assert(read(a) == "cd");
    a.pop_front();
    a.pop_front();
    assert(a.empty());
    a = b;
    a.resize(6, a[0]);
    assert(read(a) == "abcaaa" && a.capacity() == 6);
    a.set_capacity(2);
    assert(read(a) == "ab");
    a.clear();
    CircularBuffer c(3, 'x');
    c.swap(a);
    assert(read(a) == "xxx" && c.empty());
    checkError<std::out_of_range>([&] { a.at(-1); });
    checkError<std::out_of_range>([&] { b.at(3); });
}
