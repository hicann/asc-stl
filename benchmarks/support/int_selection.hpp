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
#include <algorithm>
#include <charconv>
#include <cstdint>
#include <string_view>

// Keep the same contiguous work partitions across the count and output phases.
// Each work item owns at most ceil(N/8192) consecutive input elements.
struct SelectionGrid {
    unsigned span;
    unsigned partitions;
    explicit SelectionGrid(unsigned n) : span(1 + (n - 1) / 8192), partitions(1 + (n - 1) / span) {}
};

inline unsigned selection_elements(int argc, char** argv)
{
    if (argc != 3 || std::string_view(argv[1]) != "base") return 0;
    const std::string_view s(argv[2]);
    unsigned n{};
    auto p = std::from_chars(s.data(), s.data() + s.size(), n);
    return p.ec == std::errc{} && p.ptr == s.data() + s.size() && n <= (1u << 28) ? n : 0;
}

inline std::uint32_t selection_bits(unsigned i)
{
    std::uint32_t v = i + 0x9e3779b9u;
    v = (v ^ (v >> 16)) * 0x85ebca6bu;
    v = (v ^ (v >> 13)) * 0xc2b2ae35u;
    return v ^ (v >> 16);
}
