# 库内先决条件检查

在包含第一个 ASC-STL 头之前设置编译宏。同一程序的各个翻译单元应使用相同配置。

| 编译宏 | 启用范围 |
| --- | --- |
| `asc_stl_lib_enable_assertions`、`DEBUG` 或 `_DEBUG` | Host 和 Device |
| `asc_stl_lib_enable_host_assertions` | Host |
| `asc_stl_lib_enable_device_assertions` | Device，包括 SIMD 和 SIMT |

开关按是否定义判断。默认关闭，条件表达式不求值。开启后条件只求值一次。普通 Host 失败时输出位置与原因并中止。纯 SIMT 和 AIV 专用检查调用 `asc::std::terminate()`。在 CCE 混合编译中，可能从 SIMT VF 调用的共享代码和 SIMT 专用代码使用设备故障路径，避免在 VF 中生成仅适用于 AIV 控制段的指令。定位问题时可在编译命令中添加 `-Dasc_stl_lib_enable_device_assertions`。不要把赋值、资源释放或同步等必需操作放进检查表达式。

以 `asc::std::span` 为例，访问 `v[i]` 前调用者必须保证 `i < v.size()`。关闭检查不会让越界访问合法。运行时资源不足、后端失败等仍须处理返回值。编译期约束保持生效。

`<asc/std/cassert>` 中的标准 `assert` 仍由 `NDEBUG` 控制。显式开启库内检查时，`NDEBUG` 不会覆盖上述开关。

按翻译单元选择开关。普通 Host 编译使用 Host 开关。CCE 混合编译和纯 SIMT 编译使用 Device 开关，混合单元中的 Host 函数也按该开关决定是否启用检查。调试两端时可定义 `asc_stl_lib_enable_assertions`。

切片前先检查每一维。对长度为 `n` 的维度，整数索引须满足 `0 <= i < n`，半开区间须满足 `0 <= first <= last <= n`。`strided_slice` 要求步长为正，偏移量和覆盖长度非负，并且 `extent <= n - offset`。`{n, 0, 1}` 是合法的空切片。`submdspan_extents`、`submdspan_mapping` 和 `submdspan` 使用相同的检查。

`gcd` 和 `lcm` 的两个参数的绝对值都须能由公共结果类型表示。即使另一参数为零，也要满足这一条件。`lcm` 的结果也须能由该类型表示。

直接构造 `layout_stride::mapping` 时，步幅须满足排列约束。`submdspan` 从已有的唯一映射推导切片。例如，2 × 3 的行主序矩阵隔列取第 0、2 列，所得步幅为 `{3, 2}`，对应的元素偏移量为 `0, 2, 3, 5`，没有重叠。

标准侧的 `asc::std::latch` 允许 `count_down(0)` 和 `arrive_and_wait(0)`，后者仍会等待计数归零。`asc::std::barrier::arrive` 的到达量须为正，等待令牌须来自同一屏障的当前或上一阶段。`asc::std::counting_semaphore::release(0)` 有效，释放后不得超过 `max()`。启用检查时，计数更新会在原子写入前验证范围，遇到竞争会重新验证。

已安装的设备扩展有独立约束。`asc::latch::count_down` 要求正数，`asc::barrier::arrive` 允许零。关闭可选检查时，这些扩展原有的防止计数越界和阻塞的保护仍生效。

解引用 `optional` 和 `expected` 前须有值，读取 `expected::error()` 前须处于错误状态。`bitset` 和 `string_view` 的下标必须小于当前长度。非空字符串视图需要有效存储，移除前缀或后缀时可移除全部字符，不能超过视图长度。

`front()`、`back()`、`top()` 及相应的弹出操作要求容器非空。`vector`、`deque` 和 `inplace_vector` 的下标须小于 `size()`。`basic_string` 允许读取下标 `size()` 处的终止字符，包括空串的 `s[0]`。`inplace_vector` 的 `unchecked_push_back` 和 `unchecked_emplace_back` 要求仍有剩余容量，`try_push_back` 和 `try_emplace_back` 在容量耗尽时仍返回空的 `optional`。

整数绝对值和商必须可表示，整数除数必须非零。均匀分布的下界不能大于上界，实数区间的宽度还须能用 `float` 表示。
