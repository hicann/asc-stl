# `asc::pointer_from_address`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

把选定地址空间的整数地址还原为类型化指针。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <memory_space Space, class T,
    asc::std::enable_if_t<Space == memory_space::global || Space == memory_space::unified_buffer, int> = 0>
__aicore__ T* pointer_from_address(asc::std::uintptr_t address) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `address` | 待查询或转换的指针或整数地址。 |

## 返回值说明

把选定地址空间的整数地址还原为类型化指针。

## 约束说明

地址判断返回 bool；space_address 返回整数地址，pointer_from_address 返回对应指针。

## 调用示例

下面的 SIMT 核函数把一段 GM 数据写到输出缓冲区指定的元素偏移。调用方保证两个缓冲区互不重叠，且输出有足够空间；每块启动 32 个线程。

```cpp
#include <asc/memory>
#include <simt_api/asc_simt.h>

__global__ void copy_at_offset(const unsigned* src, unsigned* dst, unsigned offset, unsigned count)
{
    using space = asc::memory_space;
    const unsigned i = blockIdx.x * 32 + threadIdx.x;
    if (i < count) {
        const auto base = asc::space_address<space::global>(dst);
        auto* output = asc::pointer_from_address<space::global, unsigned>(
            base + static_cast<asc::std::uintptr_t>(offset) * sizeof(unsigned));
        output[i] = src[i];
    }
}
```

[完整场景](../address.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/simt_address_space.h)
- [地址空间、对齐与临时存储](../address.md)
