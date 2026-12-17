# asc::is_aligned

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

头文件为 `<asc/memory>`。

`asc::is_aligned`检查整数地址值或指针是否满足给定字节对齐要求。

## 函数原型

### 原型1

```cpp
namespace asc {
template<class Integer> constexpr bool is_aligned(Integer value, Integer alignment) noexcept;
} // namespace asc
```

### 原型2

```cpp
namespace asc {
template<class T> constexpr bool is_aligned(T* pointer, asc::std::size_t alignment) noexcept;
} // namespace asc
```

## 参数说明

整数重载检查 `value` 能否被 `alignment` 整除。指针重载只检查 `pointer` 的地址，`alignment` 按字节计。

## 返回值说明

对齐值非零且数值或地址能被它整除时返回 `true`。对齐值为 0 时返回 `false`。

## 约束说明

- 整数重载中，`alignment == -1` 时任何整数都对齐，包括最小有符号整数。
对齐值可以是任意正整数。例如，`is_aligned(21, 7)` 返回 `true`。

## 调用示例

为 UB 内相邻两行计算以字节计的间距。每行 60 字节时，函数返回 64，行末预留 4 字节。

```cpp
#include <asc/memory>

__aicore__ inline unsigned tile_pitch(unsigned bytes)
{
    return asc::is_aligned(bytes, 32u) ? bytes : asc::aligned_size(bytes, 32u);
}
```

## 关联API

- [本头文件的接口列表](asc_memory.md)
