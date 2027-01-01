# Language modes and compatibility

[简体中文](../../zh/guide/cpp_compatibility.md)

ASC-STL requires C++17 and maintains C++17 and C++20 modes. The ISO revision that
introduced an interface, the compiler version, Host standard-library version and
CANN package version are independent conditions. Selected newer library features
are backported where ordinary C++17 templates can express them; API pages define
the delivered overloads and execution locations.

## Migrating ASC-STL macros

Project macros use `asc_stl_lib_` and lowercase words separated by single underscores.
Update source checks and compiler options together. There are no default aliases.
An old `#if` can silently select a fallback when the identifier is undefined.
The library diagnoses retired configuration flags when it reads the relevant headers.

| Previous name | Current name |
| --- | --- |
| `CANN_ASC_STL` | `asc_stl_lib_version` |
| `CANN_ASC_STL_LIB_type_identity` | `asc_stl_lib_type_identity` |
| `CANN_ASC_STL_HAS_TYPE_IDENTITY` | `asc_stl_lib_has_type_identity` |
| `CANN_ASC_STL_ATOMIC_FLAG_INIT` | `asc_stl_lib_atomic_flag_init` |
| `CANN_ASC_STL_API` | `asc_stl_lib_api` |
| `CANN_ASC_STL_HOST_API` | `asc_stl_lib_host_api` |
| `CANN_ASC_STL_DEVICE_API` | `asc_stl_lib_device_api` |
| `CANN_ASC_STL_SIMT_API` | `asc_stl_lib_simt_api` |
| `CANN_ASC_STL_HOST_SIMT_API` | `asc_stl_lib_host_simt_api` |
| `CANN_ASC_STL_BEGIN_NAMESPACE` | `asc_stl_lib_begin_namespace` |
| `CANN_ASC_STL_END_NAMESPACE` | `asc_stl_lib_end_namespace` |
| `CANN_ASC_STL_HOST_DEVICE` | `asc_stl_lib_host_device` |
| `ASC_SIMT_UBUF` | `asc_stl_lib_simt_ubuf` |
| `-DASC_ENABLE_ASSERTIONS` | `-Dasc_stl_lib_enable_assertions` |
| `-DASC_ENABLE_HOST_ASSERTIONS` | `-Dasc_stl_lib_enable_host_assertions` |
| `-DASC_ENABLE_DEVICE_ASSERTIONS` | `-Dasc_stl_lib_enable_device_assertions` |
| `-DCANN_ASC_STL_USE_SIMT_LAUNCH=1` | `-Dasc_stl_lib_use_simt_launch=1` |
| `-DASC_STL_EXPERIMENTAL_SIMT_CLOCK_HZ=N` | `-Dasc_stl_lib_experimental_simt_clock_hz=N` |

For standard revisions, replace `CANN_ASC_STL_LIB_` with `asc_stl_lib_` and keep the
[feature suffix](std_feature_test.md). A revision such as `201806L` differs from a subset flag
such as `1`.
Host `__cpp_lib_*` macros, SDK identifiers, CMake cache variables and environment variables
keep their names. For the clock setting, pass the same verified frequency in Hz to every
translation unit. Only the compiler definition changes.

## Type and expression predicates

Public predicate names in `<asc/std/concepts>`, `<asc/std/iterator>` and
`<asc/std/ranges>` are `inline constexpr bool` variable templates in C++17 and
native concepts in configurations that support concepts in C++20 or later.
Query `asc_stl_lib_has_native_concepts` for the actual form.
`static_assert(asc::std::integral<int>)` works in both modes; the C++17 Boolean
result can also control `enable_if`.

Constrained template parameters, `requires`, concept subsumption, `char8_t`,
three-way comparison syntax and multidimensional subscripting require their own
language and compiler support. The C++17 Boolean vocabulary does not provide
those language mechanisms.

## Interface availability, execution and constant evaluation

Check these properties separately:

- **Language mode:** selected `to_array`, contiguous-range span constructors,
  expected, inplace_vector and Philox facilities have C++17 implementations.
  Originating in a newer ISO standard does not automatically require its mode.
- **Execution location:** Host, AI Core SIMD and AI Core SIMT have different
  system-library, Runtime and address-space requirements. Host `<cuchar>` must
  actually provide the relevant character-conversion functions.
- **Constant evaluation:** the whole expression, object lifetimes and element
  operations must satisfy the selected language's rules. A runtime operation or
  a `constexpr` declaration alone does not guarantee a valid `static_assert`.

`format_to_n_result` is available as an aggregate in C++17. Reusing private
rendering code in C++17 does not expose a new runtime-formatting API; public typed
formatting still requires C++20 and immediate `consteval` checking.
`destroying_delete_t` and its object are vocabulary tags in C++17 and do not enable
the compiler's destroying-delete mechanism. The two C compatibility macros from
`cstdalign` and `cstdbool` are supplied by ASC-STL only in C++17.

Some type rules deliberately differ by language mode, including parts of
`common_type` fallback and insert-iterator `difference_type`. Some C++20 objects
use `no_unique_address`. Use consistent modes and configuration across translation
units that exchange such objects. View cache/storage corrections can also change
concrete object layouts; recompile dependent components after updating. These
types do not have a byte-level stable ABI guarantee.

Interfaces originating in C++23 or C++26 are maintained as documented subsets;
their presence does not promise complete support for either language or library
revision.

### Checked operations on fixed-capacity containers

The `at`, `push_back`, `emplace_back`, `insert`, `reserve` and `resize` members of
[`inplace_vector`](../api/standard/containers/asc_std_inplace_vector/inplace_vector.md)
require a hosted, host-only translation unit with exceptions enabled and system `<stdexcept>` available.
Disabling exceptions or defining `asc_stl_lib_disable_exceptions` hides these members.
Freestanding builds and mixed BiSheng translation units omit them, even inside Host functions.

On Device, check `index < size()` before subscripting. To append, use `try_push_back` or
`try_emplace_back` and inspect the result. Neither operation inserts in the middle.

## Query ASC-STL capabilities

After including `<asc/std/version>`, use the 18 macros in the table below to check
which interface subsets ASC-STL provides. Each macro is defined as `0` or `1`.
When a flag is `1`, check the API documentation for supported overloads, types
and execution modes. These flags describe only the listed ASC-STL subsets.
They do not indicate full ISO conformance or support in the host `std` library.

Consult the [feature inventory](std_feature_test.md) to distinguish subset flags
from revision macros. Some revision names also begin with `asc_stl_lib_has_`.
For example, `asc_stl_lib_has_unique_object_representations` is defined as
`201606L` when supported and is otherwise undefined.

| Macro suffix after `asc_stl_lib_has_` | Capability |
| --- | --- |
| `source_location`, `unreachable`, `type_identity`, `endian` | Corresponding vocabulary facilities |
| `is_constant_evaluated` | Reliable compiler distinction between constant and runtime evaluation |
| `concept_predicates`, `native_concepts` | Boolean predicate vocabulary and native concept form, respectively |
| `span`, `to_array`, `mdspan`, `submdspan` | Listed view, array conversion and slicing interfaces |
| `expected`, `optional_reference`, `inplace_vector` | Listed interfaces, subject to their documented execution and exception requirements |
| `philox`, `allocate_at_least` | Counter-based engine and allocator detection/fallback |
| `format_to_n_result`, `format` | Result aggregate and typed formatting with immediate validation |

A Host example can branch on the ASC-STL capability:

```cpp
#include <asc/std/version>
#include <asc/std/array>

#if asc_stl_lib_has_to_array
constexpr int input[2] = {2, 4};
constexpr auto values = asc::std::to_array(input);
static_assert(values[1] == 4);
#endif
```

## Migrate old feature checks

Use asc_stl_lib_x >= YYYYMML for complete standard features. Partial features
have no revision macro. See the [feature inventory](std_feature_test.md) for the
mapping, requirements and conditions; HAS queries retain their subset meaning.

```cpp
#include <asc/std/version>
#include <asc/std/array>

#if defined(asc_stl_lib_to_array) && asc_stl_lib_to_array >= 201907L
constexpr auto values = asc::std::to_array({2, 4});
static_assert(values[1] == 4);
#endif
```

CANN_ASC_STL_ENABLE_LEGACY_STD_FEATURE_MACROS is now inert. Migrate old ASC checks
to asc_stl_lib_source_location / asc_stl_lib_unreachable, or retain HAS
queries for the original subsets. Host __cpp_lib_* describes Host std only.

Host C++20 source_location::current is consteval when immediate functions are
supported, so explicit arguments must satisfy constant-expression requirements.
Its C++17/Device constexpr subset remains. unreachable is explicitly noexcept.

## Host system libraries

The duplicate-key lookup, complex frequency-response and padded tensor-view
usage paths have been checked in C++17 with GCC 9.5 as well as GCC 13. This does
not establish support for every header on every GCC release. Type identity checks
in these dependencies use ASC-STL traits rather than requiring the newer
`__is_same` builtin. The trivial-destructor trait uses GCC's legacy
`__has_trivial_destructor` when builtin feature detection is unavailable.
GCC 9.5 in Host C++17 mode can include `<asc/std/algorithm>` and use
`ranges::find` with `asc::std::set` and `asc::std::map` iterators. The scoped
atomic declarations included by this header use `asc::std::is_same_v` to check
the four supported integer types.
On a compiler without `__builtin_bit_cast`, floating-point codecs remain usable
at runtime, but conversions requiring that operation are not constant expressions.
Check whether `asc_stl_lib_bit_cast` is defined before requiring constexpr
bit casts. Pair-like constructor constraints reject non-tuple-like sources before
attempting element access; this also permits reference tuples used by slicing.

Custom lookup for `ranges::iter_swap` also supports GCC 9/11 Host builds.
An iterator may provide a two-argument `iter_swap` as a hidden friend or in its
associated namespace. A valid customization remains usable when dereferencing
the iterator returns a read-only reference. Without such a customization,
availability still follows element swapping or the move-exchange fallback.

The C++20 `<asc/std/cuchar>` functions `c8rtomb` and `mbrtoc8` must be exported by
the actual system `<cuchar>`. On GNU/Linux this normally needs glibc 2.36 or later
and a libstdc++ built with that capability. Ubuntu 24.04 with GCC 13/glibc 2.39
provides the tested combination. Updating only the compiler is insufficient;
compile, link and run in the same environment. Do not inject another glibc globally
into a CANN installation. See also [known device limitations](known_limitations.md).

## C++17/C++20 simulator regressions

`bash scripts/ci-cannsim-check.sh` builds and runs the C++17 and C++20 suites in
Release mode. The range-algorithm case assigns eight input lengths to disjoint
data slices in eight blocks of one launch; every length still checks all results
in both GM and UB. The W13/W14 SIMT case assigns six independent single-thread check groups
to six blocks in one launch, then aggregates their results in a separate
four-thread synchronization launch to reduce repeated simulator dispatch.

`ASC_STL_CANNSIM_CASE_TIMEOUT_SECONDS` sets the base timeout for simulator regression
tests and defaults to 600 seconds. `runtime.cannsim.numeric-types.simt` uses 1.5 times
the base timeout, or 900 seconds by default. A timeout counts as a failure.
Compare regression timings with the same simulator, toolchain and resources;
a passing server run does not establish success in another CI environment.
