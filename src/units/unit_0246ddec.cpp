#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0246daec(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0246db40(void* p) { return true; }

extern "C" bool fn_0246e02c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0246e070(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246e07c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246e088(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246e094(void* p) { return false; }

extern "C" bool fn_0246e09c(void* p) { return false; }

extern "C" bool fn_0246e0a4(void* p) { return true; }

extern "C" bool fn_0246e0ac(void* p) { return false; }

extern "C" bool fn_0246e0b4(void* p) { return true; }

extern "C" void* fn_0246e0c0(void*, void*) { return 0; }

extern "C" int fn_0246e0c8(const void*) { return 0; }

extern "C" bool fn_0246e0d0(void* p) { return true; }

extern "C" void* fn_0246e0d8(const void*) { return 0; }

extern "C" bool fn_0246e0e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246e0f4(void*) {}

extern "C" void* fn_0246e0f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246e290(void*, const void*) { return true; }

extern "C" void* fn_0246e298(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b058, data_1048b05c, data_100be3a4, Token,
                            data_10485ed4, data_10486d3c, data_100be364, Token, data_10485ed0,
                            data_10486d38, data_100be354);

extern "C" bool fn_0246e2a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
