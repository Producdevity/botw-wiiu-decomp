#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02312540(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02313b2c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02313b70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02313b7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02313b88(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02313b94(void* p) { return false; }

extern "C" bool fn_02313b9c(void* p) { return false; }

extern "C" bool fn_02313ba4(void* p) { return true; }

extern "C" bool fn_02313bac(void* p) { return false; }

extern "C" bool fn_02313bb4(void* p) { return false; }

extern "C" bool fn_02313bbc(void* p) { return true; }

extern "C" void* fn_02313bc8(void*, void*) { return 0; }

extern "C" int fn_02313bd0(const void*) { return 0; }

extern "C" bool fn_02313bd8(void* p) { return true; }

extern "C" void* fn_02313be0(const void*) { return 0; }

extern "C" bool fn_02313be8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02313bfc(void*) {}

extern "C" void* fn_02313c00(const void*, unsigned int) { return 0; }

extern "C" bool fn_02313d98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489cf4, data_10489cf0, data_10082df0, Pointer,
                            data_104881d4, data_104881d0, data_10082dc0, Pointer, data_10485ed4,
                            data_10486d3c, data_10082da0, Pointer, data_10485ed0, data_10486d38,
                            data_10082d90);

extern "C" bool fn_02313da0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
