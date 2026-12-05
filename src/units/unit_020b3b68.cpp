#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020b275c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020b3650(void* p) { return true; }

extern "C" bool fn_020b3bbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020b3bc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020b3bd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020b3be0(void* p) { return false; }

extern "C" bool fn_020b3be8(void* p) { return false; }

extern "C" bool fn_020b3bf8(void* p) { return false; }

extern "C" bool fn_020b3c00(void* p) { return false; }

extern "C" bool fn_020b3c08(void* p) { return true; }

extern "C" void* fn_020b3c14(void*, void*) { return 0; }

extern "C" int fn_020b3c1c(const void*) { return 0; }

extern "C" bool fn_020b3c24(void* p) { return true; }

extern "C" void* fn_020b3c2c(const void*) { return 0; }

extern "C" bool fn_020b3c34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020b3c48(void*) {}

extern "C" void* fn_020b3c4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020b3e08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487274, data_10487278, data_10014ce4, Token,
                            data_10485ed4, data_10486d3c, data_10014cd4, Token, data_10485ed0,
                            data_10486d38, data_10014cc4);

extern "C" bool fn_020b3e10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
