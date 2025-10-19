#include <vector>

struct SomeType {
    int a;
    double b;
};

void f() {
    std::vector<int> ints;
    std::vector<SomeType> types;

    for (auto value : ints) {
    }

    for (const auto& value : ints) {
    }

    for (auto value : types) {
    }

    for (const auto& value : types) {
    }
}
