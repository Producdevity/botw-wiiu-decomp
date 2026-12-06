#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0229c538(void* p) { return false; }

extern "C" void fn_02297c74(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void*, unsigned);

namespace {
struct SingleBlockOwner {
    char unknown_0[0x3C];
    char block_3c[1];
};
} // namespace

extern "C" void fn_0229c65c(void* object, int flags) {
    if (object != 0) {
        fn_030bb614(static_cast<SingleBlockOwner*>(object)->block_3c, 2U);
        fn_02297c74(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_104b2b80;

extern "C" float data_104b2b84;

extern "C" float data_104b2b88;

extern "C" unsigned data_104b2b8c;

extern "C" const float data_1006f4d0;

extern "C" const float data_1006f4d4;

extern "C" void fn_0229c800() {
    data_104b2b80 = 0;
    data_104b2b84 = data_1006f4d0;
    data_104b2b88 = data_1006f4d4;
    data_104b2b8c = 0x8004efu;
}

extern "C" bool fn_0229c840(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229c84c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229c858(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229c864(void* p) { return false; }

extern "C" bool fn_0229c86c(void* p) { return false; }

extern "C" bool fn_0229c874(void* p) { return true; }

extern "C" bool fn_0229c87c(void* p) { return false; }

extern "C" bool fn_0229c884(void* p) { return false; }

extern "C" bool fn_0229c88c(void* p) { return true; }

extern "C" void* fn_0229c898(void*, void*) { return 0; }

extern "C" int fn_0229c8a0(const void*) { return 0; }

extern "C" bool fn_0229c8a8(void* p) { return true; }

extern "C" void* fn_0229c8b0(const void*) { return 0; }

extern "C" bool fn_0229c8b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229c8cc(void*) {}

extern "C" void* fn_0229c8d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229c8d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0229c8e0, Token, data_1048958c, data_10489588,
                            data_1006f4b4, Token, data_104894f8, data_104894fc, data_1006f45c,
                            Pointer, data_104894f0, data_104894f4, data_1006f44c, Token,
                            data_104894e8, data_104894ec, data_1006f43c, Token, data_104894e0,
                            data_104894e4, data_1006f42c, Pointer, data_10485ed4, data_10486d3c,
                            data_1006f41c, Token, data_10485ed0, data_10486d38, data_1006f40c);

extern "C" bool fn_0229c8e0(const void*, const RuntimeTag* other) {
    return RuntimeType_0229c8e0::isDerivedFrom(other);
}
