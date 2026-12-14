# asc::std::bitset::bitset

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

Header: `<asc/std/bitset>`.

`asc::std::bitset::bitset` initializes a `bitset` object according to the construction forms listed on this page.

Standard semantics reference: [cppreference `bitset`](https://en.cppreference.com/w/cpp/header/bitset).

## Function Prototype

### Prototype 1

```cpp
constexpr bitset() noexcept;
```

### Prototype 2

```cpp
constexpr bitset(unsigned long long value) noexcept;
```

## Parameters

### Parameters of Prototype 1

No parameters.

### Parameters of Prototype 2

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `value` | Input | The unsigned integer value used to initialize the bits; its low `min(Size, 64)` binary bits are taken as the initial value, and the excess bits are ignored. |

## Return Value

No return value.

## Constraints

- The number of bits `Size` of the owning bitset is fixed at compile time; the operation performs no dynamic allocation. Default construction sets all bits to 0; integer construction reads the low bits of the input and clears the bits beyond `Size`.

- For an empty bitmap with Size equal to 0, integer construction discards every input bit: count() is 0, both none() and all() are true, and to_ulong()/to_ullong() return 0. Empty tiles can therefore use the same packed-word import/export path.

## Example

Each thread reads two unsigned words per row and uses the low eight bits, with bit zero representing channel zero. Default-construct a zero dispatch mask and merge valid bits from two integer-constructed masks. Rows (15,6), (255,255), (0,1) yield [2, 8, 0].

```cpp
#include <asc/std/bitset>
#include <asc/std/cstddef>

__global__ void channels_bitset_bitset(const unsigned* input, unsigned* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    using Channels = asc::std::bitset<8>;
    const Channels requested(input[2 * row]);
    const Channels available(input[2 * row + 1]);
    Channels selected;
    selected |= requested & available;
    output[row] = static_cast<unsigned>(selected.count());
}
```

## Related APIs

- [API list for this header](asc_std_bitset.md)
