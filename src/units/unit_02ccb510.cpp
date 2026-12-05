#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ccb040(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ccb094(const unsigned char*) { return true; }

extern "C" void fn_02ccb09c(void*) {}

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" void fn_037d6a30(void*, int);

extern "C" void fn_02ccb124(void* object, s32 flags) {
    if (object != 0) {
        fn_037d6a30((char*)object + 0x18, 2);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_02ccb3a0(void* p) { return true; }

extern "C" bool fn_02ccb738(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02ccb77c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ccb788(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ccb794(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02ccb7a0(void* p) { return false; }

extern "C" bool fn_02ccb7a8(void* p) { return false; }

extern "C" bool fn_02ccb7b0(void* p) { return false; }

extern "C" bool fn_02ccb7b8(void* p) { return false; }

extern "C" bool fn_02ccb7c0(void* p) { return true; }

extern "C" void* fn_02ccb7cc(void*, void*) { return 0; }

extern "C" int fn_02ccb7d4(const void*) { return 0; }

extern "C" bool fn_02ccb7dc(void* p) { return true; }

extern "C" void* fn_02ccb7e4(const void*) { return 0; }

extern "C" bool fn_02ccb7ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ccb800(void*) {}

extern "C" void* fn_02ccb804(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ccb99c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fff4, data_10491094, data_101d716c, Pointer,
                            data_1048999c, data_104899a0, data_101d715c, Pointer, data_10487130,
                            data_10487158, data_101d713c, Token, data_10485ed4, data_10486d3c,
                            data_101d712c, Token, data_10485ed0, data_10486d38, data_101d711c);

extern "C" bool fn_02ccb9ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
