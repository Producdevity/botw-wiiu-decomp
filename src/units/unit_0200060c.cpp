#include "botw/runtime_type_chain.h"

extern "C" unsigned data_10498f38;

extern "C" float data_10498f3c;

extern "C" float data_10498f40;

extern "C" unsigned data_10498f44;

extern "C" const float data_10000054;

extern "C" const float data_10000058;

extern "C" void fn_0200060c() {
    data_10498f38 = 0;
    data_10498f3c = data_10000054;
    data_10498f40 = data_10000058;
    data_10498f44 = 0x8004efu;
}

struct Opaque_0200064c {
    const void* vtable;
    unsigned char unknown_04[232];
    const void* vtable_ec;
    const void* vtable_f0;
    unsigned char unknown_f4[1752];
    unsigned char handle[4];
};

extern "C" const unsigned char data_1000057c[];

extern "C" const unsigned char data_1000058c[];

extern "C" const unsigned char data_100005a4[];

extern "C" void fn_02af3f8c(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0200064c(Opaque_0200064c* self, unsigned flags) {
    if (self) {
        self->vtable = data_1000057c;
        self->vtable_f0 = data_1000058c;
        self->vtable_ec = data_100005a4;
        fn_0378da14(self->handle);
        fn_02af3f8c(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_020006cc(void*) { return true; }

extern "C" bool fn_02000708(void*) { return false; }

extern "C" const float data_1000005c;

extern "C" float fn_02000714(void* p) { return data_1000005c; }

extern "C" bool fn_02000720(void*) { return false; }

extern "C" bool fn_02000728(void*) { return false; }

extern "C" bool fn_02000738(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10485cc8, data_10485ccc, data_10000034, Pointer,
                            data_10485ce0, data_10485ce4, data_10000024, Pointer, data_10485cd8,
                            data_10485cdc, data_10000014, Pointer, data_10485cd0, data_10485cd4,
                            data_10000004);

extern "C" bool fn_020008e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
