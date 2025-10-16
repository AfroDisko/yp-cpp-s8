struct Base {
    virtual void do_smth() = 0;
};

struct DerivedNoBody : Base {
    virtual void do_smth() override;
};

struct DerivedWithBody : Base {
    virtual void do_smth() override {}
};

struct NotRealted {
    virtual void do_smth();
};
