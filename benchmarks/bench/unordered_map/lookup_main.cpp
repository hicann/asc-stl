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
#include "../../support/micro_host.hpp"

void prepare(bool, unsigned*, unsigned, void*);
void launch(bool, unsigned*, const unsigned*, unsigned*, unsigned, void*);
void destroy(bool, unsigned*, unsigned, void*);

int main(int argc, char** argv)
{
    constexpr const char* modes[] = {"spread-hit", "spread-mixed", "collide-hit", "collide-mixed"};
    micro::Args a{};
    if (!micro::parse(argc, argv, modes, a))
        return 2;
    const unsigned tables = (a.n + 63) / 64;
    std::vector<unsigned> keys(a.n);
    std::vector<unsigned> out(a.n);
    for (unsigned i = 0; i < a.n; ++i)
        keys[i] = (micro::seed(i) % 16) + ((a.variant & 1) && (i & 1) ? 16 : 0);
    bench::Session session;
    bench::Buffer<unsigned> workspace(size_t(tables) * 1024);
    bench::Buffer<unsigned> device_keys(a.n);
    bench::Buffer<unsigned> device_out(a.n);
    device_keys.upload(keys.data(), a.n);
    const bool collision = a.variant >= 2;
    prepare(collision, workspace.get(), tables, session.stream());
    session.sync();
    session.measure(
        [&] { launch(collision, workspace.get(), device_keys.get(), device_out.get(), a.n, session.stream()); });
    device_out.download(out.data(), a.n);
    destroy(collision, workspace.get(), tables, session.stream());
    session.sync();
    for (unsigned i = 0; i < a.n; ++i)
        if (out[i] != (keys[i] < 16 ? keys[i] + 17 * (i / 64) : ~0u))
            return micro::finish(false, argv[1], a.n);
    return micro::finish(true, argv[1], a.n);
}
