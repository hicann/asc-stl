# asc::std::wctrans_t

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

头文件路径为：`<asc/std/cwctype>`。

`asc::std::wctrans_t` 保存 wctrans 返回的宽字符转换描述符。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 声明

Host 使用系统标准库定义的类型。

```cpp
namespace asc::std {
using wctrans_t = ::std::wctrans_t;
}
```

设备端使用 `unsigned int`。

```cpp
namespace asc::std {
using wctrans_t = unsigned int;
}
```

## 约束说明

保存同一环境中 `wctrans` 返回的标识，查询成功后再传给 `towctrans`。Host 使用系统库的类型，不能假定转换标识是整数。

## 调用示例

### SIMT · 复用转换描述符规范化前缀

每行两个码元共用一个转换描述符，输出规范化后的前缀。每线程处理一条记录，输入 `[97,122,946,98]` 时输出 `[65,90,946,66]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void uppercase_prefix(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::wctrans_t upper = asc::std::wctrans("toupper");
    for (unsigned j = 0; j < 2; ++j) {
        output[2 * i + j] = static_cast<int>(asc::std::towctrans(input[2 * i + j], upper));
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
