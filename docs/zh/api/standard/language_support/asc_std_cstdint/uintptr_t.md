# asc::std::uintptr_t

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

头文件路径为：`<asc/std/cstdint>`。

`asc::std::uintptr_t`是可保存 `void*` 转换结果的无符号整数类型。转换回 `void*` 后，结果与原来的指针相等。

标准语义参考：[cppreference `cstdint`](https://en.cppreference.com/w/cpp/header/cstdint)。

## 声明

```cpp
namespace asc::std {
using ::uintptr_t;
} // namespace asc::std
```

## 约束说明

可将有效的对象指针转为 `void*` 再做往返转换。整数值本身无法说明地址上是否有可访问的对象。

## 调用示例

`out` 指向能容纳 2 个 `int` 的全局内存。将指向 Kernel 局部 int 的 void 指针存为 uintptr_t，再转回 void 指针。往返后地址相等。该整数类型无符号，转换 −1 得到最大值。预期写入 `[1, 1]`。

```cpp
#include <asc/std/cstdint>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_uintptr_t(__gm__ int* out)
{
    using T = s::uintptr_t;
    int sample = 7;
    void* address = &sample;
    T saved = reinterpret_cast<T>(address);
    void* restored = reinterpret_cast<void*>(saved);
    out[0] = restored == address;
    out[1] = static_cast<T>(-1) > 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
