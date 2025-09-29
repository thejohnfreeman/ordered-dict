#include <cstdio>

#include <ordered-dict/ordered-dict.hpp>

int main(int argc, const char** argv) {
    [[maybe_unused]] ordered_dict::ordered_dict<int, char const*> od{};
    auto inserter = od.inserter();
    return 0;
}
