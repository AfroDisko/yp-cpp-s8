#include <vector>

struct SomeType {
    int a;
    double b;
};

void f() {
    std::vector<int> ints;
    std::vector<SomeType> types;

    for (int value : ints) {
    }

    for (const int value : ints) {
    }

    for (SomeType value : types) {
    }

    for (const SomeType& value : types) {
    }

    for (const SomeType& value : types) {
    }
}
