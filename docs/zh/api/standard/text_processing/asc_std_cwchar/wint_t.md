# asc::std::wint_t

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

头文件路径为：`<asc/std/cwchar>`、`<asc/std/cwctype>`。

`asc::std::wint_t`标识当前ABI对应的时间、字符转换或宽字符类型。

该接口的可用位置为Host（完整接口）、Device（C locale相关接口）。

标准语义参考：[cppreference `cwchar`](https://en.cppreference.com/w/cpp/header/cwchar)。

## 声明

Host保留系统类型身份：

```cpp
namespace asc::std {
using wint_t = ::std::wint_t;
}
```

Device使用无符号整数表示：

```cpp
namespace asc::std {
using wint_t = unsigned int;
}
```

## 约束说明

- Host行为遵循系统`<cwchar>`提供的同名接口；字符转换和排序受当前C语言区域设置影响。
- 类型宽度、取值范围和哨兵值由编译目标决定，不应假设与另一平台相同。

## 调用示例

### SIMT · 保留转换返回的流结束标志

先在 wint_t 中保存单字节转换结果，再区分失败、空字符和普通字符。分别写 -1、0、1。 一维网格每线程处理一条。`[128,0,65]` 对应 `[-1,0,1]`。

```cpp
#include <asc/std/cwchar>
#include <asc/std/cstddef>

__global__ void tag_conversion_status(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::wint_t unit = asc::std::btowc(input[i]);
    output[i] = unit == WEOF ? -1 : (unit != 0);
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwchar.md)
