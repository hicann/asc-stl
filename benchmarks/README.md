# ASC-STL 标准库 benchmark

本目录包含 83 个 Ascend 设备 benchmark，覆盖填充与复制、查找与计数、堆与有序性检查、分区与移除、排序、扫描与归约、数学函数、原子操作、容器和随机数。[cases.json](cases.json) 列出每项的默认规模、变体和设备阶段。

在已配置 CANN 的 Ascend 950PR 服务器上，从仓库根目录构建。例如：

```bash
source /usr/local/Ascend/cann/set_env.sh
cmake -S benchmarks -B build/benchmarks -DCMAKE_BUILD_TYPE=Release
cmake --build build/benchmarks -j4
python3 benchmarks/run_cases.py build/benchmarks results --case fill --verify-only --all-variants
python3 benchmarks/run_cases.py build/benchmarks results --case sort
python3 benchmarks/run_cases.py build/benchmarks results --case unordered_map_lookup --all-variants
```

省略 `--case` 可顺序运行全部用例。`--verify-only` 执行结果校验，默认模式使用 msOpProf（`msprof op`）采集设备耗时。采集脚本复用 CMake 生成的设备目标文件，需在构建机器上运行，并可使用 GNU binutils 和 g++。

每项先预热 5 次完整调用，再用相同初始输入独立采样 5 次。每次重新准备输入、执行算法并核对结果。设备耗时取各次调用内算法所需 kernel 的时长之和，再取五次中位数。主机分配、上传、回读和额外校验均在计时区间外。每个输出目录保留原始 BasicInfo CSV、校验日志和 `result.json`。

`copy_if` 包含计数、前缀计算和输出写入，`sort` 包含分块排序和全部归并。

`unordered_map_lookup` 在计时前建表，计时后销毁，采样只统计查找阶段。`cmath_exp_log`、`cmath_trig` 和 `cmath_sqrt_fma` 根据变体选择吞吐量或精度校验内核。
