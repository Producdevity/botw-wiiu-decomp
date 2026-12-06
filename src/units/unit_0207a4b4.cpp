#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_0362a47c(void*, int);

namespace {
struct TwoBlockOwner {
    char unknown_0[0x4];
    char block_4[0x20];
    char block_24[1];
};
} // namespace

extern "C" void fn_020791f8(void* object, int flags) {
    if (object != 0) {
        fn_0362a47c(static_cast<TwoBlockOwner*>(object)->block_24, 2);
        fn_030eb73c(static_cast<TwoBlockOwner*>(object)->block_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_0207a528(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207a534(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207a540(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207a54c(void*) { return false; }

extern "C" bool fn_0207a554(void*) { return false; }

extern "C" bool fn_0207a55c(void*) { return true; }

extern "C" bool fn_0207a564(void*) { return false; }

extern "C" bool fn_0207a56c(void*) { return false; }

extern "C" bool fn_0207a574(void*) { return true; }

extern "C" void* fn_0207a580(void*, void*) { return 0; }

extern "C" int fn_0207a588(const void*) { return 0; }

extern "C" bool fn_0207a590(void*) { return true; }

extern "C" void* fn_0207a598(const void*) { return 0; }

extern "C" bool fn_0207a5a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207a5b4(void*) {}

extern "C" void* fn_0207a5b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207a5c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486f18, data_10486f14, data_1000d81c, Token,
                            data_10485ed4, data_10486d3c, data_1000d80c, Token, data_10485ed0,
                            data_10486d38, data_1000d7fc);

extern "C" bool fn_0207a5c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
