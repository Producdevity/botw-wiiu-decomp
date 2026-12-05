#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0218a854(void* p) { return true; }

extern "C" bool fn_0218b8c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0218b90c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0218b918(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218b924(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218b930(void* p) { return false; }

extern "C" bool fn_0218b938(void* p) { return false; }

extern "C" bool fn_0218b940(void* p) { return true; }

extern "C" bool fn_0218b948(void* p) { return false; }

extern "C" bool fn_0218b950(void* p) { return false; }

extern "C" bool fn_0218b958(void* p) { return true; }

extern "C" void* fn_0218b964(void*, void*) { return 0; }

extern "C" int fn_0218b96c(const void*) { return 0; }

extern "C" bool fn_0218b974(void* p) { return true; }

extern "C" void* fn_0218b97c(const void*) { return 0; }

extern "C" bool fn_0218b984(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0218b998(void*) {}

extern "C" void* fn_0218b99c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218bb34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104881dc, data_104881d8, data_10039f1c, Pointer,
                            data_104881d4, data_104881d0, data_10039ee4, Pointer, data_10485ed4,
                            data_10486d3c, data_10039ed4, Pointer, data_10485ed0, data_10486d38,
                            data_10039ec4);

extern "C" bool fn_0218bb3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
