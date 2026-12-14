# asc::std::strong_ordering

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

`asc::std::strong_ordering`表示强排序关系的比较结果。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 声明

```cpp
namespace asc::std {
class strong_ordering {
public:
    static const strong_ordering less, equal, equivalent, greater;
    constexpr explicit strong_ordering(signed char value) noexcept;
    constexpr signed char value() const noexcept;
    constexpr operator weak_ordering() const noexcept;
    constexpr operator partial_ordering() const noexcept;
};

constexpr bool operator==(strong_ordering left, strong_ordering right) noexcept;
constexpr bool operator==(strong_ordering result, void*) noexcept;
constexpr bool operator==(void*, strong_ordering result) noexcept;
constexpr bool operator!=(strong_ordering left, strong_ordering right) noexcept;
constexpr bool operator!=(strong_ordering result, void*) noexcept;
constexpr bool operator!=(void*, strong_ordering result) noexcept;
constexpr bool operator<(strong_ordering result, void*) noexcept;
constexpr bool operator<(void*, strong_ordering result) noexcept;
constexpr bool operator<=(strong_ordering result, void*) noexcept;
constexpr bool operator<=(void*, strong_ordering result) noexcept;
constexpr bool operator>(strong_ordering result, void*) noexcept;
constexpr bool operator>(void*, strong_ordering result) noexcept;
constexpr bool operator>=(strong_ordering result, void*) noexcept;
constexpr bool operator>=(void*, strong_ordering result) noexcept;
} // namespace asc::std
```

## 约束说明

强序把相等的值放在同一位置，equal 和 equivalent 使用同一编码 0。命名对象的编码分别是 less 为 −1、equivalent 为 0、greater 为 1。显式构造函数接受 signed char，value() 原样返回这个字节。表示比较结果时可直接使用上述命名常量。

两个同类别结果之间的相等比较检查存储的编码是否相同。与零比较时使用整数字面量 0 或 nullptr，声明中零一侧的形参类型为 void*。例如，结果小于零表示原比较中左侧输入排在右侧输入之前。

## 调用示例

### SIMT 编程：决定有序稀疏索引的归并动作

每线程比较两条稀疏流的当前索引。较小索引可以先输出；相等时两个值属于同一列，需要合并。操作码 0、1、2 分别表示取左、取右、合并。输入 `[(2,5), (7,3), (4,4)]`，输出 `[0,1,2]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void sparse_merge_actions(const unsigned* columns, unsigned char* action, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const asc::std::strong_ordering order =
        asc::std::compare_strong_order_fallback{}(columns[2 * i], columns[2 * i + 1]);
    action[i] = order == asc::std::strong_ordering::equal ? 2 : order < 0 ? 0 : 1;
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
