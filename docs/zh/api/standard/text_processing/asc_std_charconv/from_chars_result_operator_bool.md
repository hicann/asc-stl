# asc::std::from_chars_result::operator bool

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

头文件路径为：`<asc/std/charconv>`。

`asc::std::from_chars_result::operator bool`返回转换是否无错误发生：`ec == errc{}`时为true，支持`if (r)`与`r ? a : b`惯用法。

标准语义参考：[cppreference `charconv`](https://en.cppreference.com/w/cpp/header/charconv)。

## 函数原型

```cpp
explicit asc::std::from_chars_result::operator bool() const noexcept;
```

## 参数说明

无参数。

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `bool` | ec等于errc{}（没有转换错误）时为true。 |

## 约束说明

- 结果为true当且仅当错误码等于默认构造的errc。

## 调用示例

### SIMT 编程：为可用的数值字段生成掩码

一个线程检查一个 3 字符的整数特征。结果的布尔转换表示成功解析了数字前缀，再比较停止位置才能判定它是否覆盖整个字段。记录 `["042", "42x", "x42"]` 的掩码为 `[1, 0, 0]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/charconv>
#include <asc/std/cstddef>

__global__ void mark_complete_fields(const char* fields, unsigned char* complete, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const char* first = fields + 3 * i;
    int feature = 0;
    const auto parsed = asc::std::from_chars(first, first + 3, feature);
    complete[i] = parsed && parsed.ptr == first + 3;
}
```

## 关联API

- [本头文件的接口列表](asc_std_charconv.md)
