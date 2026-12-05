#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02189010(void* object, unsigned flags);

extern "C" void fn_02189da4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02189010, 0, 0>(object, release_flags);
}

extern "C" bool fn_0218a4a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0218a4b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218a4c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218a4cc(void* p) { return false; }

extern "C" bool fn_0218a4d4(void* p) { return false; }

extern "C" bool fn_0218a4dc(void* p) { return true; }

extern "C" bool fn_0218a4e4(void* p) { return false; }

extern "C" bool fn_0218a4ec(void* p) { return false; }

extern "C" bool fn_0218a4f4(void* p) { return true; }

extern "C" void* fn_0218a500(void*, void*) { return 0; }

extern "C" int fn_0218a508(const void*) { return 0; }

extern "C" bool fn_0218a510(void* p) { return true; }

extern "C" void* fn_0218a518(const void*) { return 0; }

extern "C" bool fn_0218a520(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0218a534(void*) {}

extern "C" void* fn_0218a538(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218a540(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104881cc, data_104881c8, data_10039d24, Pointer,
                            data_104881b4, data_104881b0, data_10039d14, Pointer, data_10485ed4,
                            data_10486d3c, data_10039d04, Pointer, data_10485ed0, data_10486d38,
                            data_10039cf4);

extern "C" bool fn_0218a548(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
