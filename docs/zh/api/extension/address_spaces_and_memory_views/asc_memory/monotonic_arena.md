# asc::monotonic_arena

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

`asc::monotonic_arena`在调用方提供的连续存储中按对齐要求单向分配内存。单次分配不能释放，`reset()`可一次性复用全部容量。

## 声明

```cpp
namespace asc {
class monotonic_arena;
} // namespace asc
```

## 约束说明

- 底层存储由调用方拥有并须在arena使用期间保持有效。
- `alignment`必须是2的非负整数次幂，即1、2、4、8等值。
- 空间不足时allocate返回空指针。
- reset后此前取得的分配不得继续使用。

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
