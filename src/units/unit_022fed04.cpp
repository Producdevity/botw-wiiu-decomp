#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022fed58(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_022fed84(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022fedc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022fedd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022fede0(void* p) { return false; }

extern "C" bool fn_022fede8(void* p) { return false; }

extern "C" bool fn_022fedf0(void* p) { return true; }

extern "C" bool fn_022fedf8(void* p) { return false; }

extern "C" bool fn_022fee00(void* p) { return false; }

extern "C" bool fn_022fee08(void* p) { return true; }

extern "C" void* fn_022fee14(void*, void*) { return 0; }

extern "C" int fn_022fee1c(const void*) { return 0; }

extern "C" bool fn_022fee24(void* p) { return true; }

extern "C" void* fn_022fee2c(const void*) { return 0; }

extern "C" bool fn_022fee34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022fee48(void*) {}

extern "C" void* fn_022fee4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022fefe4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_104877e8, data_104877e4, data_1007d8d4, Pointer,
                               data_104877e0, data_104877dc, data_1007d8a4, Pointer, data_10485ecc,
                               data_10487120, data_1007d854);

extern "C" bool fn_022ff064(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_022ff120(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
