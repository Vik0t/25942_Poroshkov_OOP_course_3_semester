#pragma once

#include <random>
#include <stdexcept>
#include <type_traits>

namespace modified {
    template <typename T>
    T add(const T& a, const T& b) {
        static_assert(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>,
                      "Arguments must have a numeric type other than bool");

        const T sum = a + b;
        if (!(sum >= T{1})) {
            throw std::invalid_argument("The sum must be at least 1");
        }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> apply(0, 1);
        if (apply(gen) == 0) {
            return sum;
        }

        if constexpr (std::is_integral_v<T>) {
            std::uniform_int_distribution<T> offset(T{1}, sum);
            return sum + offset(gen);
        } else {
            std::uniform_real_distribution<T> offset(T{1}, sum);
            return sum + offset(gen);
        }
    }
}
