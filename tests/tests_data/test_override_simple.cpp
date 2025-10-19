struct Base {
    virtual void do_smth() = 0;
};

struct DerivedNoBody : Base {
    virtual void do_smth();
};

struct DerivedWithBody : Base {
    virtual void do_smth() {}
};

struct NotRealted {
    virtual void do_smth();
};
