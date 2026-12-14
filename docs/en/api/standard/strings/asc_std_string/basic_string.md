# asc::std::basic_string

## Product Support

<!-- npu="950" id1 -->
- Ascend 950PR&950DT series products: Supported
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3 series products: Not supported
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2 series products: Not supported
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2 inference products: Not supported
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas inference series products AI Core: Not supported
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas inference series products Vector Core: Not supported
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas training series products: Not supported
<!-- end id7 -->

## Description

Header: `<asc/std/string>`.

`asc::std::basic_string` owns and manages a contiguous character sequence.

Standard semantics reference: [cppreference `string`](https://en.cppreference.com/w/cpp/header/string).

## Declaration

```cpp
namespace asc::std {
template<class CharT, class Traits, class Allocator> class basic_string;
} // namespace asc::std
```

## Constraints

- Null-terminated input may come from this object's character storage, including the object's whole string or a suffix. Appending preserves the source location when capacity growth is required; character-pointer assignment reads the source length before modifying the contents; re-obtain externally borrowed pointers invalidated by reallocation after the operation completes.
- The space required for the new length plus the terminating null character must be representable; if it cannot be represented, terminate is called, and allocator operations must still satisfy this type's non-throwing usage domain.

- Explicit-allocator construction of basic_string<char,Traits,A>.
- Assignment from a null-terminated const CharT* pointer (operator=(const CharT*), which appends after overwriting the original content); copy and move assignment are not delivered.
- append/push_back/clear for plain/local character sources.
- size/capacity/data/c_str/iteration/indexing and destruction.
- Only the sufficient-capacity and non-throwing exception domains.

## Toolchain Verification Boundaries in AI Core SIMT Programming

Under the pure AI Core SIMT programming `-O3` configuration of CANN 9.2.0-beta.2 and BiSheng 15.0.5 (compiler fingerprint `c4866a4d…f84c6a`), the combined single-kernel regression covering long strings, local arenas, and multiple self- or suffix-aliasing operations has not yet passed. The original C++17 workload has been compiled, but a device address access fault occurred on real hardware (device error 355; the log recorded a GM address exceeding 48 bits); a specific member function has not yet been uniquely identified, and it has not been shown that all local arenas are affected.

The current phased regression places long-string objects and arenas in GM and treats the allocation-free local short string optimization (SSO) scenario as a separate phase. The support tables and the local SSO results do not indicate that arbitrary local arena combinations have passed; such combinations must be verified separately on the target toolchain and runtime domain. The exact passing scope is governed by the complete validation records of the selected product version, and the phased results do not indicate that the original single-kernel form has been restored. See the [B027 runtime verification notes](../../../../../../test/support/README.md#b027-simt-phased-fixtures-for-full-semantics).

## Example

### SIMT

Each thread reads a four-byte ASCII tag, stopping at zero. Supply at least 64 × count bytes of GM workspace, with an independent 64-byte arena per row. Append a slash to each nonempty tag and append its own contents to form a two-segment path. Report the resulting length. For “ab”, a full-width “xyzz”, and an all-zero field, the outputs are [6, 10, 0].

```cpp
#include <asc/std/string>
#include <asc/std/cstddef>
#include <asc/memory>

using Alloc = asc::arena_allocator<char>;
using Label = asc::std::basic_string<char, asc::std::char_traits<char>, Alloc>;

__global__ void labels_basic_string(const char* input, int* output, unsigned char* workspace, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    asc::monotonic_arena arena(workspace + 64 * row, 64);
    Alloc alloc{arena};
    Label tag{alloc};
    for (unsigned k = 0; k < 4; ++k) {
        const char c = input[4 * row + k];
        if (c == 0) {
            break;
        }
        tag.push_back(c);
    }
    if (!tag.empty()) {
        tag.push_back('/');
        tag.append(tag.c_str());
    }
    output[row] = static_cast<int>(tag.size());
}
```

### SIMD

Each core reads four bytes, appends the prefix preceding the first zero to its label and broadcasts the length to eight downstream shards. Inputs “ab”, full-width “xyzz” and an all-zero field yield eight copies of 2, 4 and 0 respectively. Align the output to 32 bytes.

```cpp
#include <asc/std/string>
#include <asc/std/cstddef>
#include <asc/memory>
#include "c_api/asc_simd.h"

using Alloc = asc::arena_allocator<char>;
using Label = asc::std::basic_string<char, asc::std::char_traits<char>, Alloc>;

__simd_vf__ inline void fill_widths(__ubuf__ int* dst, int width)
{
    unsigned lanes = 8;
    vector_bool mask = asc_update_mask_b32(lanes);
    vector_int32_t value;
    asc_duplicate_scalar(value, width, mask);
    asc_storealign(dst, value, mask);
}

__global__ __vector__ void broadcast_label_width(__gm__ char* input, __gm__ int* output, unsigned count)
{
    asc_init();
    const auto row = static_cast<asc::std::size_t>(block_idx);
    if (row >= count) {
        return;
    }
    alignas(16) unsigned char bytes[64];
    asc::monotonic_arena arena(bytes, sizeof(bytes));
    Label tag{Alloc{arena}};
    for (unsigned k = 0; k < 4; ++k) {
        const char c = input[4 * row + k];
        if (c == 0) {
            break;
        }
        tag.push_back(c);
    }
    __ubuf__ int widths[8];
    fill_widths(widths, static_cast<int>(tag.size()));
    asc_sync_notify(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_sync_wait(PIPE_V, PIPE_MTE3, EVENT_ID0);
    asc_copy_ub2gm(output + 8 * row, widths, sizeof(widths));
    asc_sync();
}
```

## Related APIs

- [API list for this header](asc_std_string.md)
