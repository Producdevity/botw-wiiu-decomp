#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020f9bd4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020fa760(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020fa76c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020fa778(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020fa784(void* p) { return false; }

extern "C" bool fn_020fa78c(void* p) { return false; }

extern "C" bool fn_020fa794(void* p) { return true; }

extern "C" bool fn_020fa79c(void* p) { return false; }

extern "C" bool fn_020fa7a4(void* p) { return false; }

extern "C" bool fn_020fa7ac(void* p) { return true; }

extern "C" void* fn_020fa7b8(void*, void*) { return 0; }

extern "C" int fn_020fa7c0(const void*) { return 0; }

extern "C" bool fn_020fa7c8(void* p) { return true; }

extern "C" void* fn_020fa7d0(const void*) { return 0; }

extern "C" bool fn_020fa7d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020fa7ec(void*) {}

extern "C" void* fn_020fa7f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020fa7f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487804, data_10487808, data_1001fd00, Token,
                            data_10485ed4, data_10486d3c, data_1001fcf0, Token, data_10485ed0,
                            data_10486d38, data_1001fce0);

extern "C" bool fn_020fa800(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
