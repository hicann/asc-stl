# FLT_EVAL_METHOD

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

头文件路径为：`<asc/std/cfloat>`。

`FLT_EVAL_METHOD`说明浮点表达式求值采用的精度方法。

标准语义参考：[cppreference `cfloat`](https://en.cppreference.com/w/cpp/header/cfloat)。

## 声明

直接使用 `FLT_EVAL_METHOD`，不带括号。在 950PR 上，表达式的类型为 `int`。

## 约束说明

此值描述编译器对中间结果的求值方式，变量声明的类型保持不变。

## 调用示例

### SIMT 编程：核验校准记录的求值约定

校准元数据给出生成每组系数时采用的浮点评估方式。逐组筛选与当前目标一致且已知的方式，供重放阶段选择系数。 在本次 950PR 配置下，输入 `[-1, 0, 1, 2]` 得到 `[0, 1, 0, 0]`。

```cpp
#include <asc/std/cfloat>

__global__ void check_flt_eval_method(const int* expected_method, int* result, unsigned count)
{
    const auto i = static_cast<unsigned long long>(blockIdx.x) * blockDim.x + threadIdx.x;
    if (i >= count) {
        return;
    }
    result[i] = FLT_EVAL_METHOD >= 0 && expected_method[i] == FLT_EVAL_METHOD;
}
```

## 关联API

- [本头文件的接口列表](asc_std_cfloat.md)
