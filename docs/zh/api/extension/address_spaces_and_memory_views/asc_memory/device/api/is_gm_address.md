# `asc::is_gm_address`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

判断指针是否属于 GM 地址空间。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class T>
__aicore__ bool is_gm_address(T* pointer) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `pointer` | 待查询或转换的指针或整数地址。 |

## 返回值说明

判断指针是否属于 GM 地址空间。

## 约束说明

只能在 SIMT 设备代码中查询。空指针返回 false。

## 调用示例

```cpp
#include <asc/memory>

__global__ void classify_buffer(const float* samples, unsigned* flags)
{
    if (threadIdx.x == 0) flags[blockIdx.x] = asc::is_gm_address(samples);
}
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/simt_address_space.h)
- [地址空间、对齐与临时存储](../address.md)
