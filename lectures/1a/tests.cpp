#include "BitArray.hpp"
#include <cassert>

template<class Error, class F>
void checkError(F action) {
    try {
        action();
        assert(false);
    } catch (const Error&) {}
}

int main() {
    BitArray a;
    assert(a.empty() && a.none());
    a.push_back(true);
    a.resize(5);
    a.resize(7, true);
    assert(a.to_string() == "1100001");
    a.resize(4);
    a.set(2);
    BitArray b(4, 3);
    assert(a == BitArray(4, 5));
    assert((a & b).to_string() == "0001");
    assert((a | b).to_string() == "0111");
    assert((a ^ b).to_string() == "0110");
    assert((~a).to_string() == "1010");
    assert((a << 1).to_string() == "1010");
    assert((a >> 1).to_string() == "0010");
    assert((a << 4).none() && (a >> 10).none());
    assert((a << 0) == a && (a >> 0) == a);

    BitArray c(a);
    c.reset(0);
    assert(c != a && a[0] && !c[0]);
    c = b;
    c.swap(a);
    assert(c == BitArray(4, 5) && a == b);
    assert(c.set().count() == 4 && c.reset().none());
    c.clear();
    assert(c.size() == 0);

    BitArray big(130, 1);
    big <<= 100;
    assert(big[100] && (big >> 100)[0]);
    big ^= big;
    assert(big.none());
    big.resize(std::numeric_limits<int>::max());
    checkError<std::length_error>([&] { big.push_back(true); });
    checkError<std::invalid_argument>([] { BitArray bad(-1); });
    checkError<std::invalid_argument>([&] { a &= c; });
    checkError<std::invalid_argument>([&] { a >>= -1; });
    checkError<std::invalid_argument>([&] { a <<= -1; });
    checkError<std::out_of_range>([&] { a.set(-1); });
    checkError<std::out_of_range>([&] { (void)a[4]; });
}
