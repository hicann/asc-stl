// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <asc/std/iterator>

struct Zeros {
    using iterator_category = asc::std::input_iterator_tag;
    using value_type = int;
    using difference_type = int;
    using reference = int;
    using pointer = void;
    int position;
    CANN_ASC_STL_API int operator*() const { return 0; }
    CANN_ASC_STL_API Zeros& operator++() { ++position; return *this; }
    CANN_ASC_STL_API Zeros operator++(int) { const Zeros old = *this; ++*this; return old; }
    CANN_ASC_STL_API bool operator==(Zeros rhs) const { return position == rhs.position; }
    CANN_ASC_STL_API bool operator!=(Zeros rhs) const { return !(*this == rhs); }
};
