# asc::std::mbstate_t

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

头文件路径为：`<asc/std/cuchar>`、`<asc/std/cwchar>`。

`asc::std::mbstate_t`保存多字节字符转换状态；Host与Device使用各自的状态表示。

该接口的可用位置为Host（完整接口）、Device（C locale相关接口）。

标准语义参考：[cppreference `cuchar`](https://en.cppreference.com/w/cpp/header/cuchar)。

## 声明

Host使用系统标准库的状态类型：

```cpp
namespace asc::std {
using ::std::mbstate_t;
}
```

Device使用以下独立状态类型：

```cpp
namespace asc::std {
struct mbstate_t {
    unsigned int state = 0;
};
}
```

## 约束说明

- Host使用系统多字节转换状态类型；首次转换前以`{}`初始化，并在同一字符序列的连续调用间保留对象。
- Device使用无状态单字节转换；`mbstate_t`保留用于兼容接口，不表示支持任意区域设置或多字节续接。

## 调用示例

`out` 指向能容纳 7 个 `int` 的全局内存。用花括号初始化一个 mbstate_t，并把其地址交给同一串转换。字符 7 占一个字节，码元值为 55。传入空的输入指针会复位设备转换状态、写入零码元并返回 0。复用该状态仍能正常读取原字符。 设备专用状态结构有一个 unsigned int 成员。将它暂设为 7，可以观察到非空输入、零长度不会改写状态，而空输入复位后状态为 0。预期写入 `[1, 55, 0, 0, 1, 1, 1]`。

```cpp
#include <asc/std/cuchar>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cuchar_mbstate_t(__gm__ int* out)
{
    s::mbstate_t state{};
    const char text[] = {'7'};
    char32_t unit = U'?';
    out[0] = static_cast<int>(s::mbrtoc32(&unit, text, 1, &state));
    out[1] = static_cast<int>(unit);
    out[2] = static_cast<int>(s::mbrtoc32(&unit, nullptr, 0, &state));
    out[3] = static_cast<int>(unit);
    out[4] = static_cast<int>(s::mbrtoc32(&unit, text, 1, &state));
    state.state = 7;
    const auto rejected = s::mbrtoc32(&unit, text, 0, &state);
    out[5] = rejected == static_cast<s::size_t>(-2) && state.state == 7;
    s::mbrtoc32(nullptr, nullptr, 0, &state);
    out[6] = state.state == 0;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cuchar.md)
