# Header asc/numeric

[Browse declarations, parameters and examples by API name](api_reference.md)

[Experimental entry point, signatures and use cases](../../../../guide/experimental/numeric.md)

Provides checked scalar integer arithmetic and conversions with optional results.

| API | Kind | Language | Context |
| --- | --- | --- | --- |
| [asc::add_overflow](add_overflow.md) | Function template | C++17 / C++20 | Host / SIMD / SIMT |
| [asc::sub_overflow](sub_overflow.md) | Function template | C++17 / C++20 | Host / SIMD / SIMT |
| [asc::mul_overflow](mul_overflow.md) | Function template | C++17 / C++20 | Host / SIMD / SIMT |
| [asc::div_overflow](div_overflow.md) | Function template | C++17 / C++20 | Host / SIMD / SIMT |
| [asc::overflow_cast](overflow_cast.md) | Function template | C++17 / C++20 | Host / SIMD / SIMT |

Addition, subtraction, multiplication and division can return `asc::std::optional<T>` or write to an output reference. Checked conversion returns `asc::std::optional<To>`.

**Migrating existing calls**

Replace `!r.failed` with `r.has_value()` and read `*r` in the success branch where you previously read `r.value`. Output-reference overloads continue to return `true` and write zero on failure.

The five ordinary saturation extensions, narrow and narrow_cast are removed. Use overflow_cast for checked conversions and static_cast for unchecked conversions. Ordinary saturation remains subject to standard-layer version planning; this change does not add or claim standard saturation conformance.
