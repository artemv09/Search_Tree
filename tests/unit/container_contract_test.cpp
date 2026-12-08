#include <gtest/gtest.h>
#include <string>
#include <functional>
#include <optional>
#include <type_traits> // IWYU pragma: keep  // std::is_same_v
#include <utility>

#include "b_tree.hpp"
#include "set_adapter.hpp"
#include "sorted_vector.hpp"
#include "threaded_avl_tree.hpp"

namespace
{
struct Key
{
    int* copies;
    explicit Key(int& count) : copies(&count)
    {
    }
    Key(Key&&) = default;
    Key& operator=(Key&&) = default;
    Key(const Key& other) : copies(other.copies)
    {
        ++*copies;
    }
    Key& operator=(const Key& other)
    {
        copies = other.copies;
        ++*copies;
        return *this;
    }
    bool operator<(const Key&) const
    {
        return false;
    }
};

template <typename Container> void check_select(Container& container)
{
    int copies = 0;
    container.insert(Key(copies));
    copies = 0;
    auto result = container.select(1);
    static_assert(
        std::is_same_v<decltype(result), std::optional<std::reference_wrapper<const Key>>>);
    ASSERT_TRUE(result);
    EXPECT_EQ(&result->get(), &container.select(1).value().get());
    EXPECT_EQ(copies, 0);
}

struct Order
{
    bool descending;
    bool operator()(int left, int right) const
    {
        return descending ? left > right : left < right;
    }
};

template <typename Tree> void check_assignment(Tree& source, Tree& copy, Tree& moved)
{
    for (int i = 0; i < 10; ++i)
    {
        source.insert(i);
    }
    copy.insert(-1);
    copy = source;
    copy.insert(10);
    EXPECT_EQ(copy.select(1).value().get(), 10);
    EXPECT_EQ(copy.count_less(2), 8u);
    EXPECT_EQ(source.size(), 10u);

    moved.insert(-2);
    moved = std::move(copy);
    moved.insert(11);
    EXPECT_EQ(moved.select(1).value().get(), 11);
    EXPECT_EQ(moved.count_less(2), 9u);
}
} // namespace

TEST(ContainerContractTest, Select_References_Stored_Key_Without_Copying)
{
    search_tools::Sorted_Vector<Key> vector;
    search_tools::Set_Adapter<Key> set;
    search_tools::AVL_Tree<Key> avl;
    search_tools::B_Tree<Key> btree(2);
    check_select(vector);
    check_select(set);
    check_select(avl);
    check_select(btree);
}

TEST(AVLTreeTest, Assignment_Transfers_Comparator)
{
    search_tools::AVL_Tree<int, Order> source(Order{true}), copy(Order{false}), moved(Order{false});
    check_assignment(source, copy, moved);
}

TEST(BTreeTest, Assignment_Transfers_Degree_And_Comparator)
{
    search_tools::B_Tree<int, Order> source(2, Order{true}), copy(4, Order{false}),
        moved(3, Order{false});
    check_assignment(source, copy, moved);
}
