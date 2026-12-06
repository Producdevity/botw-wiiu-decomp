#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0221d998(void*, unsigned);

extern "C" void fn_02443aa4(void*, int);

extern "C" void fn_0308e6d0(void*);

namespace {
struct SingleBlockOwner {
    char unknown_0[0x20];
    char block_20[1];
};
} // namespace

extern "C" void fn_02218ea4(void* object, int flags) {
    if (object != 0) {
        fn_02443aa4(static_cast<SingleBlockOwner*>(object)->block_20, 2);
        fn_0221d998(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_022192d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022192e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022192ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022192f8(void* p) { return false; }

extern "C" bool fn_02219300(void* p) { return false; }

extern "C" bool fn_02219308(void* p) { return true; }

extern "C" bool fn_02219310(void* p) { return false; }

extern "C" bool fn_02219318(void* p) { return false; }

extern "C" bool fn_02219320(void* p) { return true; }

extern "C" void* fn_0221932c(void*, void*) { return 0; }

extern "C" int fn_02219334(const void*) { return 0; }

extern "C" bool fn_0221933c(void* p) { return true; }

extern "C" void* fn_02219344(const void*) { return 0; }

extern "C" bool fn_0221934c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02219360(void*) {}

extern "C" void* fn_02219364(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221936c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488cd0, data_10488cd4, data_10057798, Pointer,
                            data_10487c80, data_10487c84, data_10057778, Pointer, data_10485ed4,
                            data_10486d3c, data_10057768, Pointer, data_10485ed0, data_10486d38,
                            data_10057758);

extern "C" bool fn_02219374(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
