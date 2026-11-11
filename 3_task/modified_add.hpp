#pragma once
#include "../2_task/modified_add.hpp"

namespace modified {
    template <typename Result, typename T>
    Result add(const T& a, const T& b) {
        return static_cast<Result>(modified::add(a, b));
    }
}
