# asc::std::wcschr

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

`asc::std::wcschr`查找宽字符串中目标字符的首次出现位置。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 函数原型

### 原型1

```cpp
namespace asc::std {
const wchar_t* wcschr(const wchar_t* input, wchar_t value) noexcept;
} // namespace asc::std
```

### 原型2

```cpp
namespace asc::std {
wchar_t* wcschr(wchar_t* input, wchar_t value) noexcept;
} // namespace asc::std
```

## 参数说明

### 原型1的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `input` | 输入 | 被查找的宽字符串首地址，以空字符结尾；终止空字符也参与匹配。 |
| `value` | 输入 | 待查找首次出现位置的宽字符。 |

### 原型2的参数

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `input` | 输入 | 被查找的宽字符串首地址，以空字符结尾；终止空字符也参与匹配。 |
| `value` | 输入 | 待查找首次出现位置的宽字符。 |

## 返回值说明

| 适用原型 | 返回值类型 | 含义 |
| --- | --- | --- |
| 原型1 | `const wchar_t *` | 返回匹配位置的指针；没有匹配项时返回空指针。 |
| 原型2 | `wchar_t *` | 返回匹配位置的指针；没有匹配项时返回空指针。 |

## 约束说明

- 开启断言时检查本次访问所需的指针。
- 18个标准函数名及23个可调用签名：wmemcpy/wmemmove/wmemchr/wmemcmp/wmemset、wcscpy/wcsncpy/wcscat/wcsncat、wcschr/wcsrchr、wcscmp/wcsncmp、wcsspn/wcscspn/wcspbrk/wcsstr/wcslen。
- 5个查找函数包含const与可变指针重载。
- Host委托系统，Device纯计算实现。
- Host、AI Core SIMD编程 和AI Core SIMT编程兼容plain-pointer域。

## 调用示例

### SIMT · 定位并移除首个范围分隔符

在只读标签中取首个冒号的偏移，再在局部可写副本中用它截断标签，输出偏移和前缀长度。每行以零结尾。 一维网格每线程处理一行。输入 `[65,58,90,0,65,66,67,0]` 得到 `[1,1,-1,3]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void first_scope(const wchar_t* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const wchar_t* row = input + 4 * i;
    const wchar_t* first = asc::std::wcschr(row, L':');
    wchar_t key[4];
    asc::std::wmemcpy(key, row, 4);
    if (wchar_t* split = asc::std::wcschr(key, L':')) {
        *split = 0;
    }
    output[2 * i] = first ? static_cast<int>(first - row) : -1;
    output[2 * i + 1] = static_cast<int>(asc::std::wcslen(key));
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
