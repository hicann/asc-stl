# 头文件asc/std/compare

提供三路比较结果类别和比较辅助工具

## 使用方式

```cpp
#include <asc/std/compare>
```

[稀疏索引归并](strong_ordering.md)按比较结果决定取左项、右项或合并同列。[按置信度生成掩码](is_gteq.md)同时给出逐框筛选和按块向量填充，分数为 NaN 时保留无序语义。

在 C++17 中可使用三种比较结果类、它们的运算符和转换、六个判断函数，以及三种后备比较器类型。C++20 还提供 compare_three_way，后备比较器也可调用自定义的三路比较运算符。less、unordered 等命名结果都是所属类的静态对象。

## API列表

| API | 类型 | C++ 模式 | 可用位置 | 产品支持 |
| --- | --- | --- | --- | --- |
| [asc::std::compare_partial_order_fallback](compare_partial_order_fallback.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::compare_strong_order_fallback](compare_strong_order_fallback.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::compare_three_way](compare_three_way.md) | 类 | C++20+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::compare_weak_order_fallback](compare_weak_order_fallback.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_eq](is_eq.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_gt](is_gt.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_gteq](is_gteq.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_lt](is_lt.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_lteq](is_lteq.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::is_neq](is_neq.md) | 函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::partial_ordering](partial_ordering.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::strong_ordering](strong_ordering.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [asc::std::weak_ordering](weak_ordering.md) | 类 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`strong_ordering` — `operator==, operator!=, operator<, operator<=, operator>, operator>=`](strong_ordering.md) | 自由函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`weak_ordering` — `operator==, operator!=, operator<, operator<=, operator>, operator>=`](weak_ordering.md) | 自由函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
| [`partial_ordering` — `operator==, operator!=, operator<, operator<=, operator>, operator>=`](partial_ordering.md) | 自由函数 | C++17+ | Host、AI Core SIMD编程、AI Core SIMT编程 | Ascend 950 |
