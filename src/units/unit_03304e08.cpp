#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_102ad688[];

extern "C" const unsigned char data_102ad698[];

extern "C" const unsigned char data_102ad6b0[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_03796418(void* object, unsigned flags);

struct Opaque_03304728 {
    const void* vtable_0;
    unsigned char unknown_4[232];
    const void* vtable_ec;
    const void* vtable_f0;
    unsigned char unknown_f4[1096];
    unsigned char handle_53c[4];
    unsigned char unknown_540[8];
    unsigned char handle_548[4];
};

extern "C" void fn_03304728(Opaque_03304728* self, unsigned flags) {
    if (self) {
        self->vtable_0 = data_102ad688;
        self->vtable_f0 = data_102ad698;
        self->vtable_ec = data_102ad6b0;
        fn_0378da14(self->handle_548);
        fn_0378da14(self->handle_53c);
        fn_03796418(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" unsigned data_1054dd5c;

extern "C" float data_1054dd60;

extern "C" float data_1054dd64;

extern "C" unsigned data_1054dd68;

extern "C" const float data_102ad1e0;

extern "C" const float data_102ad1e4;

extern "C" void fn_03304e08() {
    data_1054dd5c = 0;
    data_1054dd60 = data_102ad1e0;
    data_1054dd64 = data_102ad1e4;
    data_1054dd68 = 0x8004efu;
}

extern "C" bool fn_03304e48(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486894, data_10486890, data_102ad1bc, Token,
                            data_10485cd8, data_10485cdc, data_102ad1ac, Token, data_10485cd0,
                            data_10485cd4, data_102ad19c);

extern "C" bool fn_03304e78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_03304f34(void* p) { return true; }

extern "C" bool fn_03304f50(void* p) { return false; }

extern "C" const float data_102ad1cc;

extern "C" float fn_03304f94(void* p) { return data_102ad1cc; }
