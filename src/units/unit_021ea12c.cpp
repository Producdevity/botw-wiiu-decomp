#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021e9c40(void* p) { return true; }

extern "C" bool fn_021ea180(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021ea1c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ea1d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ea1dc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ea1e8(void* p) { return false; }

extern "C" bool fn_021ea1f0(void* p) { return false; }

extern "C" bool fn_021ea1f8(void* p) { return true; }

extern "C" bool fn_021ea200(void* p) { return false; }

extern "C" bool fn_021ea208(void* p) { return false; }

extern "C" bool fn_021ea210(void* p) { return true; }

extern "C" void* fn_021ea21c(void*, void*) { return 0; }

extern "C" int fn_021ea224(const void*) { return 0; }

extern "C" bool fn_021ea22c(void* p) { return true; }

extern "C" void* fn_021ea234(const void*) { return 0; }

extern "C" bool fn_021ea23c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ea250(void*) {}

extern "C" void* fn_021ea254(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ea3ec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048887c, data_10488880, data_1004ca9c, Token,
                            data_10485ed4, data_10486d3c, data_1004ca8c, Token, data_10485ed0,
                            data_10486d38, data_1004ca7c);

extern "C" bool fn_021ea3f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
