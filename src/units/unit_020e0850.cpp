#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020dfebc(void*);

extern "C" void fn_020dff88(void*);

namespace {
struct FlagByteTarget {
    char unknown_0[0x5C];
    char flag_5c;
};
} // namespace

extern "C" int fn_020dffa8(void* self) {
    FlagByteTarget* object = static_cast<FlagByteTarget*>(self);
    fn_020dfebc(self);
    object->flag_5c = 1;
    fn_020dff88(self);
    return 1;
}

extern "C" bool fn_020e0a78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020e0a84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020e0a90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020e0a9c(void* p) { return false; }

extern "C" bool fn_020e0aa4(void* p) { return false; }

extern "C" bool fn_020e0aac(void* p) { return true; }

extern "C" bool fn_020e0abc(void* p) { return false; }

extern "C" bool fn_020e0ac4(void* p) { return false; }

extern "C" bool fn_020e0acc(void* p) { return true; }

extern "C" void* fn_020e0ad8(void*, void*) { return 0; }

extern "C" int fn_020e0ae0(const void*) { return 0; }

extern "C" bool fn_020e0ae8(void* p) { return true; }

extern "C" void* fn_020e0af0(const void*) { return 0; }

extern "C" bool fn_020e0af8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020e0b0c(void*) {}

extern "C" void* fn_020e0b10(const void*, unsigned int) { return 0; }

extern "C" bool fn_020e0b18(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487670, data_10487674, data_1001c4a8, Token,
                            data_10485ed4, data_10486d3c, data_1001c498, Token, data_10485ed0,
                            data_10486d38, data_1001c488);

extern "C" bool fn_020e0b20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
