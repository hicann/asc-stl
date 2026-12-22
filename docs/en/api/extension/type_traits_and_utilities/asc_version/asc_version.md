# Header asc/version

Provides the ASC-STL release date and three extension API delivery flags, and includes the standard-layer `asc_stl_lib_*` feature macros. The four product macros have identical values across Host, SIMD, SIMT and C++17/C++20 compilation for a given package.

```cpp
#include <asc/version>
```

| API | Kind | C++ modes | Availability | Chip dependence |
| --- | --- | --- | --- | --- |
| [asc_stl_lib_version](asc_stl_lib_version.md) | Macro | C++17/C++20 | Host, SIMD, SIMT | None |
| [asc_stl_lib_has_pipeline](asc_stl_lib_has_pipeline.md) | Macro | C++17/C++20 | Host, SIMD, SIMT | None |
| [asc_stl_lib_has_numeric_types](asc_stl_lib_has_numeric_types.md) | Macro | C++17/C++20 | Host, SIMD, SIMT | None |
| [asc_stl_lib_has_cache](asc_stl_lib_has_cache.md) | Macro | C++17/C++20 | Host, SIMD, SIMT | None |

[Product version guide](../../../../guide/product_version.md)
