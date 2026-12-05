#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023975fc(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_02397628(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02397634(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02397640(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239764c(void* p) { return false; }

extern "C" bool fn_02397654(void* p) { return false; }

extern "C" bool fn_0239765c(void* p) { return true; }

extern "C" bool fn_02397664(void* p) { return false; }

extern "C" bool fn_0239766c(void* p) { return false; }

extern "C" bool fn_02397674(void* p) { return true; }

extern "C" void* fn_02397680(void*, void*) { return 0; }

extern "C" int fn_02397688(const void*) { return 0; }

extern "C" bool fn_02397690(void* p) { return true; }

extern "C" void* fn_02397698(const void*) { return 0; }

extern "C" bool fn_023976a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023976b4(void*) {}

extern "C" void* fn_023976b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023976c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_104877e8, data_104877e4, data_100980b0, Pointer,
                               data_104877e0, data_104877dc, data_10098080, Pointer, data_10485ecc,
                               data_10487120, data_10097fb0);

extern "C" bool fn_02397740(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_023977fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
