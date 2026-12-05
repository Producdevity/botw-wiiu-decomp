#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf8c94(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cf8ce8(void* p) { return true; }

extern "C" bool fn_02cf97e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02cf9828(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<11>(owner, output, key);
}

extern "C" bool fn_02cf986c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cf9878(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cf9884(void* p) { return false; }

extern "C" bool fn_02cf988c(void* p) { return false; }

extern "C" bool fn_02cf9894(void* p) { return true; }

extern "C" bool fn_02cf989c(void* p) { return true; }

extern "C" bool fn_02cf98a4(void* p) { return false; }

extern "C" bool fn_02cf98ac(void* p) { return false; }

extern "C" bool fn_02cf98b4(void* p) { return true; }

extern "C" void* fn_02cf98c0(void*, void*) { return 0; }

extern "C" int fn_02cf98c8(const void*) { return 0; }

extern "C" bool fn_02cf98d0(void* p) { return true; }

extern "C" void* fn_02cf98d8(const void*) { return 0; }

extern "C" bool fn_02cf98e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf98f4(void*) {}

extern "C" void* fn_02cf98f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf9c20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900cc, data_10491170, data_101dd674, Pointer,
                            data_1048999c, data_104899a0, data_101dd664, Pointer, data_10487130,
                            data_10487158, data_101dd654, Token, data_10485ed4, data_10486d3c,
                            data_101dd644, Token, data_10485ed0, data_10486d38, data_101dd634);

extern "C" bool fn_02cf9c28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
