#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020c2a28(void*, const void*);

extern "C" unsigned char data_100372a0[];

extern "C" void* fn_0217c510(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_020c2a28(storage, arg);
    *(const void**)((char*)storage + 12) = data_100372a0;
    return storage;
}

extern "C" void fn_020c2b00(void* object, unsigned flags);

extern "C" void fn_0217c574(void* object, unsigned flags) {
    teardown::destroy<fn_020c2b00, 0, 0>(object, flags);
}

extern "C" bool fn_0217cc70(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217cc7c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217cc88(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217cc94(void*) { return false; }

extern "C" bool fn_0217cc9c(void*) { return false; }

extern "C" bool fn_0217cca4(void* p) { return true; }

extern "C" bool fn_0217ccac(void* p) { return false; }

extern "C" bool fn_0217ccb4(void* p) { return false; }

extern "C" bool fn_0217ccbc(void*) { return true; }

extern "C" void fn_0217ccc4(void*) {}

extern "C" void* fn_0217ccc8(void*, void*) { return 0; }

extern "C" int fn_0217ccd0(const void*) { return 0; }

extern "C" bool fn_0217ccd8(void*, void*, void*) { return true; }

extern "C" void* fn_0217cce0(const void*) { return 0; }

extern "C" bool fn_0217cce8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217ccfc(void*) {}

extern "C" void* fn_0217cd00(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217cd08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488108, data_1048810c, data_10037228, Pointer,
                            data_104873dc, data_104873e0, data_10037218, Pointer, data_10485ed4,
                            data_10486d3c, data_10037208, Pointer, data_10485ed0, data_10486d38,
                            data_100371f8);

extern "C" bool fn_0217cd10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
