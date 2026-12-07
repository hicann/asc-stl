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
