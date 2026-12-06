extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03a4d518(void*);

extern "C" void fn_03a4d9f4(void*);

extern "C" int data_1030acb4;

namespace {
struct Pair {
    int first;
    int second;
};
struct Sub {
    unsigned char unknown_0[0x18];
    int* vtable;
};
struct PairSubListInitTarget {
    unsigned char flag;
    unsigned char unknown_1[3];
    Pair pair;
    int count;
    Sub sub;
    unsigned char unknown_2c[0x10];
};
} // namespace

extern "C" void* fn_0370b660(void* object) {
    void* sub;
    PairSubListInitTarget* self;
    void* pair;
    self = static_cast<PairSubListInitTarget*>(object);
    if (self != 0 || (self = static_cast<PairSubListInitTarget*>(fn_0308e578(0x3C))) != 0) {
        pair = &self->pair;
        self->flag = 0;
        if (pair != 0 || (pair = fn_0308e578(sizeof(Pair))) != 0) {
            ((Pair*)pair)->first = 0;
            ((Pair*)pair)->second = 0;
        }
        sub = &self->sub;
        self->count = 0;
        if (sub != 0 || (sub = fn_0308e578(sizeof(Sub))) != 0) {
            fn_03a4d9f4(sub);
            ((Sub*)sub)->vtable = &data_1030acb4;
        }
        fn_03a4d518((char*)self + 0x2C);
    }
    return self;
}

extern "C" void fn_0370bd64() {}

extern "C" void fn_0370bd68(void*, void*, void*) {}
