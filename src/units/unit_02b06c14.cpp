namespace {
struct Inner {
    unsigned char unknown_0[0x5DC];
    unsigned char value;
};
struct Mid {
    unsigned char unknown_0[0x90];
    Inner* inner;
};
struct Owner {
    unsigned char unknown_0[0x39C];
    Mid* mid;
};
} // namespace

extern "C" unsigned char fn_02b052b4(void* object) {
    Owner* self = (Owner*)object;
    if (self == 0 || self->mid == 0 || self->mid->inner == 0) {
        return 0;
    }
    return self->mid->inner->value;
}

extern "C" bool fn_02b05388(void* p) { return true; }

extern "C" void fn_02b05390(void* object) {
    *(unsigned char*)((char*)object + 72) = 0;
    *(unsigned short*)object = 0;
}

namespace {
struct State {
    unsigned char unknown_0[2108];
    int value;
};
} // namespace

extern "C" void* fn_02af8fd8(void* context);

extern "C" int fn_02b059e8(void* context) {
    const State* state = static_cast<const State*>(fn_02af8fd8(context));
    int value = -1;
    if (state)
        value = state->value;
    return value;
}

extern "C" int fn_02b059e8(void* context);

extern "C" bool fn_02b05a1c(void* context) { return fn_02b059e8(context) >= 0; }

extern "C" int fn_02b05ab4(void* context);

extern "C" bool fn_02b05ae8(void* context) { return fn_02b05ab4(context) >= 0; }

extern "C" int fn_02b06404(void* context);

extern "C" bool fn_02b06438(void* context) { return fn_02b06404(context) >= 0; }

extern "C" int fn_02af9000();

extern "C" void fn_02b057c4(int);

extern "C" void fn_02b05e3c(int);

extern "C" void fn_02b061ec(int);

extern "C" void fn_02b064d0(int);

extern "C" void fn_02b06608(int);

extern "C" void fn_02b067a4(int);

extern "C" void fn_02b068b0(int);

extern "C" void fn_02b06934(int object) {
    if (fn_02af9000() == 0) {
        fn_02b057c4(object);
        fn_02b05e3c(object);
        fn_02b061ec(object);
        fn_02b064d0(object);
        fn_02b06608(object);
        fn_02b067a4(object);
        fn_02b068b0(object);
    }
}

extern "C" void fn_03195b04(void*);

extern "C" void fn_03197e04(void*, int);

extern "C" void fn_03197ee4(void*, int);

extern "C" void fn_03197fb8(void*, int);

extern "C" void fn_03198230(void*, int);

struct Opaque_Table_fn_02b06b7c {
    unsigned char unknown_0[780];
    void* (*acquire)(void*);
};
struct Opaque_Owner_fn_02b06b7c {
    unsigned char unknown_0[232];
    Opaque_Table_fn_02b06b7c* table;
};
struct Opaque_fn_02b06b7c {
    unsigned char unknown_0[4];
    Opaque_Owner_fn_02b06b7c* owner;
};
extern "C" void fn_02b06b7c(Opaque_fn_02b06b7c* object, int enable) {
    Opaque_Owner_fn_02b06b7c* owner = object->owner;
    void* found = owner->table->acquire(owner);
    void* middle = found;
    void* target = middle;
    if (target != 0) {
        if (enable)
            fn_03195b04(target);
        fn_03197e04(target, enable);
        fn_03197ee4(target, enable);
        fn_03197fb8(target, enable);
        fn_03198230(target, enable);
    }
}
