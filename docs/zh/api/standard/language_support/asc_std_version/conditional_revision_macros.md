# 依赖编译条件的修订宏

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

| 输出下标 | 公开宏 | 修订值 | 使用该特性的头文件 | 对应功能 | 定义条件 |
| --- | --- | --- | --- | --- | --- |
| 0 | `CANN_ASC_STL_LIB_launder` | `201606L` | `<asc/std/new>` | 取得指向原地址中新对象的指针 | 有 __builtin_launder（或 GCC 路径） |
| 1 | `CANN_ASC_STL_LIB_addressof_constexpr` | `201603L` | `<asc/std/memory>` | constexpr 真地址，绕过重载 operator& | 有 __builtin_addressof（或 GCC 路径） |
| 2 | `CANN_ASC_STL_LIB_bit_cast` | `201806L` | `<asc/std/bit>` | 等尺寸平凡复制类型、常量求值、非默认构造目标 | 有 constexpr bit_cast 内建；memcpy 回退时未定义 |
| 3 | `CANN_ASC_STL_LIB_has_unique_object_representations` | `201606L` | `<asc/std/type_traits>` | 完整对象表示判定及变量模板 | 编译器有 __has_unique_object_representations |
| 4 | `CANN_ASC_STL_LIB_is_aggregate` | `201703L` | `<asc/std/type_traits>` | 聚合判定及变量模板 | 编译器有 __is_aggregate |
| 5 | `CANN_ASC_STL_LIB_is_final` | `201402L` | `<asc/std/type_traits>` | final 类判定及变量模板 | 编译器有 __is_final |
| 6 | `CANN_ASC_STL_LIB_is_constant_evaluated` | `201811L` | `<asc/std/type_traits>` | 判断表达式是否在编译时按常量求值 | 有可靠 is_constant_evaluated 内建；否则未定义 |
| 7 | `CANN_ASC_STL_LIB_source_location` | `201907L` | `<asc/std/source_location>` | 在调用处记录文件、函数、行号和列号 | 仅 Host C++20 且有 consteval 和调用点内建；C++17/Device 未定义 |

## 约束说明

先用 `defined` 判断该宏是否存在，再读取年月值。设备端 `CANN_ASC_STL_HAS_SOURCE_LOCATION` 为 1，可以使用行列号接口；完整修订还要求字符串观察接口，因此设备端没有 `CANN_ASC_STL_LIB_source_location`。

## 调用示例

以一个 AI Core 执行，`out` 指向至少能放入 8 个 int 的全局内存。每个位置按表中顺序写入年月整数。宏未定义时该位置写 0。Ascend 950 上，C++17 与 C++20 的预期结果均为 `[201606, 201603, 201806, 201606, 201703, 201402, 201811, 0]`。

```cpp
#include <asc/std/version>

extern "C" __global__ __vector__ void example_version_conditional_revision_macros(__gm__ int* out)
{
#if defined(CANN_ASC_STL_LIB_launder)
    out[0] = static_cast<int>(CANN_ASC_STL_LIB_launder);
#else
    out[0] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_addressof_constexpr)
    out[1] = static_cast<int>(CANN_ASC_STL_LIB_addressof_constexpr);
#else
    out[1] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_bit_cast)
    out[2] = static_cast<int>(CANN_ASC_STL_LIB_bit_cast);
#else
    out[2] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_has_unique_object_representations)
    out[3] = static_cast<int>(CANN_ASC_STL_LIB_has_unique_object_representations);
#else
    out[3] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_is_aggregate)
    out[4] = static_cast<int>(CANN_ASC_STL_LIB_is_aggregate);
#else
    out[4] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_is_final)
    out[5] = static_cast<int>(CANN_ASC_STL_LIB_is_final);
#else
    out[5] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_is_constant_evaluated)
    out[6] = static_cast<int>(CANN_ASC_STL_LIB_is_constant_evaluated);
#else
    out[6] = 0;
#endif
#if defined(CANN_ASC_STL_LIB_source_location)
    out[7] = static_cast<int>(CANN_ASC_STL_LIB_source_location);
#else
    out[7] = 0;
#endif
}
```

## 关联API

- [修订宏的用法](feature_test_macros.md)
- [头文件 API 清单](asc_std_version.md)
