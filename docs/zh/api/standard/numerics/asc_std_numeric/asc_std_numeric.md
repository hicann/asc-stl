# 头文件asc/std/numeric

提供归约、扫描、内积、差分和序列生成等数值算法

## 使用方式

```cpp
#include <asc/std/numeric>
```

Kernel 示例见 [midpoint](midpoint.md)。两个 int 的中点为 3.5，整数结果向第一个参数取整，因此交换顺序得到 3 和 4。两个 float 返回 3.5f，比较结果写入 1。同一数组的两个 int 指针返回中间元素的地址，距起点 2 个元素。

本头文件中的 `asc::std` 数值算法可在 C++17 和 C++20 的 Kernel 中直接调用。七项异步并行接口另由 `<asc/algorithm>` 提供，属于 `asc::parallel`。在定义 `CANN_ASC_STL_USE_SIMT_LAUNCH` 的 Clang 构建中，Host 可用 `asc::device_policy` 提交任务，获取 `execution_status`，结果写入调用方指定的设备全局内存。各对应页面给出独立的并行入口链接。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::accumulate](accumulate.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::adjacent_difference](adjacent_difference.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::exclusive_scan](exclusive_scan.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::gcd](gcd.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::inclusive_scan](inclusive_scan.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::inner_product](inner_product.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::iota](iota.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::lcm](lcm.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::midpoint](midpoint.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::partial_sum](partial_sum.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::reduce](reduce.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::saturating_add](saturating_add.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::saturating_cast](saturating_cast.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::saturating_div](saturating_div.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::saturating_mul](saturating_mul.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::saturating_sub](saturating_sub.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::transform_exclusive_scan](transform_exclusive_scan.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::transform_inclusive_scan](transform_inclusive_scan.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::transform_reduce](transform_reduce.md) | 函数模板 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
