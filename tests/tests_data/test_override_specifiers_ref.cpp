struct Base {
    virtual void do_smth() const noexcept = 0;
};

struct DerivedNoBody : Base {
    virtual void do_smth() const noexcept override;
};

struct DerivedWithBody : Base {
    virtual void do_smth() const noexcept override {}
};
