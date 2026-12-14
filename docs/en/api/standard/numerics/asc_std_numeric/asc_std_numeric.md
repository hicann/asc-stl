# Header asc/std/numeric

Provides numeric algorithms such as reduction, scan, inner product, difference, and sequence generation

## Usage

```cpp
#include <asc/std/numeric>
```

A SIMT thread can compute statistics for one record. For example, [reduce](reduce.md) sums a group of histogram counts or finds its peak, and [exclusive_scan](exclusive_scan.md) computes the starting positions of variable-length fields. In vector-core control code, [midpoint](midpoint.md) can locate the half-row to transfer.

The asc::std numeric algorithms in this header can be called inside C++17 and C++20 kernels. Seven asynchronous interfaces belong to asc::parallel and are defined by `<asc/algorithm>`. In Clang builds with `CANN_ASC_STL_USE_SIMT_LAUNCH`, the host submits them with an `asc::device_policy`, receives an `execution_status` and reads results from the designated device global-memory outputs after completion. Each corresponding API page links to its parallel entry point.

## API List

| API | Kind | C++ Mode | Availability | Product Support |
| --- | --- | --- | --- | --- |
| [asc::std::accumulate](accumulate.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::adjacent_difference](adjacent_difference.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::exclusive_scan](exclusive_scan.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::gcd](gcd.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::inclusive_scan](inclusive_scan.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::inner_product](inner_product.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::iota](iota.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::lcm](lcm.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::midpoint](midpoint.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::partial_sum](partial_sum.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::reduce](reduce.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::saturating_add](saturating_add.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::saturating_cast](saturating_cast.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::saturating_div](saturating_div.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::saturating_mul](saturating_mul.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::saturating_sub](saturating_sub.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::transform_exclusive_scan](transform_exclusive_scan.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::transform_inclusive_scan](transform_inclusive_scan.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
| [asc::std::transform_reduce](transform_reduce.md) | Function template | C++17+ | Host, AI Core SIMD programming, AI Core SIMT programming | Ascend 950 |
