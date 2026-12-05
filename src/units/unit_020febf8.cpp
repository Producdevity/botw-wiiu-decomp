#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020fec4c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020fec90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020fec9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020feca8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020fecb4(void* p) { return false; }

extern "C" bool fn_020fecbc(void* p) { return false; }

extern "C" bool fn_020fecc4(void* p) { return true; }

extern "C" bool fn_020feccc(void* p) { return false; }

extern "C" bool fn_020fecd4(void* p) { return false; }

extern "C" bool fn_020fecdc(void* p) { return true; }

extern "C" void* fn_020fece8(void*, void*) { return 0; }

extern "C" int fn_020fecf0(const void*) { return 0; }

extern "C" bool fn_020fecf8(void* p) { return true; }

extern "C" void* fn_020fed00(const void*) { return 0; }

extern "C" bool fn_020fed08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020fed1c(void*) {}

extern "C" void* fn_020fed20(const void*, unsigned int) { return 0; }

extern "C" bool fn_020feeb8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487838, data_10487834, data_100209d8, Pointer,
                            data_104875b8, data_104875bc, data_100209c8, Pointer, data_10485ed4,
                            data_10486d3c, data_100209b8, Pointer, data_10485ed0, data_10486d38,
                            data_100209a8);

extern "C" bool fn_020feec0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
