#include <gtest/gtest.h>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <memory>
#include <optional>
#include <stdexcept>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

#include "threaded_avl_tree.hpp"

TEST(AVLTreeTest, Empty_Select)
{
    search_tools::AVL_Tree<int> container;

    EXPECT_EQ(container.select(0), std::nullopt);
    EXPECT_EQ(container.select(1), std::nullopt);
    EXPECT_EQ(container.count_less(2), 0u);
    EXPECT_EQ(container.range_count(-1, 8), 0u);
    EXPECT_EQ(container.range_count(2, 2), 0u);
}

TEST(AVLTreeTest, Insert_One)
{
    search_tools::AVL_Tree<int> container;
    container.insert(2);

    EXPECT_EQ(container.select(1).value().get(), 2);
    EXPECT_EQ(container.select(0), std::nullopt);
    EXPECT_EQ(container.select(2), std::nullopt);
}

TEST(AVLTreeTest, Unsorted_Insert)
{
    search_tools::AVL_Tree<int> container;
    for (int key : {8, -1, 2})
    {
        container.insert(key);
    }

    EXPECT_EQ(container.select(1).value().get(), -1);
    EXPECT_EQ(container.select(2).value().get(), 2);
    EXPECT_EQ(container.select(3).value().get(), 8);
    EXPECT_EQ(container.select(4), std::nullopt);
}

TEST(AVLTreeTest, No_Duplicates)
{
    search_tools::AVL_Tree<int> container;
    container.insert(2);
    container.insert(2);

    EXPECT_EQ(container.select(1).value().get(), 2);
    EXPECT_EQ(container.select(2), std::nullopt);
    EXPECT_EQ(container.count_less(3), 1u);
}

TEST(AVLTreeTest, Count_Less)
{
    search_tools::AVL_Tree<int> container;
    for (int key : {8, -1, 2})
    {
        container.insert(key);
    }

    EXPECT_EQ(container.count_less(-2), 0u);
    EXPECT_EQ(container.count_less(-1), 0u);
    EXPECT_EQ(container.count_less(0), 1u);
    EXPECT_EQ(container.count_less(2), 1u);
    EXPECT_EQ(container.count_less(3), 2u);
    EXPECT_EQ(container.count_less(8), 2u);
    EXPECT_EQ(container.count_less(9), 3u);
}

TEST(AVLTreeTest, Range_Bounds)
{
    search_tools::AVL_Tree<int> container;
    for (int key : {8, -1, 2})
    {
        container.insert(key);
    }

    EXPECT_EQ(container.range_count(-1, 8), 2u);
    EXPECT_EQ(container.range_count(-1, 2), 1u);
    EXPECT_EQ(container.range_count(2, 8), 1u);
    EXPECT_EQ(container.range_count(-2, 9), 3u);
    EXPECT_EQ(container.range_count(0, 7), 1u);
    EXPECT_EQ(container.range_count(3, 7), 0u);
    EXPECT_EQ(container.range_count(2, 2), 0u);
    EXPECT_EQ(container.range_count(0, 0), 0u);
}

TEST(AVLTreeTest, Reverse_Range)
{
    search_tools::AVL_Tree<int> container;
    EXPECT_EQ(container.range_count(10, 5), 0u);

    container.insert(2);
    EXPECT_EQ(container.range_count(10, 5), 0u);
}

TEST(AVLTreeTest, Descending_Order)
{
    search_tools::AVL_Tree<int, std::greater<int>> container;
    for (int key : {2, -1, 8})
    {
        container.insert(key);
    }

    EXPECT_EQ(container.select(1).value().get(), 8);
    EXPECT_EQ(container.select(2).value().get(), 2);
    EXPECT_EQ(container.select(3).value().get(), -1);
    EXPECT_EQ(container.select(4), std::nullopt);
    // With std::greater, keys larger than x come before x
    EXPECT_EQ(container.count_less(9), 0u);
    EXPECT_EQ(container.count_less(8), 0u);
    EXPECT_EQ(container.count_less(2), 1u);
    EXPECT_EQ(container.count_less(0), 2u);
    EXPECT_EQ(container.count_less(-2), 3u);
    EXPECT_EQ(container.range_count(8, -1), 2u);
    EXPECT_EQ(container.range_count(8, 2), 1u);
    EXPECT_EQ(container.range_count(2, 2), 0u);
    EXPECT_EQ(container.range_count(-1, 8), 0u);
}

TEST(AVLTreeTest, Single_Rotations)
{
    // LL
    search_tools::AVL_Tree<int> left_heavy;
    for (int key : {3, 2, 1})
    {
        left_heavy.insert(key);
    }
    EXPECT_EQ(left_heavy.select(1).value().get(), 1);
    EXPECT_EQ(left_heavy.select(2).value().get(), 2);
    EXPECT_EQ(left_heavy.select(3).value().get(), 3);
    EXPECT_EQ(left_heavy.select(4), std::nullopt);
    EXPECT_EQ(left_heavy.count_less(2), 1u);

    // RR
    search_tools::AVL_Tree<int> right_heavy;
    for (int key : {1, 2, 3})
    {
        right_heavy.insert(key);
    }
    EXPECT_EQ(right_heavy.select(1).value().get(), 1);
    EXPECT_EQ(right_heavy.select(2).value().get(), 2);
    EXPECT_EQ(right_heavy.select(3).value().get(), 3);
    EXPECT_EQ(right_heavy.select(4), std::nullopt);
    EXPECT_EQ(right_heavy.count_less(2), 1u);
}

TEST(AVLTreeTest, Double_Rotations)
{
    // LR
    search_tools::AVL_Tree<int> left_right;
    for (int key : {3, 1, 2})
    {
        left_right.insert(key);
    }
    EXPECT_EQ(left_right.select(1).value().get(), 1);
    EXPECT_EQ(left_right.select(2).value().get(), 2);
    EXPECT_EQ(left_right.select(3).value().get(), 3);
    EXPECT_EQ(left_right.select(4), std::nullopt);
    EXPECT_EQ(left_right.count_less(2), 1u);

    // RL
    search_tools::AVL_Tree<int> right_left;
    for (int key : {1, 3, 2})
    {
        right_left.insert(key);
    }
    EXPECT_EQ(right_left.select(1).value().get(), 1);
    EXPECT_EQ(right_left.select(2).value().get(), 2);
    EXPECT_EQ(right_left.select(3).value().get(), 3);
    EXPECT_EQ(right_left.select(4), std::nullopt);
    EXPECT_EQ(right_left.count_less(2), 1u);
}

TEST(AVLTreeTest, Threaded_Copy_Outlives_Original)
{
    std::optional<search_tools::AVL_Tree<int>> copy;
    {
        search_tools::AVL_Tree<int> original;
        for (int key : {40, 20, 60, 10, 30, 50, 70})
        {
            original.insert(key);
        }
        copy.emplace(original);
        original.insert(5);
        EXPECT_EQ(copy->size(), 7u);
    }

    copy->insert(25);
    copy->insert(27);
    EXPECT_EQ(copy->size(), 9u);
    std::size_t index = 1;
    for (int key : {10, 20, 25, 27, 30, 40, 50, 60, 70})
    {
        EXPECT_EQ(copy->select(index).value().get(), key);
        EXPECT_EQ(copy->count_less(key), index - 1);
        ++index;
    }
}

TEST(AVLTreeTest, Failed_Copy_Releases_Completed_Subtrees)
{
    struct Key
    {
        int value;
        std::shared_ptr<int> fail_on;

        Key(int value, std::shared_ptr<int> fail_on) : value(value), fail_on(std::move(fail_on))
        {
        }
        Key(Key&&) = default;
        Key(const Key& other) : value(other.value), fail_on(other.fail_on)
        {
            if (value == *fail_on)
            {
                throw std::runtime_error("key copy failed");
            }
        }
        bool operator<(const Key& other) const
        {
            return value < other.value;
        }
    };

    using Tree = search_tools::AVL_Tree<Key>;
    Tree original;
    auto fail_on = std::make_shared<int>(7);
    for (int value : {4, 2, 6, 1, 3, 5, 7})
    {
        original.insert(Key(value, fail_on));
    }
    const auto owners = fail_on.use_count();
    EXPECT_THROW((void)Tree(original), std::runtime_error);
    EXPECT_EQ(fail_on.use_count(), owners);
    EXPECT_EQ(original.size(), 7u);
}

TEST(AVLTreeTest, Move_Transfers_Stateful_Comparator_With_Tree)
{
    struct Order
    {
        bool descending;

        explicit Order(bool descending) : descending(descending)
        {
        }
        Order(Order&&) = default;
        Order& operator=(Order&&) = default;
        bool operator()(int l, int r) const
        {
            return descending ? l > r : l < r;
        }
    };

    using Tree = search_tools::AVL_Tree<int, Order>;
    static_assert(std::is_nothrow_move_constructible_v<Tree>);
    static_assert(std::is_nothrow_move_assignable_v<Tree>);
    Tree original(Order{true});
    for (int key : {1, 2, 3})
    {
        original.insert(key);
    }
    Tree moved(std::move(original));
    EXPECT_TRUE(original.empty());
    EXPECT_EQ(moved.count_less(1), 2u);

    Tree destination(Order{false});
    destination.insert(10);
    destination.insert(20);
    destination = std::move(moved);

    destination.insert(4);
    EXPECT_EQ(destination.select(1).value().get(), 4);
    EXPECT_EQ(destination.count_less(1), 3u);
    moved.insert(15);
    EXPECT_EQ(moved.select(2).value().get(), 15);
    EXPECT_EQ(moved.count_less(20), 2u);
}

TEST(AVLTreeTest, Draw_Writes_Dot_To_Stream)
{
    search_tools::AVL_Tree<int> tree;
    tree.insert(42);
    tree.insert(17);
    std::ostringstream dot;
    tree.draw(dot);
    const auto text = dot.str();
    EXPECT_TRUE(text.starts_with("digraph ThreadedTree {"));
    EXPECT_NE(text.find(">42</TD>"), std::string::npos);
    EXPECT_NE(text.find(">17</TD>"), std::string::npos);
    EXPECT_NE(text.find("style=dashed"), std::string::npos);
}

TEST(AVLTreeTest, Failed_Comparator_Move_Leaves_Nodes_Owned)
{
    struct Order
    {
        bool fail = false;
        Order() = default;
        Order(Order&& other)
        {
            if (other.fail)
            {
                throw std::runtime_error("comparator move failed");
            }
            fail = true;
        }
        bool operator()(int left, int right) const
        {
            return left < right;
        }
    };
    using Tree = search_tools::AVL_Tree<int, Order>;
    static_assert(!std::is_nothrow_move_constructible_v<Tree>);
    Tree source;
    source.insert(12);
    EXPECT_THROW(Tree{std::move(source)}, std::runtime_error);
    EXPECT_EQ(source.select(1).value().get(), 12);
}
