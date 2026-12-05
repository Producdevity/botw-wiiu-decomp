#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf4b4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cf4ba0(const unsigned char*) { return false; }

extern "C" bool fn_02cf5ce0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02cf5d24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cf5d30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cf5d3c(void* p) { return false; }

extern "C" bool fn_02cf5d44(void* p) { return false; }

extern "C" bool fn_02cf5d4c(void* p) { return true; }

extern "C" bool fn_02cf5d54(void* p) { return true; }

extern "C" bool fn_02cf5d5c(void* p) { return false; }

extern "C" bool fn_02cf5d64(void* p) { return false; }

extern "C" bool fn_02cf5d6c(void* p) { return true; }

extern "C" void* fn_02cf5d78(void*, void*) { return 0; }

extern "C" int fn_02cf5d80(const void*) { return 0; }

extern "C" bool fn_02cf5d88(void* p) { return true; }

extern "C" void* fn_02cf5d90(const void*) { return 0; }

extern "C" bool fn_02cf5d98(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf5dac(void*) {}

extern "C" void* fn_02cf5db0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf60f8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900b4, data_10491158, data_101dcc90, Pointer,
                            data_1048999c, data_104899a0, data_101dcc80, Pointer, data_10487130,
                            data_10487158, data_101dcc50, Token, data_10485ed4, data_10486d3c,
                            data_101dcc40, Token, data_10485ed0, data_10486d38, data_101dcc30);

extern "C" bool fn_02cf6100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
