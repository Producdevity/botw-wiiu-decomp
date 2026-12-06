#include "botw/ranged_handle.h"

extern "C" const unsigned char data_101a8770[];

extern "C" void fn_0308e6d0(void*);

struct Opaque_02ae06f4_60 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_02ae06f4 {
    unsigned char unknown_0[16];
    const void* vtable_10;
    unsigned char unknown_14[36];
    RangedHandle handle_38;
    unsigned char unknown_54[12];
    Opaque_02ae06f4_60 member_60;
};

extern "C" void fn_02ae06f4(Opaque_02ae06f4* self, unsigned flags) {
    if (self) {
        self->vtable_10 = data_101a8770;
        if (&self->member_60) {
            self->member_60.release();
        }
        self->handle_38.release();
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

namespace {
struct State {
    unsigned char unknown_0[1644];
    int value;
};
} // namespace

extern "C" void* fn_02af8fd8(void* context);

extern "C" int fn_02ae0b88(void* context) {
    const State* state = static_cast<const State*>(fn_02af8fd8(context));
    int value = 0;
    if (state)
        value = state->value;
    return value;
}

extern "C" void fn_02ae2808(int);

extern "C" void fn_02ae2898(int value) { fn_02ae2808(value); }

extern "C" void fn_03195b04(void*);

extern "C" void fn_03197e04(void*, int);

extern "C" void fn_03197ee4(void*, int);

extern "C" void fn_03197fb8(void*, int);

extern "C" void fn_03198230(void*, int);

struct Opaque_Table_fn_02ae3624 {
    unsigned char unknown_0[780];
    void* (*acquire)(void*);
};
struct Opaque_Owner_fn_02ae3624 {
    unsigned char unknown_0[232];
    Opaque_Table_fn_02ae3624* table;
};
struct Opaque_fn_02ae3624 {
    unsigned char unknown_0[4];
    Opaque_Owner_fn_02ae3624* owner;
};
extern "C" void fn_02ae3624(Opaque_fn_02ae3624* object, int enable) {
    Opaque_Owner_fn_02ae3624* owner = object->owner;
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

extern "C" void* fn_02af8fd8(void*);

namespace {
struct FlagBitsOwner {
    char unknown_0[0xD8];
    unsigned char flags_d8;
};

struct Target {
    char unknown_0[0x7DC];
    unsigned char value_7dc;
};
} // namespace

extern "C" unsigned char fn_02ae371c(void* object) {
    Target* target;
    int invalid = ((static_cast<FlagBitsOwner*>(object)->flags_d8 >> 3) & 1) ||
                  ((target = static_cast<Target*>(fn_02af8fd8(object))) == 0);
    if (invalid) {
        return 0;
    }
    return target->value_7dc;
}

struct Opaque_02ae48b0_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};
struct Opaque_02ae48b0 {
    unsigned char unknown_00[96];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_7d[3];
    Opaque_02ae48b0_vtable* vtable;
};
extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02ae3768(void* object);

static inline void release_02ae48b0(Opaque_02ae48b0* self) {
    if (self->flag)
        fn_02ae3768(self);
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
}

extern "C" void fn_02ae48b0(void* object) {
    release_02ae48b0(static_cast<Opaque_02ae48b0*>(object));
}

extern "C" void fn_02ae3af0(void*);

extern "C" void fn_02ae44ac(void*);

extern "C" void fn_02ae47a4(void*);

extern "C" void fn_02ae48b0(void*);

extern "C" void fn_02ae4e10(void* object) {
    fn_02ae3af0(object);
    fn_02ae44ac(object);
    fn_02ae47a4(object);
    fn_02ae48b0(object);
}
