#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021a4568(void*, const void*);

extern "C" unsigned char data_1003e380[];

extern "C" void* fn_021a50f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021a4568(storage, a);
    *(const void**)((char*)storage + 12) = data_1003e380;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_021a4620(void* object, unsigned flags);

extern "C" void fn_021a5160(void* object, unsigned flags) {
    teardown::destroy<fn_021a4620, 0, 0>(object, flags);
}

extern "C" bool fn_021a5b54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a5b60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a5b6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a5b78(void*) { return false; }

extern "C" bool fn_021a5b80(void*) { return false; }

extern "C" bool fn_021a5b88(void* p) { return true; }

extern "C" bool fn_021a5b90(void* p) { return false; }

extern "C" bool fn_021a5b98(void* p) { return false; }

extern "C" bool fn_021a5ba0(void*) { return true; }

extern "C" void fn_021a5ba8(void*) {}

extern "C" void* fn_021a5bac(void*, void*) { return 0; }

extern "C" int fn_021a5bb4(const void*) { return 0; }

extern "C" bool fn_021a5bbc(void*, void*, void*) { return true; }

extern "C" void* fn_021a5bc4(const void*) { return 0; }

extern "C" bool fn_021a5bcc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a5be0(void*) {}

extern "C" void* fn_021a5be4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a5bec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488394, data_10488398, data_1003e284, Pointer,
                            data_1048838c, data_10488390, data_1003e274, Pointer, data_10485ed4,
                            data_10486d3c, data_1003e264, Pointer, data_10485ed0, data_10486d38,
                            data_1003e254);

extern "C" bool fn_021a5c08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
