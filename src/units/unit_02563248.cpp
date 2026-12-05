#include "botw/runtime_type_chain.h"

struct Opaque_02562d6c {
    unsigned char unknown_00[32];
    unsigned char handle[20];
    const void* vtable;
};
extern "C" const unsigned char data_100e07bc[];

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02562d6c(Opaque_02562d6c* object, unsigned flags) {
    if (object) {
        object->vtable = data_100e07bc;
        fn_0378da14(object->handle);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_025630d0(void*, void*) { return true; }

extern "C" unsigned data_104d0d7c;

extern "C" float data_104d0d80;

extern "C" float data_104d0d84;

extern "C" unsigned data_104d0d88;

extern "C" const float data_100e0694;

extern "C" const float data_100e0698;

extern "C" void fn_02563248() {
    data_104d0d7c = 0;
    data_104d0d80 = data_100e0694;
    data_104d0d84 = data_100e0698;
    data_104d0d88 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ba00, data_1048ba04, data_100e0678, Token,
                            data_10485ed8, data_10486e88, data_100e0668, Token, data_10485ed0,
                            data_10486d38, data_100e0658);

extern "C" bool fn_02563288(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
