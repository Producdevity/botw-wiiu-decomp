#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03509308(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03509830(void* p) { return true; }

extern "C" bool fn_03509b5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03509b68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03509b74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03509b80(void* p) { return false; }

extern "C" bool fn_03509b88(void* p) { return false; }

extern "C" bool fn_03509b98(void* p) { return false; }

extern "C" bool fn_03509ba0(void* p) { return false; }

extern "C" bool fn_03509ba8(void* p) { return true; }

extern "C" void* fn_03509bb4(void*, void*) { return 0; }

extern "C" int fn_03509bbc(const void*) { return 0; }

extern "C" bool fn_03509bc4(void* p) { return true; }

extern "C" void* fn_03509bcc(const void*) { return 0; }

extern "C" bool fn_03509bd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03509be8(void*) {}

extern "C" void* fn_03509bec(const void*, unsigned int) { return 0; }

extern "C" bool fn_03509da8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104900fc, data_1049408c, data_102d3084, Token,
                            data_10485ed4, data_10486d3c, data_102d3074, Token, data_10485ed0,
                            data_10486d38, data_102d3064);

extern "C" bool fn_03509db0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
