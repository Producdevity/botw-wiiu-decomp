#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020eba44(void*, unsigned);

extern "C" void fn_0244412c(void*, int);

extern "C" void fn_0308e6d0(void*);

namespace {
struct SingleBlockOwner {
    char unknown_0[0x4C];
    char block_4c[1];
};
} // namespace

extern "C" void fn_021dc818(void* object, int flags) {
    if (object != 0) {
        fn_0244412c(static_cast<SingleBlockOwner*>(object)->block_4c, 2);
        fn_020eba44(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_104aa3b4;

extern "C" float data_104aa3b8;

extern "C" float data_104aa3bc;

extern "C" unsigned data_104aa3c0;

extern "C" const float data_100492d8;

extern "C" const float data_100492dc;

extern "C" void fn_021dca18() {
    data_104aa3b4 = 0;
    data_104aa3b8 = data_100492d8;
    data_104aa3bc = data_100492dc;
    data_104aa3c0 = 0x8004efu;
}

extern "C" bool fn_021dca58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021dca64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021dca70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021dca7c(void* p) { return false; }

extern "C" bool fn_021dca84(void* p) { return false; }

extern "C" bool fn_021dca8c(void* p) { return true; }

extern "C" bool fn_021dca94(void* p) { return false; }

extern "C" bool fn_021dca9c(void* p) { return true; }

extern "C" void* fn_021dcaa8(void*, void*) { return 0; }

extern "C" int fn_021dcab0(const void*) { return 0; }

extern "C" bool fn_021dcab8(void* p) { return true; }

extern "C" void* fn_021dcac0(const void*) { return 0; }

extern "C" bool fn_021dcac8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021dcadc(void*) {}

extern "C" void* fn_021dcae0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021dcae8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488714, data_10488718, data_100492c8, Pointer,
                            data_10486f4c, data_10486f50, data_100492b8, Pointer, data_10485ed4,
                            data_10486d3c, data_100492a8, Pointer, data_10485ed0, data_10486d38,
                            data_10049298);

extern "C" bool fn_021dcaf0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
