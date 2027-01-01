# asc::std::inplace_vector::reserve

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

`asc::std::inplace_vector::reserve` 检查固定容量能否容纳指定数量的元素。此静态函数不分配空间，也不改变容量、长度或已有元素。

## 函数原型

所属类型为 [`inplace_vector<T, Capacity>`](inplace_vector.md)。下列声明位于类内。

```cpp
static constexpr void reserve(size_type count);
```

## 参数说明

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `count` | 输入 | 需要容纳的元素总数。 |

## 返回值说明

无返回值。

## 约束说明

- 从 C++17 起，仅在开启异常且能使用系统 `<stdexcept>` 的纯 Host 编译单元中提供。请勿定义 `asc_stl_lib_disable_exceptions`。freestanding 模式、AI Core SIMD、纯 SIMT 和毕昇混合编译单元均不提供此成员。
- 当 `count <= Capacity` 时不做任何操作。超过容量时抛出 `std::bad_alloc`。零容量容器仅接受 0。
- 此操作不改变容器长度或已有元素，也不使迭代器和引用失效。

## 调用示例

在准备任务前先检查容量 4。再验证请求 0 不会缩小容量，请求 5 会抛出异常。

```cpp
#include <asc/std/inplace_vector>
#include <new>

int main()
{
    using Queue = asc::std::inplace_vector<int, 4>;
    Queue::reserve(4);
    Queue queue;
    queue.push_back(8);
    queue.reserve(0);
    try {
        queue.reserve(5);
    } catch (const std::bad_alloc&) {
        return queue.capacity() == 4 && queue.size() == 1 && queue.front() == 8 ? 0 : 1;
    }
    return 2;
}
```

## 关联API

- [`capacity`](inplace_vector_capacity.md)
- [`asc::std::inplace_vector`](inplace_vector.md)
- [本头文件的接口列表](asc_std_inplace_vector.md)
