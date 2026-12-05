#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024024e8(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024025b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02402760(void* p) { return true; }

extern "C" bool fn_02402c34(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02402c40(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02402c4c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02402c58(void* p) { return false; }

extern "C" bool fn_02402c60(void* p) { return false; }

extern "C" bool fn_02402c70(void* p) { return false; }

extern "C" bool fn_02402c78(void* p) { return false; }

extern "C" bool fn_02402c80(void* p) { return true; }

extern "C" void* fn_02402c8c(void*, void*) { return 0; }

extern "C" int fn_02402c94(const void*) { return 0; }

extern "C" bool fn_02402c9c(void* p) { return true; }

extern "C" void* fn_02402ca4(const void*) { return 0; }

extern "C" bool fn_02402cac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02402cc0(void*) {}

extern "C" void* fn_02402cc4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02402e80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a9c8, data_1048a9cc, data_100aa9c0, Token,
                            data_10485ed4, data_10486d3c, data_100aa9b0, Token, data_10485ed0,
                            data_10486d38, data_100aa9a0);

extern "C" bool fn_02402e88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
