#include <random>


template <typename T_out, typename T>
T_out extended_modified_add(const T& a, const T& b) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);
    int apply = dist(gen);
    std::uniform_int_distribution<> dist2(1, a + b);
    T result = a + b + dist2(gen) * apply;
    return static_cast<T_out>(result);
}


template <typename T>
T modified_add(const T& a, const T& b) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, 1);
    int apply = dist(gen);
    std::uniform_int_distribution<> dist2(1, a + b);
    return a + b + dist2(gen) * apply;
}
