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

#include <asc/std/barrier>
#include <asc/std/latch>
#include <asc/std/semaphore>
#include <cstring>

int main(int argc, char** argv)
{
    using gate = asc::std::barrier<>;
    using latch = asc::std::latch;
    using permits = asc::std::counting_semaphore<2>;
    if (argc == 1) {
        latch l(1);
        l.count_down(0);
        if (l.try_wait())
            return 1;
        l.count_down();
        l.arrive_and_wait(0);
        gate empty(0);
        gate last(1);
        last.arrive_and_drop();
        permits s(2);
        s.release(0);
        return s.try_acquire() && s.try_acquire() && !s.try_acquire() ? 0 : 1;
    }
    const char* name = argv[1];
    if (std::strcmp(name, "latch-negative") == 0)
        latch(1).count_down(-1);
    if (std::strcmp(name, "latch-overflow") == 0)
        latch(1).count_down(2);
    if (std::strcmp(name, "barrier-init") == 0)
        (void)gate(-1);
    if (std::strcmp(name, "barrier-zero") == 0)
        (void)gate(1).arrive(0);
    if (std::strcmp(name, "barrier-overflow") == 0)
        (void)gate(1).arrive(2);
    if (std::strcmp(name, "barrier-drop") == 0)
        gate(0).arrive_and_drop();
    if (std::strcmp(name, "stale-token") == 0) {
        gate phases(1);
        auto token = phases.arrive();
        phases.arrive_and_wait();
        phases.wait(static_cast<gate::arrival_token&&>(token));
    }
    if (std::strcmp(name, "permits-negative") == 0)
        (void)permits(-1);
    if (std::strcmp(name, "permits-init") == 0)
        (void)permits(3);
    if (std::strcmp(name, "release-negative") == 0)
        permits(1).release(-1);
    if (std::strcmp(name, "release-overflow") == 0)
        permits(1).release(gate::max());
    return 0;
}
