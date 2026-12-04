# asc::std::source_location::~source_location

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：支持
<!-- end id1 -->
<!-- npu="A3" id2 -->
- Atlas A3系列产品：不支持
<!-- end id2 -->
<!-- npu="910b" id3 -->
- Atlas A2系列产品：不支持
<!-- end id3 -->
<!-- npu="310b" id4 -->
- Atlas 200I/500 A2推理产品：不支持
<!-- end id4 -->
<!-- npu="310p" id5 -->
- Atlas推理系列产品AI Core：不支持
<!-- end id5 -->
<!-- npu="310p" id6 -->
- Atlas推理系列产品Vector Core：不支持
<!-- end id6 -->
<!-- npu="910" id7 -->
- Atlas训练系列产品：不支持
<!-- end id7 -->

## 功能说明

头文件路径为：`<asc/std/source_location>`。

`asc::std::source_location::~source_location`销毁`source_location`对象并结束其生命周期。

标准语义参考：[cppreference `source_location`](https://en.cppreference.com/w/cpp/header/source_location)。

## 函数原型

```cpp
#if __cplusplus >= 202002L
constexpr ~source_location() noexcept;
#else
~source_location() noexcept;
#endif
```

## 参数说明

无参数。

## 返回值说明

无返回值。

## 约束说明

析构函数由编译器隐式生成，对象离开作用域时调用。它不会释放文件名或函数名指针指向的存储。

## 调用示例

`out` 指向可容纳 1 个 `int` 的全局内存。离开内层作用域时，局部位置对象自动析构，无需额外参数。事先读出的行号保存在独立的无符号整数中，作用域结束后仍为 43。预期写入 `[43]`。

```cpp
#include <asc/std/source_location>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_source_location_source_location_destructor_source_location(__gm__ int* out)
{
    s::uint_least32_t saved = 0;
    {
        const auto here = s::source_location::current(nullptr, nullptr, 43, 2);
        saved = here.line();
    }
    out[0] = static_cast<int>(saved);
}
```

## 关联API

- [本头文件的接口列表](asc_std_source_location.md)
