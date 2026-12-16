/*
 * Copyright 2026 湖北多样性算力应用创新研究院 (Hubei Institute for Heterogeneous Computing Applications)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "bench_host.hpp"
#include "fp32_math.hpp"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <asc/std/bit>
#include <limits>
#include <string_view>
#include <vector>

void launch_math(math_bench::Function, const float*, const float*, const float*, float*, int, float*, void*);

namespace math_bench {
constexpr int period = 4096;
inline float fraction(int i, int seed)
{
    return static_cast<float>((i * (2 * seed + 1) + seed) & (period - 1)) / (period - 1);
}
inline float logarithmic(float low, float high, float fraction)
{
    return static_cast<float>(std::pow(10.0, double(low) + (double(high) - low) * fraction));
}
struct Point {
    float a, b, c, expected;
};
inline Point point(Case test, int i)
{
    const float u = fraction(i, 17);
    Point p{};
    switch (test.function) {
        case Function::exp:
        case Function::expm1:
            p.a = -64.0f + 128.0f * u;
            break;
        case Function::exp2:
            p.a = -90.0f + 180.0f * u;
            break;
        case Function::log:
        case Function::log2:
        case Function::log10:
            p.a = logarithmic(-16, 16, u);
            break;
        case Function::log1p:
            p.a = logarithmic(-10, 6, u);
            break;
        case Function::sin:
        case Function::cos:
        case Function::tan:
            p.a = test.amplitude * (2 * u - 1);
            break;
        case Function::sqrt:
            p.a = logarithmic(-16, 16, u);
            if (i == 0)
                p.a = -1;  // Invalid domain.
            if (i == 1)
                p.a = -0.0f;
            break;
        case Function::fma:
            p.a = logarithmic(-4, 4, u);
            p.b = logarithmic(-4, 4, fraction(i, 117));
            p.c = logarithmic(-4, 4, fraction(i, 997));
            if (i == 0) {  // Fused gives -2^-46; separate product and sum would give zero.
                p.a = 1.0f + 0x1p-23f;
                p.b = 1.0f - 0x1p-23f;
                p.c = -1.0f;
            }
            break;
    }
    return p;
}

inline float expected_value(Function fn, Point p)
{
    const long double x = p.a;
    switch (fn) {
        case Function::exp:
            p.expected = std::exp(x);
            break;
        case Function::exp2:
            p.expected = std::exp2(x);
            break;
        case Function::expm1:
            p.expected = std::expm1(x);
            break;
        case Function::log:
            p.expected = std::log(x);
            break;
        case Function::log2:
            p.expected = std::log2(x);
            break;
        case Function::log10:
            p.expected = std::log10(x);
            break;
        case Function::log1p:
            p.expected = std::log1p(x);
            break;
        case Function::sin:
            p.expected = std::sin(x);
            break;
        case Function::cos:
            p.expected = std::cos(x);
            break;
        case Function::tan:
            p.expected = std::tan(x);
            break;
        case Function::sqrt:
            p.expected = std::sqrt(x);
            break;
        case Function::fma:
            p.expected = std::fma(p.a, p.b, p.c);
            break;
    }
    return p.expected;
}
inline std::uint32_t ordered(float x)
{
    const auto bits = asc::std::bit_cast<std::uint32_t>(x);
    return (bits & 0x80000000u) ? ~bits : bits | 0x80000000u;
}
inline float toggle(float x, unsigned bit)
{
    return asc::std::bit_cast<float>(asc::std::bit_cast<unsigned>(x) ^ bit);
}

inline int run_throughput(Case test, int n, const char* variant)
{
    if (n > 524288)
        return 2;
    bench::Session session;
    bench::Buffer<float> output(n);
    bench::Buffer<float> last_input(n);
    std::vector<float> values(n, std::numeric_limits<float>::quiet_NaN());
    std::vector<float> inputs(n);
    output.upload(values.data(), n);
    last_input.upload(values.data(), n);
    session.measure([&] {
        launch_math(test.function, nullptr, nullptr, nullptr, output.get(), n, last_input.get(), session.stream());
    });
    output.download(values.data(), n);
    last_input.download(inputs.data(), n);
    for (int i = 0; i < n; ++i) {
        const float start = std::fma(static_cast<float>(i), 1e-4f, 1.0f) + 0.0002f;
        const unsigned delta = asc::std::bit_cast<unsigned>(start) ^ asc::std::bit_cast<unsigned>(inputs[i]);
        if (delta > 1) {
            std::fprintf(stderr, "invalid final operand at %d: %.9g vs %.9g\n", i, inputs[i], start);
            return 1;
        }
        const float b = std::fma(static_cast<float>(i), 0.0007f, 1.5f);
        const Point last{inputs[i], toggle(b, delta), toggle(0.5f, delta), 0.0f};
        const float expected = expected_value(test.function, last);
        const auto x = ordered(values[i]);
        const auto y = ordered(expected);
        if (!std::isfinite(values[i]) || (x > y ? x - y : y - x) > (test.function == Function::fma ? 0u : 8u)) {
            std::fprintf(
                stderr, "chain %d, last input %.9g expected %.9g observed %.9g\n", i, inputs[i], expected, values[i]);
            return 1;
        }
    }
    std::printf("evaluations=%lld\nPASS %s %d\n", 1024LL * n, variant, n);
    return 0;
}
inline int run_accuracy(const Case& test, int n, const char* variant)
{
    const bool fma = test.function == Function::fma;
    std::vector<Point> points(period);
    for (int i = 0; i < period; ++i) {
        points[i] = point(test, i);
        points[i].expected = expected_value(test.function, points[i]);
    }
    bench::Session session;
    bench::Buffer<float> a(n);
    bench::Buffer<float> b(fma ? n : 1);
    bench::Buffer<float> c(fma ? n : 1);
    bench::Buffer<float> out(n);
    std::vector<float> transfer(n);
    auto upload = [&](bench::Buffer<float>& buffer, float Point::*member) {
        for (int i = 0; i < n; ++i)
            transfer[i] = points[i % period].*member;
        buffer.upload(transfer.data(), n);
    };
    upload(a, &Point::a);
    if (fma) {
        upload(b, &Point::b);
        upload(c, &Point::c);
    }
    std::fill(transfer.begin(), transfer.end(), std::numeric_limits<float>::infinity());
    out.upload(transfer.data(), n);
    session.measure(
        [&] { launch_math(test.function, a.get(), b.get(), c.get(), out.get(), n, nullptr, session.stream()); });
    out.download(transfer.data(), n);
    std::uint32_t largest = 0;
    for (int i = 0; i < n; ++i) {
        const float expected = points[i % period].expected;
        const float observed = transfer[i];
        const auto x = ordered(expected);
        const auto y = ordered(observed);
        const auto distance = x > y ? x - y : y - x;
        // FMA and the signed-zero square root are sensitive to exact rounding/sign.
        const bool exact = fma || expected == 0.0f;
        bool ok =
            std::isnan(expected) ? std::isnan(observed) : (std::isfinite(observed) && distance <= (exact ? 0u : 8u));
        if (!ok) {
            std::fprintf(stderr, "%s input[%d]=%.9g expected %.9g observed %.9g ULP %u\n", test.name, i,
                points[i % period].a, expected, observed, distance);
            return 1;
        }
        if (std::isfinite(expected))
            largest = std::max(largest, distance);
    }
    std::printf("max_ulp=%u\nPASS %s %d\n", largest, variant, n);
    return 0;
}

template <size_t Count>
int run(int argc, char** argv, const Case (&cases)[Count])
{
    if (argc != 3)
        return 2;
    const std::string_view size(argv[2]);
    int n = 0;
    const auto parsed = std::from_chars(size.data(), size.data() + size.size(), n);
    std::string_view name(argv[1]);
    const bool accuracy = name.size() > 9 && name.substr(name.size() - 9) == "-accuracy";
    if (accuracy)
        name.remove_suffix(9);
    auto test = std::find_if(cases, cases + Count, [&](Case c) { return name == c.name; });
    if (test == cases + Count || parsed.ec != std::errc{} || parsed.ptr != size.data() + size.size() || n < 1 ||
        n > (1 << 28))
        return 2;
    if (!accuracy && test->amplitude == 0)
        return run_throughput(*test, n, argv[1]);
    return run_accuracy(*test, n, argv[1]);
}
}  // namespace math_bench
