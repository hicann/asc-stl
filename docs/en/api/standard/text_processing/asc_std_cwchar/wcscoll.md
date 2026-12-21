# asc::std::wcscoll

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

Header: `<asc/std/cwchar>`.

`asc::std::wcscoll` compares two wide strings under the current C locale on Host (with the C locale fixed on Device).

This interface is available on Host (full interface) and Device (C locale related interfaces).

Standard semantics reference: [cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar).

## Function Prototype

```cpp
namespace asc::std {
int wcscoll(const wchar_t* left, const wchar_t* right) noexcept;
} // namespace asc::std
```

## Parameters

**Function Parameters**

| Parameter | Input/Output | Description |
| --- | --- | --- |
| `left` | Input | The address of the first character of the left wide string in the comparison, terminated by a null character; compared according to the collation rules of the current locale. |
| `right` | Input | The address of the first character of the right wide string in the comparison, terminated by a null character; compared according to the collation rules of the current locale. |

## Return Value

| Return type | Description |
| --- | --- |
| `int` | Returns a comparison result less than, equal to, or greater than zero, indicating that the left sequence is less than, equal to, or greater than the right sequence, respectively. |

## Constraints

- Assertions check the pointers required for the operation.
- The Host behavior follows the interface of the same name provided by the system `<cwchar>`; character conversion and collation are affected by the current C locale.
- Device uses the C locale as fixed, processes in wide character encoding order, and does not support locale-dependent collation rules.

## Example

### SIMT · Order filter names under the fixed locale

Compare two terminated wide strings to choose a stable ordering, keeping the left item on a tie. Use a one-dimensional grid with one thread per row. `[65,0,0,66,0,0,90,0,0,65,0,0,65,0,0,65,0,0]` gives `[0,1,0]`.

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void order_filter_names(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t* pair = input + 6 * i;
    output[i] = asc::std::wcscoll(pair, pair + 3) <= 0 ? 0 : 1;
}
```

## Related APIs

- [API list for this header](asc_std_cwchar.md)
