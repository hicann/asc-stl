# asc/mdspan

实验头 `<asc/mdspan>` 提供 Host 视图、设备与无别名访问器、支持负步幅和零步幅的布局，以及 DLPack 描述符转换。完整接口和条件见 [Issue #95](https://gitcode.com/cann/asc-stl/issues/95)。

## 构造与访问

在 AIV 和混合 SIMT VF 中，用标准 `mdspan` 的元素类型保留原生地址空间限定。以下示例里的 `input` 为 `__gm__ const int*`，`scratch` 为 `__ubuf__ int*`。

```cpp
using shape = asc::std::extents<int, 2, 3>;
asc::std::mdspan<const __gm__ int, shape> src(input, shape{});
asc::std::mdspan<__ubuf__ int, shape> tmp(scratch, shape{});
tmp(1, 2) = src(1, 2);
```

纯 SIMT 使用通用指针和 `asc::std::mdspan<T, shape>`。视图借用已有存储。调用方负责存储容量、生命周期及使用前后的同步。

在普通 Host C++ 和混合编译的 Host 阶段，可用 GM 句柄构造带 `device_accessor` 的标准 `mdspan`，查询形状和布局。标准切片保留设备访问器。Host 上的元素索引，以及隐式转换为 Host 可索引的标准 `mdspan` 或 `host_mdspan`，均在编译期报错。

## 布局和互操作

- `layout_stride_relaxed` 支持负步幅、零步幅和起始偏移。调用方提供覆盖所有有效坐标的存储范围。零步幅可能使多个坐标引用同一元素。
- DLPack 转换在提供 DLPack 1.3 并启用异常的 Host 构建中可用。设备描述符转换还依赖 ACL Runtime。`to_device_mdspan` 返回带 `device_accessor` 的标准 `mdspan`。导入的视图借用原存储，导出的描述符借用持有对象中的形状和步幅。

该实验头使用 PR #184 提供的共用内存空间类型。测试目录可通过 `ASC_STL_EXPERIMENTAL_DEPENDENCIES` 指定包含路径。[PR #184](https://gitcode.com/cann/asc-stl/merge_requests/184)

## 调用条件与返回值

维度索引必须小于秩，步长、偏移量和可访问范围须可表示。来自 DLPack 的外部描述符仍会进行独立校验，关闭库内检查不会取消导入导出的异常处理。

在包含头文件前定义 `asc_stl_lib_enable_assertions` 可启用先决条件检查，检查失败时终止执行。默认关闭检查，调用者始终须满足上述条件。
