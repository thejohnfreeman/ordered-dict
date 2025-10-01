#ifndef ORDERED_DICT_ORDERED_DICT_HPP
#define ORDERED_DICT_ORDERED_DICT_HPP

#include <ordered-dict/export.hpp>

#include <algorithm>
#include <cstddef> // size_t, ptrdiff_t
#include <initializer_list>
#include <utility> // pair
#include <vector>

namespace ordered_dict {

template <
    typename Key,
    typename Value,
    typename Compare = std::less<Key>,
    typename Container = std::vector<std::pair<Key, Value>>
>
class ordered_dict {
public:
    using key_type = Key;
    using mapped_type = Value;
    using value_type = std::pair<key_type const, mapped_type>;
    using key_compare = Compare;
    using container_type = Container;
    using size_type = typename container_type::size_type;
    using difference_type = typename container_type::difference_type;
    using iterator = typename container_type::iterator;
    using const_iterator = typename container_type::const_iterator;

private:
    struct entry_compare {
        Compare key_compare;
        constexpr bool operator() (value_type const& lhs, value_type const& rhs) const {
            return key_compare(lhs.first, rhs.first);
        }
    };

    container_type values_;
    entry_compare compare_;

public:
    constexpr explicit ordered_dict(key_compare&& comp = key_compare{})
      : compare_{std::move(comp)} {}
    constexpr explicit ordered_dict(
        std::initializer_list<typename container_type::value_type> values
    ) : values_(values) {}
    constexpr ordered_dict(ordered_dict const&) = default;
    constexpr ordered_dict(ordered_dict&&) noexcept = default;
    constexpr ordered_dict& operator= (ordered_dict const&) = default;
    constexpr ordered_dict& operator= (ordered_dict&&) = default;

    constexpr iterator begin() noexcept { return values_.begin(); }
    constexpr const_iterator begin() const noexcept { return values_.begin(); }
    constexpr const_iterator cbegin() const noexcept { return values_.begin(); }

    constexpr iterator end() noexcept { return values_.end(); }
    constexpr const_iterator end() const noexcept { return values_.end(); }
    constexpr const_iterator cend() const noexcept { return values_.end(); }

    constexpr bool empty() const noexcept { return values_.empty(); }
    constexpr size_type size() const noexcept { return values_.size(); }

    constexpr void clear() noexcept { return values_.clear(); }

    constexpr std::pair<iterator, bool> insert(value_type const& value) {
        return insert_(value);
    }

    constexpr std::pair<iterator, bool> insert(value_type&& value) {
        return insert_(std::move(value));
    }

    class inserter_t;

    constexpr inserter_t inserter() noexcept {
        return inserter_t(*this);
    }

    friend bool operator== (ordered_dict const& lhs, ordered_dict const& rhs) {
        if (lhs.size() != rhs.size()) return false;
        for (auto l = lhs.begin(), r = rhs.begin(); l != lhs.end(); ++l, ++r) {
            if (*l != *r) return false;
        }
        return true;
    }

    friend bool operator!= (ordered_dict const& lhs, ordered_dict const& rhs) {
        return !(lhs == rhs);
    }

private:
    template <typename Entry>
    constexpr std::pair<iterator, bool> insert_(Entry&& entry) {
        // `it` points to the first element that is _not_ before `entry`.
        // In other words, it points where `entry` should be placed.
        auto it = std::lower_bound(begin(), end(), entry, compare_);
        if (it != end() && !compare_(entry, *it)) {
            return {it, false};
        }
        auto index = it - begin();
        values_.push_back(std::forward<Entry>(entry));
        auto first = begin() + index;
        auto middle = end() - 1;
        std::rotate(first, middle, end());
        return {begin() + index, true};
    }

};

template <typename Key, typename Value, typename Compare>
auto make_ordered_dict(Compare&& comp) {
    return ordered_dict<Key, Value, Compare>(std::forward<Compare>(comp));
}

template <typename Key, typename Value, typename Compare, typename Container>
class ordered_dict<Key, Value, Compare, Container>::inserter_t {
private:
    ordered_dict& od_;
public:
    constexpr inserter_t(ordered_dict& od) noexcept : od_(od) {}
};

}

#endif
