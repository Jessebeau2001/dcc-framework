#pragma once

#include <types.h>

namespace lib {
using namespace types;

enum class SearchDirection : u8 {
    FORWARD   =  0,
    BACKWARD  =  1,
    CURRENT   =  2,
    NOT_FOUND =  3
};


template <typename T, u8 Size>
class LinearGraph {
    static constexpr u8 SIZE = Size;
    T data[SIZE];

public:
    constexpr LinearGraph(const T (&init)[Size]) : data{} {
        for (u8 i = 0; i < SIZE; ++i) {
            data[i] = init[i];
        }
    }

    i16 index_of(T element) const {
        for (u8 i = 0; i < SIZE; i++) {
            if (data[i] == element)
            if (data[i] == element)
                return i;
        }
        return -1;
    }

    SearchDirection search(T from, T to) const {
        auto from_idx = index_of(from);
        if (from_idx < 0)
            return SearchDirection::NOT_FOUND;

        auto to_idx = index_of(to);
        if (to_idx < 0)
            return SearchDirection::NOT_FOUND;

        if (from_idx == to_idx) {
            return SearchDirection::CURRENT;
        } else if (from_idx < to_idx) {
            return SearchDirection::FORWARD;
        } else {
            return SearchDirection::BACKWARD;
        }
    }
};

} // namesapce lib
