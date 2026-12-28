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
    asc_stl_lib_api int operator*() const
    {
        return 0;
    }
    asc_stl_lib_api Zeros& operator++()
    {
        ++position;
        return *this;
    }
    asc_stl_lib_api Zeros operator++(int)
    {
        const Zeros old = *this;
        ++*this;
        return old;
    }
    asc_stl_lib_api bool operator==(Zeros rhs) const
    {
        return position == rhs.position;
    }
    asc_stl_lib_api bool operator!=(Zeros rhs) const
    {
        return !(*this == rhs);
    }
};
