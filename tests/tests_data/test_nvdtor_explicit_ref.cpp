struct Base {
    virtual ~Base() = default;
};

struct Derived : Base {
    ~Derived() {}
};

struct Unrelated {
    ~Unrelated() {}
};
