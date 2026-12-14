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

### SIMT · 在局部诊断对象析构后写出行号

负数表示缺失的分块编号。在作用域内取出行号，位置对象离开作用域后，线程将该整数写到输出。输入 `[3, -1]` 得到 `[0, L]`，`L` 是创建 `issue` 的行号。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/source_location>
#include <asc/std/cstddef>

__global__ void export_marker(const int* values, unsigned* audit, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    unsigned marker = 0;
    if (values[i] < 0) {
        const auto issue = asc::std::source_location::current();
        marker = issue.line();
    }
    audit[i] = marker;
}
```

## 关联API

- [本头文件的接口列表](asc_std_source_location.md)
