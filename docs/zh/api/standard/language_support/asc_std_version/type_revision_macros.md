# 类型、调用与元组的修订宏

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
| 0 | `CANN_ASC_STL_LIB_apply` | `201603L` | `<asc/std/tuple>` | 按索引展开并调用 INVOKE；不报告 202506 的新增元编程入口 |
| 1 | `CANN_ASC_STL_LIB_bool_constant` | `201505L` | `<asc/std/type_traits>` | bool 常量的 integral_constant 别名 |
| 2 | `CANN_ASC_STL_LIB_bounded_array_traits` | `201902L` | `<asc/std/type_traits>` | 有界和无界数组的类型及变量模板 |
| 3 | `CANN_ASC_STL_LIB_integral_constant_callable` | `201304L` | `<asc/std/type_traits>` | 常量包装的 constexpr 调用运算符 |
| 4 | `CANN_ASC_STL_LIB_invoke` | `201411L` | `<asc/std/functional>` | 普通函数、成员函数/数据成员，对象/指针/reference_wrapper |
| 5 | `CANN_ASC_STL_LIB_invoke_r` | `202106L` | `<asc/std/functional>` | 约束返回值转换、void 丢弃和 noexcept |
| 6 | `CANN_ASC_STL_LIB_is_invocable` | `201703L` | `<asc/std/type_traits>` | INVOKE 结果、四种可调用/不抛判定和变量模板 |
| 7 | `CANN_ASC_STL_LIB_is_nothrow_convertible` | `201806L` | `<asc/std/type_traits>` | 隐式转换的异常性，含 void 和不可转换输入 |
| 8 | `CANN_ASC_STL_LIB_is_null_pointer` | `201309L` | `<asc/std/type_traits>` | nullptr_t（含 cv）判定 |
| 9 | `CANN_ASC_STL_LIB_is_scoped_enum` | `202011L` | `<asc/std/type_traits>` | 限定枚举与非枚举的安全判定 |
| 10 | `CANN_ASC_STL_LIB_is_swappable` | `201603L` | `<asc/std/type_traits>` | 双向 ADL swap、异常性、不可交换及 void 输入 |
| 11 | `CANN_ASC_STL_LIB_logical_traits` | `201510L` | `<asc/std/type_traits>` | conjunction/disjunction/negation 和惰性短路 |
| 12 | `CANN_ASC_STL_LIB_make_from_tuple` | `201606L` | `<asc/std/tuple>` | 按转发后的元素直接构造对象 |
| 13 | `CANN_ASC_STL_LIB_not_fn` | `201603L` | `<asc/std/functional>` | 保存可调用对象、四种 cv/ref 调用及失败分支；不报告 202306 的无状态形式 |
| 14 | `CANN_ASC_STL_LIB_remove_cvref` | `201711L` | `<asc/std/type_traits>` | 移除引用及顶层 cv，保留数组形状 |
| 15 | `CANN_ASC_STL_LIB_tuple_element_t` | `201402L` | `<asc/std/tuple>` | tuple_element 的类型别名及 cv 传播 |
| 16 | `CANN_ASC_STL_LIB_tuples_by_type` | `201304L` | `<asc/std/utility>`, `<asc/std/tuple>` | pair/tuple 按唯一元素类型取值，保留 cv/ref |
| 17 | `CANN_ASC_STL_LIB_type_identity` | `201806L` | `<asc/std/type_traits>` | 不推导上下文的类型包装及别名 |
| 18 | `CANN_ASC_STL_LIB_unwrap_ref` | `201811L` | `<asc/std/type_traits>` | reference_wrapper 解包及 decay 组合 |
| 19 | `CANN_ASC_STL_LIB_void_t` | `201411L` | `<asc/std/type_traits>` | 任意合法类型包映射到 void |

## 约束说明

当前实现对 C++17 和 C++20 均定义表中各宏。查询宏时包含 `<asc/std/version>`，调用特性时包含表中对应的头文件。

## 调用示例

从只读输入引用导出可写的累加器类型，对每行的宽度加倍。按此接口的最小修订号选择实现。 输入 [1, 3, 7]，输出 [2, 6, 14]。

```cpp
#include <asc/std/version>
#include <asc/std/cstddef>
#if defined(CANN_ASC_STL_LIB_remove_cvref) && CANN_ASC_STL_LIB_remove_cvref >= 201711L
#include <asc/std/type_traits>
#endif

__global__ void select_type_revision_macros(const int* input, int* output, unsigned count)
{
    const auto row = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (row >= count) {
        return;
    }
    const int& width = input[row];
#if defined(CANN_ASC_STL_LIB_remove_cvref) && CANN_ASC_STL_LIB_remove_cvref >= 201711L
    using Count = asc::std::remove_cvref_t<decltype(width)>;
    Count doubled = width;
    doubled += width;
    output[row] = doubled;
#else
    output[row] = width + width;
#endif
}
```

## 关联API

- [修订宏的用法](feature_test_macros.md)
- [头文件 API 清单](asc_std_version.md)
