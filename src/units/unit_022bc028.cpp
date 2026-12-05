#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022bc09c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022bc0e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022bc0ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022bc0f8(void* p) { return false; }

extern "C" bool fn_022bc100(void* p) { return false; }

extern "C" bool fn_022bc108(void* p) { return true; }

extern "C" bool fn_022bc110(void* p) { return true; }

extern "C" bool fn_022bc118(void* p) { return false; }

extern "C" bool fn_022bc120(void* p) { return false; }

extern "C" bool fn_022bc128(void* p) { return true; }

extern "C" void* fn_022bc134(void*, void*) { return 0; }

extern "C" int fn_022bc13c(const void*) { return 0; }

extern "C" bool fn_022bc144(void* p) { return true; }

extern "C" void* fn_022bc14c(const void*) { return 0; }

extern "C" bool fn_022bc154(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022bc168(void*) {}

extern "C" void* fn_022bc16c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022bc304(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104897e0, data_104897dc, data_10073cc4, Token,
                            data_10485ed4, data_10486d3c, data_10073c8c, Token, data_10485ed0,
                            data_10486d38, data_10073c7c);

extern "C" bool fn_022bc30c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
