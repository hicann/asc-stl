# Header asc/std/compare

Provides three-way comparison result categories and comparison helpers

## Usage

```cpp
#include <asc/std/compare>
```

See [is_eq](is_eq.md) for a kernel call and its output. The parameter is a partial_ordering. The first four calls ask whether less, equivalent, greater and unordered mean “equivalent”. For unordered the result is 0. The last two calls implicitly convert a strong equal and a weak greater result to partial_ordering.

In C++17, the header exposes the three comparison classes, their operators and conversions, six predicates and three fallback comparator types. C++20 also exposes compare_three_way, and the fallback comparators can use a user-defined three-way operator. The named outcomes such as less and unordered are static objects of their category class.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::compare_partial_order_fallback](compare_partial_order_fallback.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::compare_strong_order_fallback](compare_strong_order_fallback.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::compare_three_way](compare_three_way.md) | Class | C++20+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::compare_weak_order_fallback](compare_weak_order_fallback.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_eq](is_eq.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_gt](is_gt.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_gteq](is_gteq.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_lt](is_lt.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_lteq](is_lteq.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::is_neq](is_neq.md) | Function | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::partial_ordering](partial_ordering.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::strong_ordering](strong_ordering.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::weak_ordering](weak_ordering.md) | Class | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`strong_ordering` — `operator==, operator!=, operator<, operator<=, operator>, operator>=`](strong_ordering.md) | Free functions | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`weak_ordering` — `operator==, operator!=, operator<, operator<=, operator>, operator>=`](weak_ordering.md) | Free functions | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [`partial_ordering` — `operator==, operator!=, operator<, operator<=, operator>, operator>=`](partial_ordering.md) | Free functions | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
