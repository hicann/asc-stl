# offsetof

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

Header: `<asc/std/cstddef>`.

`offsetof` computes the byte offset of a given member relative to the start address of a standard-layout type object.

Standard semantics reference: [cppreference `cstddef`](https://en.cppreference.com/w/cpp/header/cstddef).

## Declaration

```cpp
#define offsetof(type, member) __builtin_offsetof(type, member)
```

## Constraints

Use a standard-layout type and a non-static data member other than a bit-field. The result is a size_t constant in bytes. The system header supplies the macro when available.

## Example

### SIMT programming: Read channel IDs from fixed-size records

The input stores consecutive records with the layout of `ChannelRecord`, which has two single-byte fields. One thread locates its record using `sizeof` and the channel field using `offsetof`. It reads the field as a byte. Input `[9, 2, 7, 4]` represents two records and gives channel IDs `[2, 4]`.

Launch a one-dimensional grid with at least `count` threads. Use separate buffers with `2 × count` input elements and `count` output elements.

```cpp
#include <asc/std/cstddef>

struct ChannelRecord {
    unsigned char tag;
    unsigned char channel;
};

__global__ void extract_channel_id(const unsigned char* input, unsigned char* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const auto base = i * sizeof(ChannelRecord);
    output[i] = input[base + offsetof(ChannelRecord, channel)];
}
```

## Related APIs

- [API list for this header](asc_std_cstddef.md)
