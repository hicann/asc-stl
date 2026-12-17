# asc::gm_span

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

Header: `<asc/memory>`.

`asc::gm_span<T>` is a non-owning contiguous GM memory view that stores a pointer to the first element and the element count; it can be used for access, slicing, and byte-count queries.

GM stands for Global Memory, the data space accessible from the device side; the view requires the underlying storage to be located in GM and to remain accessible while the view is in use. For an overview of the memory views and memory space interfaces provided by `<asc/memory>`, see [asc/memory header notes](asc_memory.md).

## Declaration

```cpp
constexpr gm_span() noexcept;
constexpr gm_span(pointer data, size_type size) noexcept;
```

## Constraints

- With assertions enabled, `operator[]` checks `index < size()` and `size_bytes()` checks that the byte count fits in `size_type`. Out-of-range slices still return an empty view.
- In AI Core SIMD programming, element subscript access returns a reference that preserves the GM (`__gm__`) address space and the element's const qualification; on Host it is a plain reference.
- The view does not manage the storage lifetime.
- The underlying GM region must remain valid while the view is in use.
- The valid range of operator[] indices is guaranteed by the caller.
- first/last/subspan slicing uses fail-closed semantics: when the count or offset goes beyond [0, size()], an empty view is returned and no wrapped-around pointer is produced.

## Example

Scale the supplied contiguous storage in place. With input 1, 2, 3 and factor 2, the same storage contains 2, 4, 6.

```cpp
#include <asc/memory>

__aicore__ inline void scale_tile(__gm__ float* data, unsigned count, float factor)
{
    asc::gm_span<float> tile(data, count);
    for (unsigned i = 0; i < tile.size(); ++i) {
        tile[i] *= factor;
    }
}
```

## Related APIs

- [API list for this header](asc_memory.md)
