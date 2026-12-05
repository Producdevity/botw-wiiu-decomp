#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0219cae8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0219cc74(void* p) { return true; }

extern "C" bool fn_0219d638(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0219d644(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0219d650(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0219d65c(void* p) { return false; }

extern "C" bool fn_0219d664(void* p) { return false; }

extern "C" bool fn_0219d674(void* p) { return false; }

extern "C" bool fn_0219d67c(void* p) { return false; }

extern "C" bool fn_0219d684(void* p) { return true; }

extern "C" void* fn_0219d690(void*, void*) { return 0; }

extern "C" int fn_0219d698(const void*) { return 0; }

extern "C" bool fn_0219d6a0(void* p) { return true; }

extern "C" void* fn_0219d6a8(const void*) { return 0; }

extern "C" bool fn_0219d6b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0219d6c4(void*) {}

extern "C" void* fn_0219d6c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0219d884(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104882fc, data_10488300, data_1003c864, Token,
                            data_10485ed4, data_10486d3c, data_1003c854, Token, data_10485ed0,
                            data_10486d38, data_1003c844);

extern "C" bool fn_0219d88c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
