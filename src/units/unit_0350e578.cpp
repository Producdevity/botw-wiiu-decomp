#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0350e5b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0350e5c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0350e5d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0350e5dc(void* p) { return false; }

extern "C" bool fn_0350e5e4(void* p) { return false; }

extern "C" bool fn_0350e5ec(void* p) { return true; }

extern "C" bool fn_0350e5f4(void* p) { return false; }

extern "C" bool fn_0350e5fc(void* p) { return false; }

extern "C" bool fn_0350e604(void* p) { return true; }

extern "C" void* fn_0350e610(void*, void*) { return 0; }

extern "C" int fn_0350e618(const void*) { return 0; }

extern "C" bool fn_0350e620(void* p) { return true; }

extern "C" void* fn_0350e628(const void*) { return 0; }

extern "C" bool fn_0350e630(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0350e644(void*) {}

extern "C" void* fn_0350e648(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350e800(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fe18, data_1049405c, data_102d3d80, Token,
                            data_10485ed4, data_10486d3c, data_102d3d70, Token, data_10485ed0,
                            data_10486d38, data_102d3d60);

extern "C" bool fn_0350e808(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
