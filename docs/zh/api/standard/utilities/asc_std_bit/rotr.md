# asc::std::rotr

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

头文件路径为：`<asc/std/bit>`。

`asc::std::rotr` 按 int 参数 count 指定的位数循环向右移动无符号值。负数改为向相反方向旋转。

标准语义参考：[cppreference `bit`](https://en.cppreference.com/w/cpp/header/bit)。

## 函数原型

```cpp
namespace asc::std {
template<class T> [[nodiscard]] constexpr T rotr(const T value, const int count) noexcept;
} // namespace asc::std
```

## 参数说明

**模板参数**

| 参数名 | 描述 |
| --- | --- |
| `T` | 无符号整数类型。 |

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `value` | 输入 | 待循环右移的无符号整数值；移出的低位回填到高位。 |
| `count` | 输入 | 循环右移的位数；按T的位宽取模后生效，可为不小于位宽的值。 |

## 返回值说明

| 返回类型 | 含义 |
| --- | --- |
| `T` | 旋转后的无符号值。实际旋转量按 T 的位宽取余，移出的一端回到另一端。 |

## 约束说明

可传入 `unsigned char`、`unsigned short`、`unsigned int`、`unsigned long` 或 `unsigned long long`。编译目标启用 128 位整数扩展时也接受 `__uint128_t`。

## 调用示例

由一个 AI Core 将结果写入 `out`，输出缓冲区至少容纳 3 个 `int`。输入为 8 位的 10000001，位移量为 int。正数表示右转，移出的位回到另一端。负数反转方向，转满 8 位后恢复原值 129。预期依次写入 `[192, 3, 129]`。

```cpp
#include <asc/std/bit>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_rotr(__gm__ int* out)
{
    const unsigned char bits = 0x81;
    out[0] = s::rotr(bits, 1);
    out[1] = s::rotr(bits, -1);
    out[2] = s::rotr(bits, 8);
}
```

## 关联API

- [本头文件的接口列表](asc_std_bit.md)
