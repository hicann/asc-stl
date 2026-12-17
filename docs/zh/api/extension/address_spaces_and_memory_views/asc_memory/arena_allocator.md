# asc::arena_allocator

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

头文件为 `<asc/memory>`。

`asc::arena_allocator<T>` 从关联的 [monotonic_arena](monotonic_arena.md) 按 `alignof(T)` 对齐分配元素。`deallocate` 不回收单次分配的空间。`reset()` 重置整块存储的分配位置。

## 声明

```cpp
namespace asc {
template <class T>
class arena_allocator;
}  // namespace asc
```

## 约束说明

元素个数与 `sizeof(T)` 的乘积须能用尺寸类型表示。空间不足时，`allocate` 返回空指针。

分配器和已分配的对象使用期间，内存池及其底层存储须有效。调用 `reset()` 前应销毁仍在使用的对象。该分配器仅提供这里列出的接口。

## 调用示例

从核内临时缓冲区分配两个整数，用完后随 arena 一起释放。传入 3 和 5 时返回 8。

```cpp
#include <asc/memory>

#include <asc/std/memory>

__aicore__ inline int sum_pair(int x, int y)
{
    alignas(int) unsigned char storage[2 * sizeof(int)];
    asc::monotonic_arena arena(storage, sizeof(storage));
    asc::arena_allocator<int> allocator(arena);
    int* values = allocator.allocate(2);
    if (values == nullptr) {
        return 0;
    }
    asc::std::construct_at(values, x);
    asc::std::construct_at(values + 1, y);
    const int total = values[0] + values[1];
    asc::std::destroy_n(values, 2);
    return total;
}
```

## 关联API

- [本头文件的接口列表](asc_memory.md)
