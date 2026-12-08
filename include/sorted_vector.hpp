#ifndef SORTED_VECTOR_
#define SORTED_VECTOR_

#include <algorithm>
#include <cstddef>
#include <functional>
#include <optional>
#include <utility> 
#include <vector>

namespace search_tools
{

template <typename Type_Val, typename Compare = std::less<Type_Val>>
class Sorted_Vector : private std::vector<Type_Val>
{
  private:
    using Base = std::vector<Type_Val>;
    [[no_unique_address]] Compare comp_;

  public:
    using key_type = Type_Val;

    Sorted_Vector(Compare comp = Compare{}) : comp_(std::move(comp))
    {
    }

    using Base::empty;
    using Base::size;

    // Insert a key, skipping duplicates
    void insert(Type_Val val);

    // Count keys in (l, r]
    [[nodiscard]] std::size_t range_count(const Type_Val& l, const Type_Val& r) const;

    // Return the key at 1-based position i, or std::nullopt if out of range
    // Insertion can invalidate this reference.
    [[nodiscard]] std::optional<std::reference_wrapper<const Type_Val>> select(std::size_t i) const;

    // Count keys that precede x in comparator order
    [[nodiscard]] std::size_t count_less(const Type_Val& x) const;
};

template <typename Type_Val, typename Compare>
void Sorted_Vector<Type_Val, Compare>::insert(Type_Val val)
{
    const auto it_insertion_point = std::lower_bound(Base::cbegin(), Base::cend(), val, comp_);

    if (it_insertion_point == Base::cend() || comp_(val, *it_insertion_point))
    {
        Base::insert(it_insertion_point, std::move(val));
    }
}

template <typename Type_Val, typename Compare>
std::size_t Sorted_Vector<Type_Val, Compare>::range_count(const Type_Val& l,
                                                          const Type_Val& r) const
{
    if (!comp_(l, r))
    {
        return 0;
    }

    const auto it_left = std::upper_bound(Base::cbegin(), Base::cend(), l, comp_);
    const auto it_right = std::upper_bound(Base::cbegin(), Base::cend(), r, comp_);
    return static_cast<std::size_t>(it_right - it_left);
}

template <typename Type_Val, typename Compare>
std::optional<std::reference_wrapper<const Type_Val>>
Sorted_Vector<Type_Val, Compare>::select(std::size_t i) const
{
    if (i == 0 || i > Base::size())
    {
        return std::nullopt;
    }
    return std::cref(Base::operator[](i - 1));
}

template <typename Type_Val, typename Compare>
std::size_t Sorted_Vector<Type_Val, Compare>::count_less(const Type_Val& x) const
{
    const auto it_position = std::lower_bound(Base::cbegin(), Base::cend(), x, comp_);
    return static_cast<std::size_t>(it_position - Base::cbegin());
}

} // namespace search_tools

#endif
