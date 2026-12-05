#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0243a618(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0243a65c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0243a668(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0243a674(void* p) { return false; }

extern "C" bool fn_0243a67c(void* p) { return false; }

extern "C" bool fn_0243a684(void* p) { return true; }

extern "C" bool fn_0243a68c(void* p) { return false; }

extern "C" bool fn_0243a694(void* p) { return false; }

extern "C" bool fn_0243a69c(void* p) { return true; }

extern "C" void* fn_0243a6a8(void*, void*) { return 0; }

extern "C" int fn_0243a6b0(const void*) { return 0; }

extern "C" bool fn_0243a6b8(void* p) { return true; }

extern "C" void* fn_0243a6c0(const void*) { return 0; }

extern "C" bool fn_0243a6c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0243a6dc(void*) {}

extern "C" void* fn_0243a6e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0243a878(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN8(Chain, Token, data_1048ad60, data_1048ad5c, data_100b4f84, Token,
                            data_1048a98c, data_1048a988, data_100b4f74, Token, data_104877bc,
                            data_104877c0, data_100b4f64, Token, data_1048739c, data_104873a0,
                            data_100b4f54, Token, data_10487388, data_10487384, data_100b4f44,
                            Token, data_10487130, data_10487158, data_100b4f34, Pointer,
                            data_10485ed4, data_10486d3c, data_100b4f24, Token, data_10485ed0,
                            data_10486d38, data_100b4f14);

extern "C" bool fn_0243a8d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
