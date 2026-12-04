# 算法、数值与工具的修订宏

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

表中每个宏表示本库实现的一个标准特性修订。年月值可用于比较所需的最低修订。

## 声明

这些宏不接收参数。定义时展开为带 L 后缀的 long 整数常量。

| 输出下标 | 公开宏 | 修订值 | 使用该特性的头文件 | 对应功能 |
| --- | --- | --- | --- | --- |
| 0 | `CANN_ASC_STL_LIB_as_const` | `201510L` | `<asc/std/utility>` | 保留左值对象身份，拒绝 const 右值 |
| 1 | `CANN_ASC_STL_LIB_bitops` | `201907L` | `<asc/std/bit>` | 计数、旋转及零输入边界，限制无符号整数 |
| 2 | `CANN_ASC_STL_LIB_byte` | `201603L` | `<asc/std/cstddef>` | byte 枚举、按位/移位操作及 to_integer |
| 3 | `CANN_ASC_STL_LIB_clamp` | `201603L` | `<asc/std/algorithm>` | 默认/自定义比较，返回选定实参的引用 |
| 4 | `CANN_ASC_STL_LIB_constexpr_numeric` | `201911L` | `<asc/std/numeric>` | 累加、内积、归约、扫描、相邻差与 iota 的常量求值 |
| 5 | `CANN_ASC_STL_LIB_endian` | `201907L` | `<asc/std/bit>` | little/big/native 枚举，依据当前目标字节序 |
| 6 | `CANN_ASC_STL_LIB_exchange_function` | `201304L` | `<asc/std/utility>` | 移动旧值、赋新值并返回旧值 |
| 7 | `CANN_ASC_STL_LIB_gcd_lcm` | `201606L` | `<asc/std/numeric>` | 混合整型、正负值、零及共同结果类型 |
| 8 | `CANN_ASC_STL_LIB_int_pow2` | `202002L` | `<asc/std/bit>` | has_single_bit/bit_ceil/bit_floor/bit_width，含零与边界 |
| 9 | `CANN_ASC_STL_LIB_integer_comparison_functions` | `202002L` | `<asc/std/utility>` | 六种有符号/无符号安全比较及 in_range |
| 10 | `CANN_ASC_STL_LIB_integer_sequence` | `201304L` | `<asc/std/utility>` | 整型序列、索引序列及生成别名 |
| 11 | `CANN_ASC_STL_LIB_make_reverse_iterator` | `201402L` | `<asc/std/iterator>` | 逆向迭代器工厂 |
| 12 | `CANN_ASC_STL_LIB_raw_memory_algorithms` | `201606L` | `<asc/std/memory>` | 未初始化的移动/默认及值构造、销毁和异常回滚；不报告 202411 的 constexpr 修订 |
| 13 | `CANN_ASC_STL_LIB_robust_nonmodifying_seq_ops` | `201304L` | `<asc/std/algorithm>` | equal/mismatch/is_permutation 的双范围重载 |
| 14 | `CANN_ASC_STL_LIB_sample` | `201603L` | `<asc/std/algorithm>` | 输入/前向遍历分派及有界均匀采样 |
| 15 | `CANN_ASC_STL_LIB_shift` | `201806L` | `<asc/std/algorithm>` | 经典 shift_left/right，前向及双向遍历；不报告 202202 的 ranges 重载 |
| 16 | `CANN_ASC_STL_LIB_ssize` | `201902L` | `<asc/std/iterator>` | 容器与内建数组的有符号长度 |
| 17 | `CANN_ASC_STL_LIB_to_address` | `201711L` | `<asc/std/memory>` | 原始指针、pointer_traits 定制及递归 operator-> |
| 18 | `CANN_ASC_STL_LIB_to_array` | `201907L` | `<asc/std/array>` | 复制/移动内建数组，去 cv，拒绝多维数组 |
| 19 | `CANN_ASC_STL_LIB_to_underlying` | `202102L` | `<asc/std/utility>` | 枚举到准确底层类型的 constexpr/noexcept 转换 |
| 20 | `CANN_ASC_STL_LIB_unreachable` | `202202L` | `<asc/std/utility>` | noreturn、noexcept 的不可达标记 |

## 约束说明

当前实现对 C++17 和 C++20 均定义表中各宏。查询宏时包含 `<asc/std/version>`，调用特性时包含表中对应的头文件。

## 调用示例

以一个 AI Core 执行，`out` 指向至少能放入 21 个 int 的全局内存。每个位置按表中顺序写入年月整数。Ascend 950 上，C++17 与 C++20 的预期结果均为 `[201510, 201907, 201603, 201603, 201911, 201907, 201304, 201606, 202002, 202002, 201304, 201402, 201606, 201304, 201603, 201806, 201902, 201711, 201907, 202102, 202202]`。

```cpp
#include <asc/std/version>

extern "C" __global__ __vector__ void example_version_algorithm_revision_macros(__gm__ int* out)
{
    out[0] = static_cast<int>(CANN_ASC_STL_LIB_as_const);
    out[1] = static_cast<int>(CANN_ASC_STL_LIB_bitops);
    out[2] = static_cast<int>(CANN_ASC_STL_LIB_byte);
    out[3] = static_cast<int>(CANN_ASC_STL_LIB_clamp);
    out[4] = static_cast<int>(CANN_ASC_STL_LIB_constexpr_numeric);
    out[5] = static_cast<int>(CANN_ASC_STL_LIB_endian);
    out[6] = static_cast<int>(CANN_ASC_STL_LIB_exchange_function);
    out[7] = static_cast<int>(CANN_ASC_STL_LIB_gcd_lcm);
    out[8] = static_cast<int>(CANN_ASC_STL_LIB_int_pow2);
    out[9] = static_cast<int>(CANN_ASC_STL_LIB_integer_comparison_functions);
    out[10] = static_cast<int>(CANN_ASC_STL_LIB_integer_sequence);
    out[11] = static_cast<int>(CANN_ASC_STL_LIB_make_reverse_iterator);
    out[12] = static_cast<int>(CANN_ASC_STL_LIB_raw_memory_algorithms);
    out[13] = static_cast<int>(CANN_ASC_STL_LIB_robust_nonmodifying_seq_ops);
    out[14] = static_cast<int>(CANN_ASC_STL_LIB_sample);
    out[15] = static_cast<int>(CANN_ASC_STL_LIB_shift);
    out[16] = static_cast<int>(CANN_ASC_STL_LIB_ssize);
    out[17] = static_cast<int>(CANN_ASC_STL_LIB_to_address);
    out[18] = static_cast<int>(CANN_ASC_STL_LIB_to_array);
    out[19] = static_cast<int>(CANN_ASC_STL_LIB_to_underlying);
    out[20] = static_cast<int>(CANN_ASC_STL_LIB_unreachable);
}
```

## 关联API

- [修订宏的用法](feature_test_macros.md)
- [头文件 API 清单](asc_std_version.md)
