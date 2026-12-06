#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0221d998(void*, unsigned);

extern "C" void fn_02443aa4(void*, int);

extern "C" void fn_0308e6d0(void*);

namespace {
struct SingleBlockOwner {
    char unknown_0[0x18];
    char block_18[1];
};
} // namespace

extern "C" void fn_0220e858(void* object, int flags) {
    if (object != 0) {
        fn_02443aa4(static_cast<SingleBlockOwner*>(object)->block_18, 2);
        fn_0221d998(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_104acae0;

extern "C" float data_104acae4;

extern "C" float data_104acae8;

extern "C" unsigned data_104acaec;

extern "C" const float data_10054c1c;

extern "C" const float data_10054c20;

extern "C" void fn_0220ea8c() {
    data_104acae0 = 0;
    data_104acae4 = data_10054c1c;
    data_104acae8 = data_10054c20;
    data_104acaec = 0x8004efu;
}

extern "C" bool fn_0220eacc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220ead8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220eae4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220eaf0(void* p) { return false; }

extern "C" bool fn_0220eaf8(void* p) { return false; }

extern "C" bool fn_0220eb00(void* p) { return true; }

extern "C" bool fn_0220eb08(void* p) { return false; }

extern "C" bool fn_0220eb10(void* p) { return false; }

extern "C" bool fn_0220eb18(void* p) { return true; }

extern "C" void* fn_0220eb24(void*, void*) { return 0; }

extern "C" int fn_0220eb2c(const void*) { return 0; }

extern "C" bool fn_0220eb34(void* p) { return true; }

extern "C" void* fn_0220eb3c(const void*) { return 0; }

extern "C" bool fn_0220eb44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220eb58(void*) {}

extern "C" void* fn_0220eb5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220eb64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488bb0, data_10488bb4, data_10054c0c, Pointer,
                            data_10487c80, data_10487c84, data_10054bfc, Pointer, data_10485ed4,
                            data_10486d3c, data_10054bec, Pointer, data_10485ed0, data_10486d38,
                            data_10054bdc);

extern "C" bool fn_0220eb6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
