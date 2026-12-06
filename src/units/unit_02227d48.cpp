#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02227b08(void* p) { return true; }

extern "C" void fn_02b7e148(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
struct TwoBlockOwner {
    char unknown_0[0x4];
    char block_4[0xC];
    char block_10[1];
};
} // namespace

extern "C" void fn_02227b90(void* object, unsigned int flags) {
    if (object != 0) {
        fn_02b7e148(static_cast<TwoBlockOwner*>(object)->block_10, 2U);
        fn_030eb73c(static_cast<TwoBlockOwner*>(object)->block_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" unsigned data_104ae124;

extern "C" float data_104ae128;

extern "C" float data_104ae12c;

extern "C" unsigned data_104ae130;

extern "C" const float data_1005b49c;

extern "C" const float data_1005b4a0;

extern "C" void fn_02227d48() {
    data_104ae124 = 0;
    data_104ae128 = data_1005b49c;
    data_104ae12c = data_1005b4a0;
    data_104ae130 = 0x8004efu;
}

extern "C" bool fn_02227d88(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02227d94(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02227da0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02227dac(void* p) { return false; }

extern "C" bool fn_02227db4(void* p) { return false; }

extern "C" bool fn_02227dbc(void* p) { return true; }

extern "C" bool fn_02227dc4(void* p) { return false; }

extern "C" bool fn_02227dcc(void* p) { return false; }

extern "C" bool fn_02227dd4(void* p) { return true; }

extern "C" void* fn_02227de0(void*, void*) { return 0; }

extern "C" int fn_02227de8(const void*) { return 0; }

extern "C" bool fn_02227df0(void* p) { return true; }

extern "C" void* fn_02227df8(const void*) { return 0; }

extern "C" bool fn_02227e00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02227e14(void*) {}

extern "C" void* fn_02227e18(const void*, unsigned int) { return 0; }

extern "C" bool fn_02227e20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488bf8, data_10488bfc, data_1005b47c, Token,
                            data_10485ed4, data_10486d3c, data_1005b46c, Token, data_10485ed0,
                            data_10486d38, data_1005b45c);

extern "C" bool fn_02227e28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
