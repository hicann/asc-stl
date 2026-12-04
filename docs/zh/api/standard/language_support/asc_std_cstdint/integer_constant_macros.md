# 整数常量构造宏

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

头文件为 `<asc/std/cstdint>`。

`INTN_C`、`UINTN_C`（N 取 8、16、32 或 64） 将字面量构造成对应最小宽度整数类型经过整数提升后的常量表达式；INTMAX_C、UINTMAX_C 使用最大宽度类型。较小的无符号类型经过提升后，结果类型也可能为 int。

## 声明

每个宏接受一个可用相应类型表示的无后缀整数字面量，例如 INT16_C(0x1234)。

`INT8_C`, `UINT8_C`, `INT16_C`, `UINT16_C`, `INT32_C`, `UINT32_C`, `INT64_C`, `UINT64_C`, `INTMAX_C`, `UINTMAX_C`

## 约束说明

参数应是单个无后缀整数字面量，不能传变量或任意表达式。需要负常量时，在宏调用外使用负号，例如 `-INT32_C(7)`。

## 调用示例

`out` 指向能容纳 10 个 `int` 的全局内存。每项分别验证字面量的数值和表达式类型。对对应别名的零值使用一元正号，可得到该类型经过整数提升后的类型。顺序为 8、16、32、64、MAX，每对先有符号再无符号。预期输出 `[1, 1, 1, 1, 1, 1, 1, 1, 1, 1]`。

```cpp
#include <asc/std/cstdint>
#include <asc/std/type_traits>

namespace s = asc::std;

extern "C" __global__ __vector__ void example_cstdint_integer_constant_macros(__gm__ int* out)
{
    out[0] = INT8_C(0x7f) == 0x7f &&
        s::is_same_v<decltype(INT8_C(0x7f)), decltype(+s::int_least8_t{})>;
    out[1] = UINT8_C(0xff) == 0xff &&
        s::is_same_v<decltype(UINT8_C(0xff)), decltype(+s::uint_least8_t{})>;
    out[2] = INT16_C(0x1234) == 0x1234 &&
        s::is_same_v<decltype(INT16_C(0x1234)), decltype(+s::int_least16_t{})>;
    out[3] = UINT16_C(0x1234) == 0x1234 &&
        s::is_same_v<decltype(UINT16_C(0x1234)), decltype(+s::uint_least16_t{})>;
    out[4] = INT32_C(0x12345678) == 0x12345678 &&
        s::is_same_v<decltype(INT32_C(0x12345678)), decltype(+s::int_least32_t{})>;
    out[5] = UINT32_C(0x12345678) == 0x12345678 &&
        s::is_same_v<decltype(UINT32_C(0x12345678)), decltype(+s::uint_least32_t{})>;
    out[6] = INT64_C(0x100000001) == 0x100000001 &&
        s::is_same_v<decltype(INT64_C(0x100000001)), decltype(+s::int_least64_t{})>;
    out[7] = UINT64_C(0x100000001) == 0x100000001 &&
        s::is_same_v<decltype(UINT64_C(0x100000001)), decltype(+s::uint_least64_t{})>;
    out[8] = INTMAX_C(0x123456789) == 0x123456789 &&
        s::is_same_v<decltype(INTMAX_C(0x123456789)), decltype(+s::intmax_t{})>;
    out[9] = UINTMAX_C(0x123456789) == 0x123456789 &&
        s::is_same_v<decltype(UINTMAX_C(0x123456789)), decltype(+s::uintmax_t{})>;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdint.md)
