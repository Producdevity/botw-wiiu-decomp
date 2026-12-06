#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0229ade4(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030bb614(void*, unsigned);

namespace {
struct SingleBlockOwner {
    char unknown_0[0x64];
    char block_64[1];
};
} // namespace

extern "C" void fn_02299a44(void* object, int flags) {
    if (object != 0) {
        fn_030bb614(static_cast<SingleBlockOwner*>(object)->block_64, 2U);
        fn_0229ade4(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_104b29ec;

extern "C" float data_104b29f0;

extern "C" float data_104b29f4;

extern "C" unsigned data_104b29f8;

extern "C" const float data_1006e7a8;

extern "C" const float data_1006e7ac;

extern "C" void fn_02299b48() {
    data_104b29ec = 0;
    data_104b29f0 = data_1006e7a8;
    data_104b29f4 = data_1006e7ac;
    data_104b29f8 = 0x8004efu;
}

extern "C" bool fn_02299b88(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02299b94(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02299ba0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02299bac(void* p) { return false; }

extern "C" bool fn_02299bb4(void* p) { return false; }

extern "C" bool fn_02299bbc(void* p) { return true; }

extern "C" bool fn_02299bc4(void* p) { return false; }

extern "C" bool fn_02299bcc(void* p) { return false; }

extern "C" bool fn_02299bd4(void* p) { return true; }

extern "C" void* fn_02299be0(void*, void*) { return 0; }

extern "C" int fn_02299be8(const void*) { return 0; }

extern "C" bool fn_02299bf0(void* p) { return true; }

extern "C" void* fn_02299bf8(const void*) { return 0; }

extern "C" bool fn_02299c00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02299c14(void*) {}

extern "C" void* fn_02299c18(const void*, unsigned int) { return 0; }

extern "C" bool fn_02299c20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_10489550, data_10489554, data_1006e798, Token,
                            data_10489528, data_1048952c, data_1006e758, Token, data_104894f8,
                            data_104894fc, data_1006e730, Token, data_104894f0, data_104894f4,
                            data_1006e720, Token, data_104894e8, data_104894ec, data_1006e710,
                            Token, data_104894e0, data_104894e4, data_1006e700, Pointer,
                            data_10485ed4, data_10486d3c, data_1006e6f0, Token, data_10485ed0,
                            data_10486d38, data_1006e6e0);

extern "C" bool fn_02299c28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
