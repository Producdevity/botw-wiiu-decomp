#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032cc548(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032cc6fc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fde4, data_10492cf8, data_102a87b4, Pointer,
                            data_1048fde0, data_10492cf4, data_102a87a4, Pointer, data_10485ed4,
                            data_10486d3c, data_102a8774, Pointer, data_10485ed0, data_10486d38,
                            data_102a8764);

extern "C" bool fn_032cd088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_032cd4a4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_032cd4e8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_032cd52c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032cd538(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032cd544(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032cd550(void* p) { return false; }

extern "C" bool fn_032cd558(void* p) { return false; }

extern "C" bool fn_032cd560(void* p) { return true; }

extern "C" bool fn_032cd568(void* p) { return false; }

extern "C" bool fn_032cd570(void* p) { return false; }

extern "C" bool fn_032cd578(void* p) { return true; }

extern "C" void* fn_032cd584(void*, void*) { return 0; }

extern "C" int fn_032cd58c(const void*) { return 0; }

extern "C" bool fn_032cd594(void* p) { return true; }

extern "C" void* fn_032cd59c(const void*) { return 0; }

extern "C" bool fn_032cd5a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032cd5b8(void*) {}

extern "C" void* fn_032cd5bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_032cd5c4(void*, const void*) { return true; }
