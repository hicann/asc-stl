# asc::std::wmemset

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

头文件路径为：`<asc/std/cwchar>`。

`asc::std::wmemset`把指定数量的wchar_t元素写成同一个wchar_t元素值。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

```cpp
namespace asc::std {
wchar_t* wmemset(wchar_t* destination, wchar_t value, size_t count) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `destination` | 输出 | 用于接收结果的目标存储。本调用为同步执行，返回时写入已完成；目标存储在调用期间保持有效即可，且须为待写入内容预留足够空间。 |
| `value` | 输入 | 填充用的宽字符。 |
| `count` | 输入 | 写入的wchar_t元素数。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `wchar_t *` | 返回目标缓冲区的起始指针。 |

## 约束说明

- 开启断言时检查本次访问所需的指针。
- 18个标准函数名及23个可调用签名：wmemcpy/wmemmove/wmemchr/wmemcmp/wmemset、wcscpy/wcsncpy/wcscat/wcsncat、wcschr/wcsrchr、wcscmp/wcsncmp、wcsspn/wcscspn/wcspbrk/wcsstr/wcslen。
- 5个查找函数包含const与可变指针重载。
- Host委托系统，Device纯计算实现。
- Host、AI Core SIMD编程 和AI Core SIMT编程兼容plain-pointer域。

## 调用示例

### SIMT · 补齐三列标签张量

输入是每行有效码元数（0 到 3），有效位置写 X，其余位置用下划线补齐。 一维网格每线程处理一行。输入 `[0,2,3]` 得到 `[95,95,95,88,88,95,88,88,88]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void pad_wide_rows(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned used = static_cast<unsigned>(input[i]);
    wchar_t row[3] = {L'X', L'X', L'X'};
    asc::std::wmemset(row + used, L'_', 3 - used);
    for (unsigned j = 0; j < 3; ++j) {
        output[3 * i + j] = static_cast<int>(row[j]);
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
