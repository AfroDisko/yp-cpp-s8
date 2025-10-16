struct A {
    ~A() = default;
};

struct B : A {
    ~B() = default;
};

struct C : B {};

struct D : C {};
