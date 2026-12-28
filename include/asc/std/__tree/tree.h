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

#ifndef asc_stl_lib_guard_std_detail_tree_tree_h
#define asc_stl_lib_guard_std_detail_tree_tree_h

#include <asc/__detail/assert.h>
#include <asc/__config>

#if defined(asc_stl_lib_detail_implicit_system_header_gcc)
#pragma GCC system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_clang)
#pragma clang system_header
#elif defined(asc_stl_lib_detail_implicit_system_header_msvc)
#pragma system_header
#endif

#include <asc/std/__cstddef/types.h>
#include <asc/std/__exception/terminate.h>
#include <asc/std/__iterator/iterator_traits.h>
#include <asc/std/__memory/addressof.h>
#include <asc/std/__memory/allocator_traits.h>
#include <asc/std/__type_traits/conditional.h>
#include <asc/std/__type_traits/is_same.h>
#include <asc/std/__utility/arena_pair.h>

namespace asc::std {

#ifndef asc_stl_lib_detail_arena_tree_implementation
#define asc_stl_lib_detail_arena_tree_implementation
namespace __arena_associative_detail {

template <class Key, class Value, class KeyOfValue, class Compare, class Allocator>
class basic_tree {
    struct node {
        node* parent;
        node* left;
        node* right;
        int height;
        Value value;

        template <class Input>
        asc_stl_lib_api node(node* ancestor, Input&& input)
            : parent(ancestor), left(nullptr), right(nullptr), height(1), value(static_cast<Input&&>(input))
        {}
    };
    using node_allocator = typename allocator_traits<Allocator>::template rebind_alloc<node>;

public:
    using size_type = __SIZE_TYPE__;

    class iterator {
        // A set stores the key itself. A map stores a pair with a const key.
        // A private element_type interferes with value_type deduction on GCC 9.
        using qualified_value_type = conditional_t<is_same_v<Key, Value>, const Value, Value>;

    public:
        using iterator_category = forward_iterator_tag;
        using value_type = Value;
        using difference_type = ptrdiff_t;
        using pointer = qualified_value_type*;
        using reference = qualified_value_type&;
        asc_stl_lib_api iterator() = default;
        asc_stl_lib_api explicit iterator(node* current) : current_(current)
        {}
        asc_stl_lib_api reference operator*() const
        {
            asc_stl_lib_detail_assert(current_ != nullptr, "tree iterator: invalid position");
            return current_->value;
        }
        asc_stl_lib_api pointer operator->() const
        {
            asc_stl_lib_detail_assert(current_ != nullptr, "tree iterator: invalid position");
            return ::asc::std::addressof(current_->value);
        }
        asc_stl_lib_api iterator& operator++()
        {
            asc_stl_lib_detail_assert(current_ != nullptr, "tree iterator: invalid position");
            if (current_->right != nullptr) {
                current_ = minimum(current_->right);
            } else {
                node* child = current_;
                current_ = current_->parent;
                while (current_ != nullptr && child == current_->right) {
                    child = current_;
                    current_ = current_->parent;
                }
            }
            return *this;
        }
        asc_stl_lib_api iterator operator++(int)
        {
            iterator previous = *this;
            ++*this;
            return previous;
        }
        friend asc_stl_lib_api bool operator==(iterator left, iterator right)
        {
            return left.current_ == right.current_;
        }
        friend asc_stl_lib_api bool operator!=(iterator left, iterator right)
        {
            return !(left == right);
        }

    private:
        friend class basic_tree;
        asc_stl_lib_api static node* minimum(node* current)
        {
            while (current != nullptr && current->left != nullptr)
                current = current->left;
            return current;
        }
        node* current_ = nullptr;
    };

    asc_stl_lib_api basic_tree(const Compare& compare, const Allocator& allocator)
        : compare_(compare), allocator_(allocator)
    {}
    basic_tree(const basic_tree&) = delete;
    basic_tree& operator=(const basic_tree&) = delete;
    asc_stl_lib_api basic_tree(basic_tree&& other) noexcept
        : compare_(other.compare_), allocator_(other.allocator_), root_(other.root_), size_(other.size_)
    {
        other.root_ = nullptr;
        other.size_ = 0;
    }
    asc_stl_lib_api basic_tree& operator=(basic_tree&& other) noexcept
    {
        if (this != &other) {
            clear();
            compare_ = other.compare_;
            allocator_ = other.allocator_;
            root_ = other.root_;
            size_ = other.size_;
            other.root_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }
    asc_stl_lib_api ~basic_tree()
    {
        clear();
    }

    asc_stl_lib_api bool empty() const noexcept
    {
        return size_ == 0;
    }
    asc_stl_lib_api size_type size() const noexcept
    {
        return size_;
    }
    asc_stl_lib_api iterator begin() noexcept
    {
        return iterator(iterator::minimum(root_));
    }
    asc_stl_lib_api iterator end() noexcept
    {
        return iterator(nullptr);
    }

    template <class Input>
    asc_stl_lib_api __arena_pair<iterator, bool> insert(Input&& input)
    {
        const Key& key = key_of_(input);
        node* parent = nullptr;
        node** link = &root_;
        while (*link != nullptr) {
            parent = *link;
            const Key& current = key_of_(parent->value);
            if (compare_(key, current))
                link = &parent->left;
            else if (compare_(current, key))
                link = &parent->right;
            else
                return __arena_pair<iterator, bool>(iterator(parent), false);
        }
        node_allocator nodes(allocator_);
        node* created = nodes.allocate(1);
        if (created == nullptr) {
            // Constructing at the null address would be undefined behavior;
            // unlike a duplicate key this cannot be reported via the result.
            terminate();
        }
        ::new (static_cast<void*>(created)) node(parent, static_cast<Input&&>(input));
        *link = created;
        ++size_;
        rebalance_from(parent);
        return __arena_pair<iterator, bool>(iterator(created), true);
    }

    // find/count are noexcept under the container contract: comparator and
    // key-extractor invocations never throw.
    asc_stl_lib_api iterator find(const Key& key) noexcept
    {
        node* current = root_;
        while (current != nullptr) {
            const Key& current_key = key_of_(current->value);
            if (compare_(key, current_key))
                current = current->left;
            else if (compare_(current_key, key))
                current = current->right;
            else
                return iterator(current);
        }
        return end();
    }
    asc_stl_lib_api size_type count(const Key& key) noexcept
    {
        return find(key) == end() ? 0 : 1;
    }
    asc_stl_lib_api void clear() noexcept
    {
        node_allocator nodes(allocator_);
        // Dismantle without recursion and without a fixed-depth stack: relink
        // each node's left subtree below the rightmost node of that subtree,
        // then destroy along the resulting right chain. Peak auxiliary space
        // stays constant regardless of tree height (a fixed stack[32] would
        // overflow once the height passes 32, reachable near ~9.2M nodes).
        node* current = root_;
        while (current != nullptr) {
            if (current->left == nullptr) {
                node* successor = current->right;
                current->~node();
                nodes.deallocate(current, 1);
                current = successor;
            } else {
                node* predecessor = current->left;
                while (predecessor->right != nullptr)
                    predecessor = predecessor->right;
                predecessor->right = current;
                node* subtree = current->left;
                current->left = nullptr;
                current = subtree;
            }
        }
        root_ = nullptr;
        size_ = 0;
    }

private:
    asc_stl_lib_api static int height_of(node* current) noexcept
    {
        return current == nullptr ? 0 : current->height;
    }

    asc_stl_lib_api static void update_height(node* current) noexcept
    {
        const int left_height = height_of(current->left);
        const int right_height = height_of(current->right);
        current->height = 1 + (left_height < right_height ? right_height : left_height);
    }

    asc_stl_lib_api static int balance_of(node* current) noexcept
    {
        return height_of(current->left) - height_of(current->right);
    }

    asc_stl_lib_api void replace_parent_link(node* old_root, node* new_root) noexcept
    {
        node* parent = old_root->parent;
        new_root->parent = parent;
        if (parent == nullptr) {
            root_ = new_root;
        } else if (parent->left == old_root) {
            parent->left = new_root;
        } else {
            parent->right = new_root;
        }
    }

    asc_stl_lib_api node* rotate_left(node* old_root) noexcept
    {
        node* new_root = old_root->right;
        node* middle = new_root->left;
        replace_parent_link(old_root, new_root);
        new_root->left = old_root;
        old_root->parent = new_root;
        old_root->right = middle;
        if (middle != nullptr)
            middle->parent = old_root;
        update_height(old_root);
        update_height(new_root);
        return new_root;
    }

    asc_stl_lib_api node* rotate_right(node* old_root) noexcept
    {
        node* new_root = old_root->left;
        node* middle = new_root->right;
        replace_parent_link(old_root, new_root);
        new_root->right = old_root;
        old_root->parent = new_root;
        old_root->left = middle;
        if (middle != nullptr)
            middle->parent = old_root;
        update_height(old_root);
        update_height(new_root);
        return new_root;
    }

    asc_stl_lib_api node* rebalance(node* current) noexcept
    {
        update_height(current);
        const int balance = balance_of(current);
        if (balance > 1) {
            if (balance_of(current->left) < 0)
                rotate_left(current->left);
            return rotate_right(current);
        }
        if (balance < -1) {
            if (balance_of(current->right) > 0)
                rotate_right(current->right);
            return rotate_left(current);
        }
        return current;
    }

    asc_stl_lib_api void rebalance_from(node* current) noexcept
    {
        while (current != nullptr) {
            node* subtree_root = rebalance(current);
            current = subtree_root->parent;
        }
    }

    Compare compare_;
    Allocator allocator_;
    KeyOfValue key_of_{};
    node* root_ = nullptr;
    size_type size_ = 0;
};

}  // namespace __arena_associative_detail
#endif

}  // namespace asc::std

#endif  // asc_stl_lib_guard_std_detail_tree_tree_h
