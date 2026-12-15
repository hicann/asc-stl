/*
 * Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef asc_stl_lib_experimental_hierarchy_dimensions_h
#define asc_stl_lib_experimental_hierarchy_dimensions_h

#include <asc/__config>

#if defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_GCC)
#pragma GCC system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_CLANG)
#pragma clang system_header
#elif defined(CANN_ASC_STL_DETAIL_IMPLICIT_SYSTEM_HEADER_MSVC)
#pragma system_header
#endif

namespace asc {

// Unspecified dimensions have unit length.
struct extent3d {
    unsigned int x = 1;
    unsigned int y = 1;
    unsigned int z = 1;

    CANN_ASC_STL_HOST_DEVICE constexpr bool operator==(extent3d other) const noexcept
    {
        return x == other.x && y == other.y && z == other.z;
    }

    CANN_ASC_STL_HOST_DEVICE constexpr bool operator!=(extent3d other) const noexcept
    {
        return !(*this == other);
    }

    [[nodiscard]] CANN_ASC_STL_HOST_DEVICE constexpr bool try_count(unsigned long long& output) const noexcept
    {
        if (x == 0 || y == 0 || z == 0) {
            output = 0;
            return true;
        }
        const auto xy = static_cast<unsigned long long>(x) * y;
        if (xy > (~0ULL) / z) {
            return false;
        }
        output = xy * z;
        return true;
    }
};

// Coordinates start at the origin on every axis.
struct index3d {
    unsigned int x = 0;
    unsigned int y = 0;
    unsigned int z = 0;

    CANN_ASC_STL_HOST_DEVICE constexpr bool operator==(index3d other) const noexcept
    {
        return x == other.x && y == other.y && z == other.z;
    }

    CANN_ASC_STL_HOST_DEVICE constexpr bool operator!=(index3d other) const noexcept
    {
        return !(*this == other);
    }
};

struct launch_dimensions {
    extent3d block{};
    extent3d grid{};
};

inline constexpr unsigned int warp_size = 32;

}  // namespace asc

#endif  // asc_stl_lib_experimental_hierarchy_dimensions_h
