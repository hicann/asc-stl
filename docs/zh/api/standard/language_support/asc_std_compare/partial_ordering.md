# asc::std::partial_ordering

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

头文件路径为：`<asc/std/compare>`。

`asc::std::partial_ordering`表示可包含无序状态的部分排序结果。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 声明

```cpp
namespace asc::std {
class partial_ordering {
public:
    static const partial_ordering less, equivalent, greater, unordered;
    constexpr explicit partial_ordering(signed char value) noexcept;
    constexpr signed char value() const noexcept;
};

constexpr bool operator==(partial_ordering left, partial_ordering right) noexcept;
constexpr bool operator==(partial_ordering result, void*) noexcept;
constexpr bool operator==(void*, partial_ordering result) noexcept;
constexpr bool operator!=(partial_ordering left, partial_ordering right) noexcept;
constexpr bool operator!=(partial_ordering result, void*) noexcept;
constexpr bool operator!=(void*, partial_ordering result) noexcept;
constexpr bool operator<(partial_ordering result, void*) noexcept;
constexpr bool operator<(void*, partial_ordering result) noexcept;
constexpr bool operator<=(partial_ordering result, void*) noexcept;
constexpr bool operator<=(void*, partial_ordering result) noexcept;
constexpr bool operator>(partial_ordering result, void*) noexcept;
constexpr bool operator>(void*, partial_ordering result) noexcept;
constexpr bool operator>=(partial_ordering result, void*) noexcept;
constexpr bool operator>=(void*, partial_ordering result) noexcept;
} // namespace asc::std
```

## 约束说明

unordered 表示两个输入之间无法确定方向或等价关系，例如 NaN 和一个有限浮点数。命名对象的编码分别是 less 为 −1、equivalent 为 0、greater 为 1。unordered 的编码为 2。显式构造函数接受 signed char，value() 原样返回这个字节。表示比较结果时可直接使用上述命名常量。

两个同类别结果之间的相等比较检查存储的编码是否相同。与零比较时使用整数字面量 0 或 nullptr，声明中零一侧的形参类型为 void*。例如，结果小于零表示原比较中左侧输入排在右侧输入之前。

## 调用示例

### SIMT 编程：区分升高、持平、降低与无序

每线程比较同一位置的当前分数和参考分数。输出 −1、0、1 分别表示当前分数较小、等价、较大，2 表示任一分数为 NaN 导致无序。输入 `[(1,2), (-0,+0), (3,2), (NaN,2)]`，输出 `[-1,0,1,2]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void label_score_relation(const float* scores, int* labels, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::partial_ordering order =
        asc::std::compare_partial_order_fallback{}(scores[2 * i], scores[2 * i + 1]);
    if (order == asc::std::partial_ordering::unordered) {
        labels[i] = 2;
    } else {
        labels[i] = order < 0 ? -1 : order > 0 ? 1 : 0;
    }
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
