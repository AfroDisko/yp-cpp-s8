struct A {
    virtual ~A() = default;
};

struct B : A {
    virtual ~B() = default;
};

struct C : B {};

struct D : C {};
