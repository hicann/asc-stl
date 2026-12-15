# `asc::grid_thread_rank`

## 产品支持情况

昇腾 950PR / 950DT，SIMT 设备代码。

## 功能说明

返回全网格线性线程号，等于 block_index() × thread_count() + thread_index()。

头文件 `<asc/hierarchy>`。实验接口要求将 `experimental/include` 放在 `include` 之前。

## 声明

```cpp
asc::std::uint64_t grid_thread_rank() noexcept;
```

## 参数说明

无。

## 返回值说明

返回全网格线性线程号，等于 block_index() × thread_count() + thread_index()。

## 约束说明

在当前 SIMT 启动内查询，x 是线性编号变化最快的轴。查询本身不进行线程同步。

## 调用示例

### 调用场景

将三维张量作为连续数组做偏置加法。核函数先检查元素总数能否用 64 位无符号整数表示，再由线程分担计算。

```cpp
#include <asc/hierarchy>

__global__ void add_bias(const float* input, float* output, asc::extent3d shape, float bias)
{
    unsigned long long count;
    if (!shape.try_count(count)) {
        return;
    }
    for (auto i = asc::grid_thread_rank(); i < count; i += asc::grid_thread_count()) {
        output[i] = input[i] + bias;
    }
}
```

[完整场景](../dimensions.md)

### 调用场景

启动两个线程块，每块 8 × 4 个线程。各线程从自己的全局编号开始，按网格线程总数跨步处理输入，最后一轮仅访问有效元素。

```cpp
#include <asc/hierarchy>

__global__ void scale(const float* input, float* output, unsigned count, float factor)
{
    const auto stride = asc::grid_thread_count();
    for (auto i = asc::grid_thread_rank(); i < count; i += stride) {
        output[i] = input[i] * factor;
    }
}
```

[完整场景](../threads.md)

## 关联 API

- [头文件声明](../../../../../../../../experimental/include/asc/__hierarchy/queries.h)
- [SIMT 线程、块、Warp 和子组编号](../threads.md)
