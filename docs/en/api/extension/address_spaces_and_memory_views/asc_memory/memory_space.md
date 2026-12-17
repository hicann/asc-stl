# asc::memory_space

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

`asc::memory_space` identifies the address space where memory resides, including Host, GM, UB, and thread-local storage.

## Declaration

```cpp
namespace asc {
enum class memory_space { host, global, unified_buffer, local };
}  // namespace asc
```

## Constraints

- Provides non-owning address space views, an explicit arena, and temporary storage.

## Example

Clear the local scalar scratch buffer. A workspace of 16 bytes receives exactly 16 zero bytes.

```cpp
#include <asc/memory>

__aicore__ inline void clear_local_workspace(unsigned char* buffer, unsigned bytes)
{
    asc::temporary_storage_ref scratch(buffer, bytes, asc::memory_space::local);
    auto* data = static_cast<unsigned char*>(scratch.data());
    for (unsigned i = 0; i < scratch.size_bytes(); ++i) {
        data[i] = 0;
    }
}
```

## Related APIs

- [API list for this header](asc_memory.md)
