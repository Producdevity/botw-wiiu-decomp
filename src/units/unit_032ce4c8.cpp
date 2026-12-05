#include "botw/runtime_type_chain.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_032ce088() {}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fde0, data_10492cf4, data_102a89a0, Token,
                            data_10485ed4, data_10486d3c, data_102a8970, Token, data_10485ed0,
                            data_10486d38, data_102a8960);

extern "C" bool fn_032ce548(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_032ce86c(void* p) { return false; }

extern "C" bool fn_032ce874(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032ce880(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032ce88c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032ce898(void* p) { return false; }

extern "C" bool fn_032ce8a0(void* p) { return false; }

extern "C" bool fn_032ce8a8(void* p) { return true; }

extern "C" bool fn_032ce8b0(void* p) { return true; }

extern "C" bool fn_032ce8b8(void* p) { return false; }

extern "C" bool fn_032ce8c0(void* p) { return false; }

extern "C" bool fn_032ce8c8(void* p) { return true; }

extern "C" void* fn_032ce8d4(void*, void*) { return 0; }

extern "C" int fn_032ce8dc(const void*) { return 0; }

extern "C" bool fn_032ce8e4(void* p) { return true; }

extern "C" void* fn_032ce8ec(const void*) { return 0; }

extern "C" bool fn_032ce8f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032ce908(void*) {}

extern "C" void* fn_032ce90c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032ce914(void*, const void*) { return true; }
