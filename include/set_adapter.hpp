#ifndef SET_ADAPTER_
#define SET_ADAPTER_

#include <iterator>
#include <cstddef>
#include <functional>
#include <optional>
#include <set>
#include <utility> // IWYU pragma: keep  // std::move

namespace search_tools
{

template <typename Type_Val, typename Compare = std::less<Type_Val>>
class Set_Adapter : private std::set<Type_Val, Compare>
{
  private:
    using Base = std::set<Type_Val, Compare>;

  public:
    using key_type = Type_Val;

    Set_Adapter(Compare comp = Compare{}) : Base(std::move(comp))
    {
    }

    using Base::empty;
    using Base::size;

    // Insert a key
    void insert(Type_Val val);

    // Count keys in (l, r]
    [[nodiscard]] std::size_t range_count(const Type_Val& l, const Type_Val& r) const;

    // Return the i-th key in comparator order
    // Insertions preserve the reference while its element is alive.
    [[nodiscard]] std::optional<std::reference_wrapper<const Type_Val>> select(std::size_t i) const;

    // Count keys that precede x
    [[nodiscard]] std::size_t count_less(const Type_Val& x) const;
};

template <typename Type_Val, typename Compare>
void Set_Adapter<Type_Val, Compare>::insert(Type_Val val)
{
    Base::insert(std::move(val));
}

template <typename Type_Val, typename Compare>
[[nodiscard]] std::size_t Set_Adapter<Type_Val, Compare>::range_count(const Type_Val& l,
                                                                      const Type_Val& r) const
{
    const auto comp = Base::key_comp();
    if (!comp(l, r))
    {
        return 0;
    }

    return static_cast<std::size_t>(std::distance(Base::upper_bound(l), Base::upper_bound(r)));
}

template <typename Type_Val, typename Compare>
[[nodiscard]] std::optional<std::reference_wrapper<const Type_Val>>
Set_Adapter<Type_Val, Compare>::select(std::size_t i) const
{
    if (i == 0 || i > Base::size())
    {
        return std::nullopt;
    }

    return std::cref(
        *std::next(Base::cbegin(), static_cast<typename Base::difference_type>(i - 1)));
}

template <typename Type_Val, typename Compare>
[[nodiscard]] std::size_t Set_Adapter<Type_Val, Compare>::count_less(const Type_Val& x) const
{
    return static_cast<std::size_t>(std::distance(Base::cbegin(), Base::lower_bound(x)));
}

} // namespace search_tools

#endif
