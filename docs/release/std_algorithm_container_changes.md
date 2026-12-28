# 标准算法和容器接口变化（未发布）

- `asc::std::visit(visitor)` 和 `asc::std::visit<Result>(visitor)` 支持不传入 `variant`，此时无参调用访问器一次。
- `asc::std::char_traits::compare` 现在按码元顺序比较 `char16_t`、`char32_t` 和 `wchar_t` 字符序列。依赖默认字符特征的 `basic_string_view::compare` 也采用这一顺序。
- `asc::std::inclusive_scan` 现在优先以左值传入累加值，仍支持要求累加值为右值的运算，并支持按值接收迭代器返回的不可移动代理对象。
- `asc::std::transform_inclusive_scan` 的文档说明了如何选择累加类型。将字节输入累加为 `int` 时，可传入 `int{0}` 作为初值。
- Host 侧的 `asc::std::equal_range` 在前向范围上复用调用方提供的终点。Device 路径修复了重复键和未命中时的区间边界。
- 修复 `reference_wrapper` 和 `single_view` 的构造约束。SIMD 支持数组 placement new，SIMT 的 `nanf` 支持运行时负载标记。
- 混合 SIMT 向量函数现在可以直接调用 `<asc/std/memory>` 的十个未初始化区间算法。Host 端的异常回滚规则保持不变。
- `asc::std::unordered_map` 和 `asc::std::unordered_set` 使用位掩码定位桶。插入触发扩桶时，复用待插入键的哈希值。
- `asc::std::deque` 一端弹出元素后，另一端的插入可以复用腾出的槽位，仍受容器容量与分配器可用空间限制。
- `asc::std::map` 和 `asc::std::set` 的迭代器支持后置 `it++`，返回推进前的位置。`asc::std::ranges::find` 可直接查找 set 的键，查找 map 的键时可传入键投影。
- GCC 9.5 在 Host C++17 模式下可以包含 `<asc/std/algorithm>` 并解析其依赖的作用域原子类型声明。
- `stable_sort` 在迭代器差值类型很窄时也能正确推进合并区间。日期在整数极值处的运算、实数共轭的虚部符号和复数原地乘法的别名处理已修正。
- `list` 移动后，原元素迭代器可沿目的容器遍历和回退。`map` 与 `unordered_map` 的下标访问可为缺失的键直接构造不可移动的映射值。
- `pair` 的引用成员可通过同型赋值写入所引用的对象。逐成员赋值可能改变赋值运算的平凡性。`tuple`、`variant` 和 `inplace_vector` 等使用元素的定制交换。
- `visit` 保留访问器的值类别。`invoke_r` 和显式结果类型的 `visit` 要求引用结果可直接绑定。需要用户自定义转换的代理应显式返回目标引用。
- `optional` 和 `expected` 转换为布尔值类型时会区分空或错误状态与成功值零。未初始化的复制和移动在输入迭代器抛出异常时会回滚已完成的构造。
- 动态长度的 `span` 转换为固定长度需要显式构造。使用自定义字符特征的 `basic_string_view` 作键时，请提供与判等一致的哈希函数。容器适配器要求元素类型与底层容器一致。
- `atomic<bool>` 扩展的加减操作按布尔值写回。`byteswap` 对布尔和非整数类型不参与重载决议。锁和链表在类型自定义取址运算符时仍使用真实地址。
- 纯 SIMT 下，`asc::std::tanh(float)` 和 `asc::std::tanhf` 现在保留负零和次正规数，并改善小幅值输入的精度。
- `asc::std::lerp` 和 `asc::std::remquo` 在 Host 上按共同精度处理双精度、长双精度和混合算术实参。`lerp` 支持常量求值。原先会在设备端隐式窄化的宽算术调用改为编译期拒绝。纯 SIMT 只需单精度时，请显式转换为 `float`。
- `<asc/std/cmath>` 的 `isgreater`、`isgreaterequal`、`isless`、`islessequal`、`islessgreater` 和 `isunordered` 在 Host 和纯 SIMT 下按共同精度比较。相近的双精度值不再因提前转为单精度而被判为相等。
- 纯 Host 编译支持分解 `asc::std::array`、`asc::std::ranges::subrange` 和 `asc::std::complex<float>`。数组按元素分解，原来用单个绑定名取得内部数组的代码应改为直接访问 `elements`。

## Changes (unreleased)

- `asc::std::visit(visitor)` and `asc::std::visit<Result>(visitor)` now invoke the visitor once with no arguments when no `variant` is supplied.
- `asc::std::char_traits::compare` now compares `char16_t`, `char32_t`, and `wchar_t` sequences in code-unit order. `basic_string_view::compare` uses this order with the default character traits.
- `asc::std::inclusive_scan` now prefers an lvalue accumulator, preserves calls that require an rvalue accumulator, and lets operations take immovable proxy prvalues by value.
- The `asc::std::transform_inclusive_scan` documentation explains how to choose the accumulator type. To sum byte inputs in `int`, pass `int{0}` as the initial value.
- Host `asc::std::equal_range` reuses the supplied end iterator on forward ranges. The Device path fixes the bounds for duplicate keys and missing values.
- Fixes construction constraints for `reference_wrapper` and `single_view`. SIMD supports array placement new, and SIMT `nanf` accepts runtime payload tags.
- The ten uninitialized range algorithms in `<asc/std/memory>` can now be called directly in a mixed SIMT vector function. Host exception rollback is unchanged.
- `asc::std::unordered_map` and `asc::std::unordered_set` use a bit mask to select a bucket. An insertion that triggers a rehash reuses the new key’s hash value.
- After a pop at one end of `asc::std::deque`, an insertion at the other end can reuse the vacated slot, subject to container capacity and available allocator storage.
- Iterators of `asc::std::map` and `asc::std::set` support postfix `it++`, which returns the previous position. `asc::std::ranges::find` can search set keys directly or search map keys with a key projection.
- GCC 9.5 in Host C++17 mode can include `<asc/std/algorithm>` and parse the scoped atomic type declarations it depends on.
- `stable_sort` advances through merge ranges even with narrow iterator difference types. Fixes date arithmetic at integer limits, the sign of the imaginary part of a real conjugate, and aliased scalar multiplication of complex numbers.
- Element iterators follow a moved `list` to the destination and can step back from its end. Subscript access in `map` and `unordered_map` can now construct an immovable mapped value in place for a missing key.
- Same-type assignment of a `pair` writes through reference members. Memberwise assignment can change assignment triviality. Containers and wrappers including `tuple`, `variant` and `inplace_vector` honor custom element swaps.
- `visit` preserves the visitor’s value category. Reference results of `invoke_r` and explicit-result `visit` require direct binding. For proxies that need a user-defined conversion, return the target reference explicitly.
- Converting `optional` and `expected` to wrappers of bool distinguishes empty or error states from a successful zero value. Uninitialized copy and move roll back constructed objects when input iterators throw.
- Converting a dynamic `span` to a fixed extent requires explicit construction. Supply a matching hash for `basic_string_view` keys with custom character traits. Container adaptors require matching element types.
- The arithmetic extensions of `atomic<bool>` store normalized boolean values. `byteswap` excludes boolean and non-integral types from overload resolution. Locks and lists use actual addresses even for types that overload the address-of operator.
- In pure SIMT, `asc::std::tanh(float)` and `asc::std::tanhf` now preserve negative zero and subnormal values and improve accuracy near zero.
- On Host, `asc::std::lerp` and `asc::std::remquo` use the common precision for double, long double and mixed arithmetic inputs. `lerp` supports constant evaluation. Device compilation rejects wide arithmetic calls that previously narrowed implicitly. Cast operands to `float` when single precision is sufficient in pure SIMT.
- In `<asc/std/cmath>`, `isgreater`, `isgreaterequal`, `isless`, `islessequal`, `islessgreater` and `isunordered` now compare at the common precision on Host and in pure SIMT. This keeps nearby double values distinct.
- Hosted C++ builds support structured bindings for `asc::std::array`, `asc::std::ranges::subrange` and `asc::std::complex<float>`. Arrays decompose into individual elements. Code using a single binding to access the entire underlying array should use `elements` directly.
