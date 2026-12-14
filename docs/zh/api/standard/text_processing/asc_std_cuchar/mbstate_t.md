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

### SIMT · 按记录隔离转换状态

每条双字节记录从初始状态开始，两次转换共享线程局部的 `state`。设备使用固定 ASCII 规则。输入三行 `AB`、`[0, 65]`、`[90, 128]` 得到长度 `[2, 0, 1]`。使用一维网格覆盖 `count` 条记录，输入与各输出缓冲区独立。

```cpp
#include <asc/std/cuchar>
#include <asc/std/cstddef>

__global__ void check_tag_pairs(const char* rows, unsigned char* lengths, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    asc::std::mbstate_t state{};
    const char* row = rows + 2 * i;
    unsigned char length = 0;
    while (length < 2 && asc::std::mbrtoc32(nullptr, row + length, 1, &state) == 1) {
        ++length;
    }
    lengths[i] = length;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cuchar.md)
