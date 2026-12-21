# asc::std::wmemcmp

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

`asc::std::wmemcmp`按wchar_t元素比较两个内存区。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

```cpp
namespace asc::std {
int wmemcmp(const wchar_t* left, const wchar_t* right, size_t count) noexcept;
} // namespace asc::std
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `left` | 输入 | 参与比较的左侧宽字符数组首地址；至少可读取count个宽字符。 |
| `right` | 输入 | 参与比较的右侧宽字符数组首地址；至少可读取count个宽字符。 |
| `count` | 输入 | 参与逐元素比较的宽字符数量。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `int` | 返回小于零、等于零或大于零的比较结果。 |

## 约束说明

- 开启断言时检查本次访问所需的指针。
- 18个标准函数名及23个可调用签名：wmemcpy/wmemmove/wmemchr/wmemcmp/wmemset、wcscpy/wcsncpy/wcscat/wcsncat、wcschr/wcsrchr、wcscmp/wcsncmp、wcsspn/wcscspn/wcspbrk/wcsstr/wcslen。
- 5个查找函数包含const与可变指针重载。
- Host委托系统，Device纯计算实现。
- Host、AI Core SIMD编程 和AI Core SIMT编程兼容plain-pointer域。

## 调用示例

### SIMT · 比较可能含零的分箱标识

每行由两个双码元键组成，内嵌的零参与比较。 一维网格每线程处理一行。输入 `[0,65,0,66,0,65,0,65]` 得到 `[0,1]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void equal_bin_codes(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t* row = input + 4 * i;
    output[i] = asc::std::wmemcmp(row, row + 2, 2) == 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
