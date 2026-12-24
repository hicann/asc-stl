# Library precondition checks

Set these macros before the first ASC-STL include. Use a consistent configuration across translation units.

| Definition | Enabled passes |
| --- | --- |
| `asc_stl_lib_enable_assertions`, `DEBUG` or `_DEBUG` | Host and Device |
| `asc_stl_lib_enable_host_assertions` | Host |
| `asc_stl_lib_enable_device_assertions` | Device, both SIMD and SIMT |

The presence of a definition enables checks. By default the condition is never evaluated. Enabled checks evaluate it once. An ordinary Host failure reports the location and reason and aborts. Pure SIMT and AIV-only checks call `asc::std::terminate()`. In a mixed CCE unit, shared functions callable from a SIMT VF and SIMT-specific functions use a device fault path to avoid emitting an AIV control instruction in a VF. To diagnose kernel problems build with `-Dasc_stl_lib_enable_device_assertions`. Keep required assignments, cleanup and synchronization outside check expressions.

For example, callers of `asc::std::span` must ensure `i < v.size()` before accessing `v[i]`, even with checks off. Continue to handle runtime results such as resource exhaustion and backend failures. Compile-time constraints still apply.

Standard `assert` from `<asc/std/cassert>` follows `NDEBUG`. Explicit library checks remain enabled under `NDEBUG`.

Switches apply per translation unit. Ordinary host compilation uses the Host switch. Mixed CCE and pure SIMT compilations use the Device switch throughout, including host functions in mixed units. Define `asc_stl_lib_enable_assertions` to cover both.

For a dimension of length `n`, a scalar index must satisfy `0 <= i < n` and a half-open range must satisfy `0 <= first <= last <= n`. A `strided_slice` requires a positive stride, a nonnegative offset and length, and `extent <= n - offset`. The slice `{n, 0, 1}` is empty and valid. The same checks apply to `submdspan_extents`, `submdspan_mapping`, and `submdspan`.

Both argument magnitudes of `gcd` and `lcm` must fit in the common result type, even when the other argument is zero. The result of `lcm` must also fit in that type.

Direct construction of `layout_stride::mapping` requires a valid ordering of the strides. A `submdspan` slice inherits uniqueness from its source. Selecting columns 0 and 2 of a 2 × 3 row-major matrix gives strides `{3, 2}` and four distinct offsets `0, 2, 3, 5`.

The standard-side `asc::std::latch` accepts `count_down(0)` and `arrive_and_wait(0)`. The latter still waits for zero. `asc::std::barrier::arrive` requires a positive update. Wait tokens must come from the same barrier's current or preceding phase. `asc::std::counting_semaphore::release(0)` is valid and the resulting count must never exceed `max()`. With checks enabled, the count is validated before the atomic update and revalidated after contention.

The installed device extensions have separate contracts. `asc::latch::count_down` requires a positive update and `asc::barrier::arrive` accepts zero. Their existing safeguards against invalid updates and hangs remain active when optional diagnostics are disabled.

Dereference `optional` and `expected` only when they contain a value. Call `expected::error()` only in the error state. A `bitset` or `string_view` index must be less than its size. A nonempty string view requires valid storage. Removing the entire prefix or suffix is valid, but removing more than the current size violates the precondition.

A container must be nonempty for `front()`, `back()`, `top()`, and the corresponding pop operations. Indices into `vector`, `deque`, and `inplace_vector` must be less than `size()`. For `basic_string`, reading the terminator at `size()` is valid, including `s[0]` for an empty string. The `inplace_vector` operations `unchecked_push_back` and `unchecked_emplace_back` require spare capacity. When full, `try_push_back` and `try_emplace_back` still return an empty `optional`.

Integer absolute values and quotients must be representable, and integer divisors must be nonzero. Uniform distributions require ordered bounds. The width of a real interval must also fit in `float`.
