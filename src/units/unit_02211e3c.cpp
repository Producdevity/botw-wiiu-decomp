#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02227b90(void* object, unsigned flags);

extern "C" void fn_02211920(void* object, unsigned flags) {
    teardown::destroy<fn_02227b90, 0, 0>(object, flags);
}

extern "C" bool fn_02211e90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02211e9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02211ea8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02211eb4(void* p) { return false; }

extern "C" bool fn_02211ebc(void* p) { return false; }

extern "C" bool fn_02211ec4(void* p) { return true; }

extern "C" bool fn_02211ecc(void* p) { return false; }

extern "C" bool fn_02211ed4(void* p) { return false; }

extern "C" bool fn_02211edc(void* p) { return true; }

extern "C" void* fn_02211ee8(void*, void*) { return 0; }

extern "C" int fn_02211ef0(const void*) { return 0; }

extern "C" bool fn_02211ef8(void* p) { return true; }

extern "C" void* fn_02211f00(const void*) { return 0; }

extern "C" bool fn_02211f08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02211f1c(void*) {}

extern "C" void* fn_02211f20(const void*, unsigned int) { return 0; }

extern "C" bool fn_02211f28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488c00, data_10488c04, data_10055770, Pointer,
                            data_10488bf8, data_10488bfc, data_10055760, Pointer, data_10485ed4,
                            data_10486d3c, data_10055740, Pointer, data_10485ed0, data_10486d38,
                            data_10055730);

extern "C" bool fn_02211f30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
