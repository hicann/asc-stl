# asc::std::weak_ordering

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

`asc::std::weak_ordering`表示弱排序关系的比较结果。

标准语义参考：[cppreference `compare`](https://en.cppreference.com/w/cpp/header/compare)。

## 声明

```cpp
namespace asc::std {
class weak_ordering {
public:
    static const weak_ordering less, equivalent, greater;
    constexpr explicit weak_ordering(signed char value) noexcept;
    constexpr signed char value() const noexcept;
    constexpr operator partial_ordering() const noexcept;
};

constexpr bool operator==(weak_ordering left, weak_ordering right) noexcept;
constexpr bool operator==(weak_ordering result, void*) noexcept;
constexpr bool operator==(void*, weak_ordering result) noexcept;
constexpr bool operator!=(weak_ordering left, weak_ordering right) noexcept;
constexpr bool operator!=(weak_ordering result, void*) noexcept;
constexpr bool operator!=(void*, weak_ordering result) noexcept;
constexpr bool operator<(weak_ordering result, void*) noexcept;
constexpr bool operator<(void*, weak_ordering result) noexcept;
constexpr bool operator<=(weak_ordering result, void*) noexcept;
constexpr bool operator<=(void*, weak_ordering result) noexcept;
constexpr bool operator>(weak_ordering result, void*) noexcept;
constexpr bool operator>(void*, weak_ordering result) noexcept;
constexpr bool operator>=(weak_ordering result, void*) noexcept;
constexpr bool operator>=(void*, weak_ordering result) noexcept;
} // namespace asc::std
```

## 约束说明

两个对象的其他属性可以不同，只要排序键相同，便可处于等价位置。命名对象的编码分别是 less 为 −1、equivalent 为 0、greater 为 1。显式构造函数接受 signed char，value() 原样返回这个字节。表示比较结果时可直接使用上述命名常量。

两个同类别结果之间的相等比较检查存储的编码是否相同。与零比较时使用整数字面量 0 或 nullptr，声明中零一侧的形参类型为 void*。例如，结果小于零表示原比较中左侧输入排在右侧输入之前。

## 调用示例

### SIMT 编程：判断像素是否属于同一量化组

每线程检查一对 8 位像素。去掉低四位后，用弱序结果判断二者的量化组是否等价。原始强度可以不同，例如 16 与 31 同属第 1 组。输入 `[(16,31), (31,32), (255,240)]`，输出 `[1,0,1]`。

按一维网格启动至少 `count` 个线程。输入、输出使用独立缓冲区，超出任务数的线程直接返回。

```cpp
#include <asc/std/compare>
#include <asc/std/cstddef>

__global__ void group_intensity_bins(const unsigned char* pixels, unsigned char* same_bin, unsigned count)
{
    const auto i = static_cast<asc::std::size_t>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    const unsigned left_bin = pixels[2 * i] >> 4;
    const unsigned right_bin = pixels[2 * i + 1] >> 4;
    const asc::std::weak_ordering order = asc::std::compare_weak_order_fallback{}(left_bin, right_bin);
    same_bin[i] = order == asc::std::weak_ordering::equivalent;
}
```

## 关联API

- [本头文件的接口列表](asc_std_compare.md)
