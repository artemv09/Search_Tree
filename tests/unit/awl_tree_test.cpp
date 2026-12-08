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

// TODO: in tests make local variables const by default
// TODO: check size(), empty()

TEST(AVLTreeTest, Empty_Select)
{
    search_tools::AVL_Tree<int> container;

    // TODO: check that size is 0
    EXPECT_EQ(container.select(0), std::nullopt);
    EXPECT_EQ(container.select(1), std::nullopt);
    EXPECT_EQ(container.count_less(2), 0u); // TODO: INT_MAX makes more sense that 2 here
    EXPECT_EQ(container.range_count(-1, 8), 0u); // TODO: just (INT_MIN; INT_MAX]
    EXPECT_EQ(container.range_count(2, 2), 0u);
}

TEST(AVLTreeTest, Insert_One)
{
    // Assign
    search_tools::AVL_Tree<int> container;

    // Act
    container.insert(2);

    // Assert
    // TODO: check size() == 1, !empty()
    EXPECT_EQ(container.select(1).value(), 2);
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

    EXPECT_EQ(container.select(1).value(), -1);
    EXPECT_EQ(container.select(2).value(), 2);
    EXPECT_EQ(container.select(3).value(), 8);
    EXPECT_EQ(container.select(4), std::nullopt);
}

TEST(AVLTreeTest, No_Duplicates)
{
    // Assign
    search_tools::AVL_Tree<int> container;
    container.insert(2);

    // Act
    container.insert(2);

    // Assert
    EXPECT_EQ(container.select(1).value(), 2);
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

    // --------------------- TODO: 2 tests, not 1

    container.insert(2);
    EXPECT_EQ(container.range_count(10, 5), 0u);
}

TEST(AVLTreeTest, Descending_Order) // TODO: seems like many tests
{
    search_tools::AVL_Tree<int, std::greater<int>> container;
    for (int key : {2, -1, 8})
    {
        container.insert(key);
    }

    EXPECT_EQ(container.select(1).value(), 8);
    EXPECT_EQ(container.select(2).value(), 2);
    EXPECT_EQ(container.select(3).value(), -1);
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

TEST(AVLTreeTest, Single_Rotations) // TODO: useless
{
    // LL
    search_tools::AVL_Tree<int> left_heavy;
    for (int key : {3, 2, 1})
    {
        left_heavy.insert(key);
    }
    EXPECT_EQ(left_heavy.select(1).value(), 1);
    EXPECT_EQ(left_heavy.select(2).value(), 2);
    EXPECT_EQ(left_heavy.select(3).value(), 3);
    EXPECT_EQ(left_heavy.select(4), std::nullopt);
    EXPECT_EQ(left_heavy.count_less(2), 1u);

    // RR
    search_tools::AVL_Tree<int> right_heavy;
    for (int key : {1, 2, 3})
    {
        right_heavy.insert(key);
    }
    EXPECT_EQ(right_heavy.select(1).value(), 1);
    EXPECT_EQ(right_heavy.select(2).value(), 2);
    EXPECT_EQ(right_heavy.select(3).value(), 3);
    EXPECT_EQ(right_heavy.select(4), std::nullopt);
    EXPECT_EQ(right_heavy.count_less(2), 1u);
}

TEST(AVLTreeTest, Double_Rotations) // TODO: useless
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

TEST(AVLTreeTest, Threaded_Copy_Outlives_Original) // TODO: simplify, divide into many tests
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

    // TODO: try matchers
    for (int key : {10, 20, 25, 27, 30, 40, 50, 60, 70})
    {
        EXPECT_EQ(copy->select(index).value(), key);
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
        original.insert(Key(value, fail_on)); // TODO: use emplace(value, fail_on)
    }
    const auto owners = fail_on.use_count();
    EXPECT_THROW((void)Tree{original}, std::runtime_error);
    EXPECT_EQ(fail_on.use_count(), owners);
    EXPECT_EQ(original.size(), 7u);
}
