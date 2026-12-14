# asc::std::wctype_t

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

`asc::std::wctype_t` 保存 wctype 返回的宽字符分类描述符。

标准语义参考：[cppreference `cwctype`](https://en.cppreference.com/w/cpp/header/cwctype)。

## 声明

Host 使用系统标准库定义的类型。

```cpp
namespace asc::std {
using wctype_t = ::std::wctype_t;
}
```

设备端使用 `unsigned int`。

```cpp
namespace asc::std {
using wctype_t = unsigned int;
}
```

## 约束说明

保存同一环境中 `wctype` 返回的标识，查询成功后再传给 `iswctype`。设备端虽然用整数表示标识，调用方仍应按分类名查询，避免依赖具体数值。

## 调用示例

### SIMT · 复用分类描述符检查整行

每行有三个码元，描述符在行内复用，输出属于 alnum 类的码元数。每线程处理一条记录，输入 `[65,49,95,97,50,51]` 时输出 `[2,3]`。

```cpp
#include <asc/std/cwctype>
#include <asc/std/cstddef>

__global__ void valid_name_row(const int* input, int* output, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::wctype_t key_unit = asc::std::wctype("alnum");
    int accepted = 0;
    for (unsigned j = 0; j < 3; ++j) {
        accepted += asc::std::iswctype(input[3 * i + j], key_unit) != 0;
    }
    output[i] = accepted;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cwctype.md)
