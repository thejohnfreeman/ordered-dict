#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <ordered-dict/ordered-dict.hpp>

TEST_CASE("ordered_dict") {

    ordered_dict::ordered_dict<int, int> od;
    CHECK(od.size() == 0);
    CHECK(od.empty());

    {
        auto [it, inserted] = od.insert({1, 100});
        CHECK(inserted);
        CHECK(od.size() == 1);
        CHECK(!od.empty());
    }

    {
        auto [it, inserted] = od.insert({1, 101});
        CHECK(!inserted);
        CHECK(it->first == 1);
        CHECK(it->second == 100);
    }

    od.insert({2, 200});
    CHECK(od.size() == 2);

    {
        decltype(od) rhs;
        rhs.insert({2, 200});
        rhs.insert({1, 100});
        CHECK(od == rhs);
    }

    {
        decltype(od) rhs{
            {1, 100},
            {2, 200},
            {3, 300},
        };
        CHECK(od != rhs);
    }

    {
        using key_compare = std::greater<int>;
        auto rhs = ordered_dict::make_ordered_dict<int, int>(key_compare{});
        rhs.insert({1, 100});
        rhs.insert({2, 200});
        CHECK(rhs.begin()->first == 2);
    }
}
