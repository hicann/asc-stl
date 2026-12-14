# asc::std::aligned_alloc

## 产品支持情况

<!-- npu="950" id1 -->
- Ascend 950PR&950DT系列产品：仅 Host 支持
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

头文件路径为：`<asc/std/cstdlib>`。

`asc::std::aligned_alloc`由`<asc/std/cstdlib>`提供，按字节数与对齐值分配内存，对齐不合法时返回空指针。

标准语义参考：[cppreference `cstdlib`](https://en.cppreference.com/w/cpp/header/cstdlib)。

## 函数原型

```cpp
namespace asc::std {
[[nodiscard]] void* aligned_alloc(size_t nbytes, size_t alignment) noexcept;
}
```

## 参数说明

**函数参数**

| 参数名 | 输入/输出 | 描述 |
| --- | --- | --- |
| `nbytes` | 输入 | `size_t` 类型的字节数，必须是 `alignment` 的整数倍。 |
| `alignment` | 输入 | `size_t` 类型的对齐字节数，取宿主 C 库支持的非零 2 的幂。 |

## 返回值说明

| 返回值类型 | 含义 |
| --- | --- |
| `void*` | 成功返回满足对齐要求的分配地址，失败返回nullptr；须通过 ::std::free释放。 |

## 约束说明

- 仅用于Host，参数顺序是字节数在前、对齐在后。
- `alignment`须为非零的 2 的幂，`nbytes`须为`alignment`的整数倍；不满足时返回`nullptr`。
- 还须满足宿主C库支持的对齐要求；成功的分配需调用 ::std::free释放。

## 调用示例

### Host · 为分块打包分配对齐缓冲区

Host 为 16 个浮点权重申请 64 字节并按 32 字节对齐，检查分配结果后写入首尾元素并释放。此公共接口的字节数在前、对齐值在后。

```cpp
#include <asc/std/cstdlib>
#include <asc/std/cstdint>
#include <cstdlib>
#include <new>

bool check_tile_buffer()
{
    constexpr unsigned weights = 16;
    void* storage = asc::std::aligned_alloc(weights * sizeof(float), 32);
    if (storage == nullptr) {
        return false;
    }
    struct WeightTile { float values[weights]; };
    auto* tile = ::new (storage) WeightTile{};
    tile->values[0] = 0.5f;
    tile->values[weights - 1] = 1.0f;
    const bool ready = reinterpret_cast<asc::std::uintptr_t>(storage) % 32 == 0
                       && tile->values[0] + tile->values[weights - 1] == 1.5f;
    tile->~WeightTile();
    ::std::free(storage);
    return ready;
}
```

### 拒编 · 设备端调用的编译边界

该名字只在 Host 声明。设备翻译单元尝试调用时，编译器报告找不到此成员。

```cpp
#include <asc/std/cstdlib>

__global__ __vector__ void device_allocation_rejected(__gm__ int* output)
{
    output[0] = asc::std::aligned_alloc(64, 32) != nullptr;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cstdlib.md)
