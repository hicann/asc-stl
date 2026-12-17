# `asc::vector_memory_barrier`

## 产品支持情况

昇腾 950PR / 950DT，AIV 控制侧或原型标注的 VF 上下文。

## 功能说明

在 VF 内按给定读写依赖约束向量内存访问顺序。

头文件 `<asc/memory>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
template <class Dependency>
__simd_callee__ void vector_memory_barrier(Dependency kind) noexcept;
```

## 参数说明

| 参数 | 含义 |
| --- | --- |
| `kind` | 向量访存的依赖类型，例如 VST_VLD。 |

## 返回值说明

通过可写参数或内存产生效果，返回类型为 void。

## 约束说明

`vector_memory_barrier(VST_VLD)` 在 SDK 提供向量同步头时调用 `mem_bar<mem_type::vec_store, mem_type::vec_load>()`。其他依赖继续交给 `asc_mem_bar`。`wait_memory` 在提供数据屏障头时调用 `asc::te::sync_data_barrier`，其余版本使用 `asc_sync_data_barrier`。

## 调用示例

```cpp
#include <asc/memory>

#if defined(__NPU_ARCH__)
__simd_callee__ inline void order_tile_reload()
{
    asc::vector_memory_barrier(VST_VLD);
}
#endif
```

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__memory/ordering.h)
- [寄存器索引与带步幅的读写](../registers.md)
