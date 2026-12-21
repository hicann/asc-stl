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

#include <asc/std/deque>
#include <asc/std/forward_list>
#include <asc/std/inplace_vector>
#include <asc/std/list>
#include <asc/std/queue>
#include <asc/std/stack>
#include <asc/std/string>
#include <asc/std/vector>
#include <cstring>

#include "../../../../support/fixed_sequence.h"
#include "../../../../support/inline_arena_allocator.h"

namespace s = asc::std;
using allocator = asc_stl_test::inline_arena_allocator<int>;
using char_allocator = asc_stl_test::inline_arena_allocator<char>;
using sequence = asc_stl_test::fixed_sequence<int, 4>;

int main(int argc, char** argv)
{
    static_assert(CANN_ASC_STL_DETAIL_ASSERTIONS_ENABLED == EXPECT_CHECK);
    asc_stl_test::inline_arena arena{};
    s::vector<int, allocator> v{allocator(&arena)};
    s::deque<int, allocator> d{allocator(&arena)};
    s::list<int, allocator> l{allocator(&arena)};
    s::forward_list<int, allocator> f{allocator(&arena)};
    s::basic_string<char, s::char_traits<char>, char_allocator> text{char_allocator(&arena)};
    s::inplace_vector<int, 1> small;
    s::inplace_vector<int, 0> zero;
    s::stack<int, sequence> stack;
    s::queue<int, sequence> queue;
    s::priority_queue<int, sequence> heap;
    const auto& cv = v;
    const auto& cd = d;
    const auto& cl = l;
    const auto& cf = f;
    const auto& ct = text;
    const auto& cs = small;
    const auto& cstack = stack;
    const auto& cqueue = queue;

    // The custom adaptor storage deliberately has no checks of its own.
#define CHECK_INVALID(operation)                   \
    if (::std::strcmp(argv[1], #operation) == 0) { \
        static_cast<void>(operation);              \
        return 2;                                  \
    }
    if (argc > 1) {
        CHECK_INVALID(v.front())
        CHECK_INVALID(cv.front())
        CHECK_INVALID(v.back())
        CHECK_INVALID(cv.back())
        CHECK_INVALID(v.pop_back())
        CHECK_INVALID(d.front())
        CHECK_INVALID(cd.front())
        CHECK_INVALID(d.back())
        CHECK_INVALID(cd.back())
        CHECK_INVALID(d.pop_front())
        CHECK_INVALID(d.pop_back())
        CHECK_INVALID(l.front())
        CHECK_INVALID(cl.front())
        CHECK_INVALID(l.back())
        CHECK_INVALID(cl.back())
        CHECK_INVALID(l.pop_front())
        CHECK_INVALID(l.pop_back())
        CHECK_INVALID(*l.end())
        CHECK_INVALID(++l.end())
        CHECK_INVALID(--l.end())
        CHECK_INVALID(f.front())
        CHECK_INVALID(cf.front())
        CHECK_INVALID(f.pop_front())
        CHECK_INVALID(*f.end())
        CHECK_INVALID(++f.end())
        CHECK_INVALID(text.front())
        CHECK_INVALID(ct.front())
        CHECK_INVALID(text.back())
        CHECK_INVALID(ct.back())
        CHECK_INVALID(small.front())
        CHECK_INVALID(cs.front())
        CHECK_INVALID(small.back())
        CHECK_INVALID(cs.back())
        CHECK_INVALID(small.pop_back())
        CHECK_INVALID(zero.unchecked_push_back(1))
        CHECK_INVALID(stack.top())
        CHECK_INVALID(cstack.top())
        CHECK_INVALID(stack.pop())
        CHECK_INVALID(queue.front())
        CHECK_INVALID(cqueue.front())
        CHECK_INVALID(queue.back())
        CHECK_INVALID(cqueue.back())
        CHECK_INVALID(queue.pop())
        CHECK_INVALID(heap.top())
        CHECK_INVALID(heap.pop())
    }

    if (ct[0] != '\0' || text[0] != '\0' || zero.try_push_back(1) || zero.try_emplace_back(2))
        return 3;
    v.push_back(3);
    d.push_front(4);
    l.push_back(5);
    f.push_front(6);
    text.push_back('a');
    small.unchecked_emplace_back(7);
    if (argc > 1) {
        CHECK_INVALID(v[1])
        CHECK_INVALID(cv[1])
        CHECK_INVALID(d[1])
        CHECK_INVALID(cd[1])
        CHECK_INVALID(d.begin()[1])
        CHECK_INVALID(--l.begin())
        CHECK_INVALID(text[2])
        CHECK_INVALID(ct[2])
        CHECK_INVALID(small[1])
        CHECK_INVALID(cs[1])
        CHECK_INVALID(small.unchecked_emplace_back(8))
        CHECK_INVALID(small.erase(small.end()))
        CHECK_INVALID(small.erase(small.end(), small.begin()))
        return 4;
    }
#undef CHECK_INVALID
    if (cv.front() != 3 || v.back() != 3 || cv[0] != 3 || cd.front() != 4 || d.back() != 4 || d.begin()[0] != 4 ||
        cl.front() != 5 || l.back() != 5 || *--l.end() != 5 || cf.front() != 6 || ct[ct.size()] != '\0' ||
        text[text.size()] != '\0' || ct.front() != 'a' || text.back() != 'a' || cs[0] != 7 ||
        small.try_emplace_back(8) || small.try_push_back(9))
        return 5;
    if (small.erase(small.end(), small.end()) != small.end() || small.size() != 1)
        return 6;
    stack.push(8);
    queue.push(9);
    heap.push(10);
    if (cstack.top() != 8 || cqueue.front() != 9 || queue.back() != 9 || heap.top() != 10)
        return 7;
    stack.pop();
    queue.pop();
    heap.pop();
    v.pop_back();
    d.pop_front();
    l.pop_back();
    f.pop_front();
    text.clear();
    small.pop_back();
    return v.empty() && d.empty() && l.empty() && f.empty() && ct[0] == '\0' && small.empty() && stack.empty() &&
            queue.empty() && heap.empty() ?
        0 :
        8;
}
