# asc::std::inplace_vector::resize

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

头文件为 `<asc/std/inplace_vector>`。

`asc::std::inplace_vector::resize` 改变当前长度。缩短时从末尾销毁元素，增长时在末尾构造新元素。

## 函数原型

所属类型为 [`inplace_vector<T, Capacity>`](inplace_vector.md)。下列声明位于类内。

### 原型1

```cpp
constexpr void resize(size_type count);
```

### 原型2

```cpp
constexpr void resize(size_type count, const T& value);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `count` | 输入 | 调整后的元素数量。 |
| `value` | 输入 | 原型 2 复制此值以填充新增位置。原型 1 对新增元素进行值初始化。 |

## 返回值说明

无返回值。

## 约束说明

- 从 C++17 起，仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和毕昇混合编译单元均不提供此成员。
- 原型 1 要求 `T` 可值初始化，原型 2 要求 `T` 可由 `value` 复制构造。当 `count == size()` 时，不构造或销毁元素。
- 当 `count > Capacity` 时，抛出 `std::bad_alloc`，容器保持不变。增长过程中构造失败时，容器销毁本次已构造的尾部元素，恢复原长度并传播异常。
- 长度变化时，原来的尾后迭代器失效。保留元素的引用和迭代器仍然有效。缩短后不能再使用指向已销毁元素的引用和迭代器。

## 调用示例

用第一个计数 3 扩展到 4 项，缩短到 2 项，再增长到 3 项，结果为 `[3,3,0]`。

```cpp
#include <asc/std/inplace_vector>

int main()
{
    asc::std::inplace_vector<int, 5> counts;
    counts.push_back(3);
    counts.resize(4, counts.front());
    counts.resize(2);
    counts.resize(3);
    return counts.size() == 3 && counts[0] == 3 && counts[1] == 3 && counts[2] == 0 ? 0 : 1;
}
```

## 关联API

- [`size`](inplace_vector_size.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
