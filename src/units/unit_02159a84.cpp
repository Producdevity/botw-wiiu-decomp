#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02226e7c(void* object, unsigned flags);

extern "C" void fn_02159508(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02226e7c, 0, 0>(object, release_flags);
}

extern "C" bool fn_02159cac(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02159cf0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02159cfc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02159d08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02159d14(void* p) { return false; }

extern "C" bool fn_02159d1c(void* p) { return false; }

extern "C" bool fn_02159d24(void* p) { return true; }

extern "C" bool fn_02159d2c(void* p) { return false; }

extern "C" bool fn_02159d34(void* p) { return false; }

extern "C" bool fn_02159d3c(void* p) { return true; }

extern "C" void* fn_02159d48(void*, void*) { return 0; }

extern "C" int fn_02159d50(const void*) { return 0; }

extern "C" bool fn_02159d58(void* p) { return true; }

extern "C" void* fn_02159d60(const void*) { return 0; }

extern "C" bool fn_02159d68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02159d7c(void*) {}

extern "C" void* fn_02159d80(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215a0c8(void*, const void*) { return true; }

extern "C" bool fn_0215a0d0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487e60, data_10487e64, data_1003094c, Pointer,
                            data_10487e58, data_10487e5c, data_1003093c, Pointer, data_10485ed4,
                            data_10486d3c, data_1003092c, Pointer, data_10485ed0, data_10486d38,
                            data_1003091c);

extern "C" bool fn_0215a0dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
