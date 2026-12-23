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

#ifndef asc_stl_lib_guard_examples_standard_bit_flags_example_h
#define asc_stl_lib_guard_examples_standard_bit_flags_example_h

#include <asc/std/bit>
#include <asc/std/cstdint>

#include "example_types.h"

namespace example {

CANN_ASC_STL_API Result evaluate(const Input& input)
{
    const asc::std::uint32_t enabled = input.initial | input.enable;
    const asc::std::uint32_t final_flags = enabled & ~input.disable;
    return {enabled, final_flags, asc::std::popcount(final_flags), asc::std::bit_width(final_flags),
        asc::std::has_single_bit(input.enable), asc::std::popcount(asc::std::uint32_t{0})};
}

}  // namespace example

#endif  // asc_stl_lib_guard_examples_standard_bit_flags_example_h
