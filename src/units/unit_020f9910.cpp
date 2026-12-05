#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020f8990(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020f8b34(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020f9964(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f9970(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f997c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f9988(void* p) { return false; }

extern "C" bool fn_020f9990(void* p) { return false; }

extern "C" bool fn_020f9998(void* p) { return true; }

extern "C" bool fn_020f99a0(void* p) { return false; }

extern "C" bool fn_020f99a8(void* p) { return false; }

extern "C" bool fn_020f99b0(void* p) { return true; }

extern "C" void* fn_020f99bc(void*, void*) { return 0; }

extern "C" int fn_020f99c4(const void*) { return 0; }

extern "C" bool fn_020f99cc(void* p) { return true; }

extern "C" void* fn_020f99d4(const void*) { return 0; }

extern "C" bool fn_020f99dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f99f0(void*) {}

extern "C" void* fn_020f99f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f99fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104877fc, data_10487800, data_1001fac8, Token,
                            data_10485ed4, data_10486d3c, data_1001fab8, Token, data_10485ed0,
                            data_10486d38, data_1001faa8);

extern "C" bool fn_020f9a04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
