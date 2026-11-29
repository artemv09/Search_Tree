#ifndef AVL_TREE_
#define AVL_TREE_

#include <cstddef>
#include <filesystem>
#include <functional>
#include <algorithm>
#include <optional>
#include <type_traits>
#include <memory>
#include <utility>

#include "tree_graphviz.hpp"


namespace search_tools {

template <typename Type_Val, typename Compare = std::less<Type_Val>>
class AVL_Tree
{
    private:

        enum class Search_Status
        {
            Found,         // Key found
            Insert_Left,   // Insert as the left child of the parent found by the search
            Insert_Right,  // Insert as the right child of the parent found by the search
            Empty_Tree     // The new node becomes the root of the empty tree
        };

        enum class Link_Type : bool
        {
            Child,
            Thread
        };

        struct Node
        {
            Type_Val value_;  // Key stored in this node

            Node* left_   = nullptr;
            Node* right_  = nullptr;
            Node* parent_ = nullptr;
            std::size_t subtree_size_ = 1;
            int height_ = 0;

            Link_Type left_type_  = Link_Type::Thread;
            Link_Type right_type_ = Link_Type::Thread;

            void update_metadata();
            int balance_factor() const;

            explicit Node(const Type_Val& value): value_(value)
            {
            }

            explicit Node(Type_Val&& value): value_(std::move(value))
            {
            }
        };

        struct Search_Result
        {
            Node* node;
            Search_Status status;
        };

        Node* root_ = nullptr;
        Compare comp_;

        Search_Result find_position(const Type_Val& value) const;

        // Rotate the subtree and return its new root
        Node* rotate_left(Node* node);
        Node* rotate_right(Node* node);

        // Check the balance at this node and choose the required rotations
        Node* rebalance(Node* node);

        // Update and rebalance nodes on the path to the root
        void rebalance_up(Node* node);

        // Destroy only owning child links in a partially copied subtree
        static void destroy_subtree(Node* node) noexcept;

        Node* copy_subtree(const Node* source, Node* parent, Node* previous, Node* next);


    public:
        [[nodiscard]] std::size_t size() const noexcept
        {
            return root_ == nullptr ? 0 : root_ -> subtree_size_;
        }

        [[nodiscard]] bool empty() const noexcept
        {
            return root_ == nullptr;
        }

        void insert(Type_Val val);

        [[nodiscard]] std::size_t range_count(const Type_Val& l, const Type_Val& r) const;

        [[nodiscard]] std::optional<Type_Val> select(std::size_t i) const;

        [[nodiscard]] std::size_t count_less(const Type_Val& x) const;

        AVL_Tree(Compare comp = Compare{}) : comp_(std::move(comp)) {}

        ~AVL_Tree();

        AVL_Tree(const AVL_Tree& other);
        AVL_Tree& operator=(const AVL_Tree& other);

        AVL_Tree(AVL_Tree&& other) noexcept(std::is_nothrow_move_constructible_v<Compare>);
        AVL_Tree& operator=(AVL_Tree&& other) noexcept(std::is_nothrow_swappable_v<Compare>);

        void draw() const
        {
            graphiviz::draw_tree(root_);
        }

        void draw(const std::filesystem::path& output) const
        {
            graphiviz::draw_tree(root_, output);
        }
};

template <typename Type_Val, typename Compare>
void AVL_Tree<Type_Val, Compare>::insert(Type_Val val)
{
    Search_Result find_pos = find_position(val);

    switch(find_pos.status)
    {
        case(Search_Status::Empty_Tree):
        {
            auto temporary_root = std::make_unique<Node>(std::move(val));
            root_ = temporary_root.get();
            temporary_root.release();

            break;
        }
        case(Search_Status::Found):
        {
            break;
        }
        case (Search_Status::Insert_Left):
        {
            Node* parent = find_pos.node;

            auto temporary_node = std::make_unique<Node>(std::move(val));
            Node* new_node = temporary_node.get();

            new_node -> parent_ = parent;

            new_node -> left_ = parent -> left_; 
            new_node -> right_ = parent;

            parent -> left_ = new_node;
            parent -> left_type_ = Link_Type::Child;

            temporary_node.release();

            rebalance_up(new_node);
            break;
        }

        case (Search_Status::Insert_Right):
        {
            Node* parent = find_pos.node;

            auto temporary_node = std::make_unique<Node>(std::move(val));
            Node* new_node = temporary_node.get();

            new_node -> parent_ = parent;

            new_node -> left_ = parent;
            new_node -> right_ = parent -> right_; 

            parent -> right_ = new_node;
            parent -> right_type_ = Link_Type::Child;

            temporary_node.release();

            rebalance_up(new_node);
            break;
        }
    }
}

template <typename Type_Val, typename Compare>
typename AVL_Tree<Type_Val, Compare>::Search_Result AVL_Tree<Type_Val, Compare>::find_position(const Type_Val& value) const
{
    if (root_ == nullptr)
    {
        return {nullptr, Search_Status::Empty_Tree};
    }

    Node* current = root_;

    while(true)
    {
        if (comp_(value, current -> value_))
        {
            if (current -> left_type_ == Link_Type::Thread)
            {
                return {current, Search_Status::Insert_Left};
            }
            current = current -> left_;
        }
        else if (comp_(current -> value_, value))
        {
            if (current -> right_type_ == Link_Type::Thread)
            {
                return {current, Search_Status::Insert_Right};
            }
            current = current -> right_;
        }
        else
        {
            return {current, Search_Status::Found};
        }
    }
}

template <typename Type_Val, typename Compare>
void AVL_Tree<Type_Val, Compare>::Node::update_metadata()
{
    const int left_height = left_type_ == Link_Type::Child ? left_ -> height_ : -1;
    const int right_height = right_type_ == Link_Type::Child ? right_ -> height_ : -1;
    const std::size_t left_size = left_type_ == Link_Type::Child ? left_ -> subtree_size_ : 0;
    const std::size_t right_size = right_type_ == Link_Type::Child ? right_ -> subtree_size_ : 0;

    height_ = 1 + std::max(left_height, right_height);
    subtree_size_ = 1 + left_size + right_size;
}

template <typename Type_Val, typename Compare>
int AVL_Tree<Type_Val, Compare>::Node::balance_factor() const
{
    const int left_height = left_type_ == Link_Type::Child ? left_ -> height_ : -1;
    const int right_height = right_type_ == Link_Type::Child ? right_ -> height_ : -1;
    return right_height - left_height;
}

template <typename Type_Val, typename Compare>
typename AVL_Tree<Type_Val, Compare>::Node* AVL_Tree<Type_Val, Compare>::rotate_left(Node* node)
{
    Node* new_root = node -> right_;
    Node* old_parent = node -> parent_;

    if (new_root -> left_type_ == Link_Type::Child)
    {
        node -> right_ = new_root -> left_;
        node -> right_type_ = Link_Type::Child;

        node -> right_ -> parent_ = node;
    }
    else
    {
        node -> right_ = new_root;
        node -> right_type_ = Link_Type::Thread;
    }

    new_root -> left_ = node;
    new_root -> left_type_ = Link_Type::Child;

    node -> parent_ = new_root;
    new_root -> parent_ = old_parent;

    if (old_parent == nullptr)
    {
        root_ = new_root;
    }
    else if (old_parent -> right_type_ == Link_Type::Child &&
             old_parent -> right_ == node)
    {
        old_parent -> right_ = new_root;
    }
    else
    {
        old_parent -> left_ = new_root;
    }

    node -> update_metadata();
    new_root -> update_metadata();

    return new_root;
}

template <typename Type_Val, typename Compare>
typename AVL_Tree<Type_Val, Compare>::Node* AVL_Tree<Type_Val, Compare>::rotate_right(Node* node)
{
    Node* new_root = node -> left_;
    Node* old_parent = node -> parent_;

    if (new_root -> right_type_ == Link_Type::Child)
    {
        node -> left_ = new_root -> right_; 
        node -> left_type_ = Link_Type::Child;

        node -> left_ -> parent_ = node;    
    }
    else
    {
        node -> left_ = new_root;
        node -> left_type_ = Link_Type::Thread;
    }

    new_root -> right_ = node;
    new_root -> right_type_ = Link_Type::Child;

    node -> parent_ = new_root;
    new_root -> parent_ = old_parent;

    if (old_parent == nullptr)
    {
        root_ = new_root;
    }
    else if (old_parent -> left_type_ == Link_Type::Child && old_parent -> left_ == node)
    {
        old_parent -> left_ = new_root;
    }
    else
    {
        old_parent -> right_ = new_root;
    }

    node -> update_metadata();
    new_root -> update_metadata();

    return new_root;
}

template <typename Type_Val, typename Compare>
typename AVL_Tree<Type_Val, Compare>::Node* AVL_Tree<Type_Val, Compare>::rebalance(Node* node)
{
    const int balance = node -> balance_factor();

    if (balance < -1)
    {
        if (node -> left_ -> balance_factor() > 0)
        {
            rotate_left(node -> left_);
        }

        return rotate_right(node);
    }

    if (balance > 1)
    {
        if (node -> right_ -> balance_factor() < 0)
        {
            rotate_right(node -> right_);
        }

        return rotate_left(node);
    }

    return node;
}

template <typename Type_Val, typename Compare>
void AVL_Tree<Type_Val, Compare>::rebalance_up(Node* node)
{
    while (node != nullptr)
    {
        node -> update_metadata();
        node = rebalance(node) -> parent_;
    }
}

template <typename Type_Val, typename Compare>
std::size_t AVL_Tree<Type_Val, Compare>::range_count(const Type_Val& l, const Type_Val& r) const
{
    if (root_ == nullptr || !comp_(l, r))
    {
        return 0;
    }

    const auto count_less_equal = [this](const Type_Val& key) -> std::size_t
    {
        std::size_t count = 0;
        Node* current = root_;

        while (current != nullptr)
        {
            if (!comp_(key, current -> value_))
            {
                ++count;

                if (current -> left_type_ == Link_Type::Child)
                {
                    count += current -> left_ -> subtree_size_;
                }

                current = (current -> right_type_ == Link_Type::Child) ? current -> right_ : nullptr;
            }
            else
            {
                current = (current -> left_type_ == Link_Type::Child) ? current -> left_ : nullptr;
            }
        }

        return count;
    };

    const std::size_t right_count = count_less_equal(r);
    const std::size_t left_count = count_less_equal(l);

    return right_count - left_count;
}

template <typename Type_Val, typename Compare>
std::optional<Type_Val> AVL_Tree<Type_Val, Compare>::select(std::size_t i) const
{
    if (i == 0 || i > size())
    {
        return std::nullopt;
    }

    const Node* current = root_;

    while (current != nullptr)
    {
        const std::size_t left_size = (current -> left_type_ == Link_Type::Child) ? current -> left_ -> subtree_size_ : 0;

        if (i == left_size + 1)
        {
            return current -> value_;
        }

        if (i <= left_size)
        {
            current = current -> left_;
        }
        else
        {
            i -= left_size + 1;

            current = (current -> right_type_ == Link_Type::Child) ? current -> right_ : nullptr;
        }
    }

    return std::nullopt;
}

template <typename Type_Val, typename Compare>
std::size_t AVL_Tree<Type_Val, Compare>::count_less(const Type_Val& x) const
{
    std::size_t count = 0;
    const Node* current = root_;

    while (current != nullptr)
    {
        if (comp_(current -> value_, x))
        {
            ++count;

            if (current -> left_type_ == Link_Type::Child)
            {
                count += current -> left_ -> subtree_size_;
            }

            current = (current -> right_type_ == Link_Type::Child) ? current -> right_ : nullptr;
        }
        else
        {
            current = (current -> left_type_ == Link_Type::Child) ? current -> left_ : nullptr;
        }
    }

    return count;
}

template <typename Type_Val, typename Compare> // Free all nodes owned by the tree
AVL_Tree<Type_Val, Compare>::~AVL_Tree()
{
    Node* del_key = root_;

    if (del_key == nullptr)
    {
        return;
    }

    while (del_key -> left_type_ == Link_Type::Child)
    {
        del_key = del_key -> left_;
    }

    while (del_key != nullptr)
    {
        Node* next = del_key -> right_;

        if (del_key -> right_type_ == Link_Type::Child)
        {
            while (next -> left_type_ == Link_Type::Child)
            {
                next = next -> left_;
            }
        }

        delete del_key;
        del_key = next;
    }
}

template <typename Type_Val, typename Compare>
void AVL_Tree<Type_Val, Compare>::destroy_subtree(Node* node) noexcept
{
    if (node == nullptr)
    {
        return;
    }

    if (node -> left_type_ == Link_Type::Child)
    {
        destroy_subtree(node -> left_);
    }

    if (node -> right_type_ == Link_Type::Child)
    {
        destroy_subtree(node -> right_);
    }

    delete node;
}

template <typename Type_Val, typename Compare>
typename AVL_Tree<Type_Val, Compare>::Node* AVL_Tree<Type_Val, Compare>::copy_subtree(
    const Node* source,
    Node* parent,
    Node* previous,
    Node* next)
{
    if (source == nullptr)
    {
        return nullptr;
    }

    std::unique_ptr<Node, decltype(&destroy_subtree)> node(new Node(source -> value_), &destroy_subtree);

    node -> parent_ = parent;
    node -> height_ = source -> height_;
    node -> subtree_size_ = source -> subtree_size_;

    node -> left_ = previous;
    node -> right_ = next;

    if (source -> left_type_ == Link_Type::Child)
    {
        node -> left_ = copy_subtree(source -> left_, node.get(), previous, node.get());
        node -> left_type_ = Link_Type::Child;
    }

    if (source -> right_type_ == Link_Type::Child)
    {
        node -> right_ = copy_subtree(source -> right_, node.get(), node.get(), next);
        node -> right_type_ = Link_Type::Child;
    }

    return node.release();
}

template <typename Type_Val, typename Compare> 
AVL_Tree<Type_Val, Compare>::AVL_Tree(const AVL_Tree& other): AVL_Tree(other.comp_)
{
    root_ = copy_subtree(other.root_, nullptr, nullptr, nullptr);
}

template <typename Type_Val, typename Compare> 
AVL_Tree<Type_Val, Compare>& AVL_Tree<Type_Val, Compare>::operator=(const AVL_Tree& other) //O(M+N)
{
    if (this == &other)
    {
        return *this;
    }

    AVL_Tree copy(other);
    std::swap(root_, copy.root_);

    return *this;
}

template <typename Type_Val, typename Compare>
AVL_Tree<Type_Val, Compare>::AVL_Tree(AVL_Tree&& other)
    noexcept(std::is_nothrow_move_constructible_v<Compare>) : comp_(std::move(other.comp_))
{
    root_ = std::exchange(other.root_, nullptr);
}

template <typename Type_Val, typename Compare>
AVL_Tree<Type_Val, Compare>& AVL_Tree<Type_Val, Compare>::operator=(AVL_Tree&& other)
    noexcept(std::is_nothrow_swappable_v<Compare>)
{
    if (this == &other)
    {
        return *this;
    }

    using std::swap;
    swap(comp_, other.comp_);
    swap(root_, other.root_);

    return *this;
}

} //search_tools


#endif
