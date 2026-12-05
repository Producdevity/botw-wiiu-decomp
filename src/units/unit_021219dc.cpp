#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03261350(void*, const void*);

extern "C" unsigned char data_10027254[];

extern "C" void* fn_021216a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    fn_03261350(storage, arg);
    *(const void**)((char*)storage + 12) = data_10027254;
    return storage;
}

extern "C" bool fn_02121c04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02121c10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02121c1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02121c28(void*) { return false; }

extern "C" bool fn_02121c30(void*) { return false; }

extern "C" bool fn_02121c38(void* p) { return true; }

extern "C" bool fn_02121c40(void*, void*) { return true; }

extern "C" bool fn_02121c48(void* p) { return false; }

extern "C" bool fn_02121c50(void* p) { return false; }

extern "C" bool fn_02121c58(void*) { return true; }

extern "C" void fn_02121c60(void*) {}

extern "C" void* fn_02121c64(void*, void*) { return 0; }

extern "C" int fn_02121c6c(const void*) { return 0; }

extern "C" bool fn_02121c74(void*, void*, void*) { return true; }

extern "C" void* fn_02121c7c(const void*) { return 0; }

extern "C" bool fn_02121c84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02121c98(void*) {}

extern "C" void* fn_02121c9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02121ca4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487a88, data_10487a8c, data_10027204, Pointer,
                            data_104879f8, data_104879fc, data_100271f4, Pointer, data_10485ed4,
                            data_10486d3c, data_100271d4, Pointer, data_10485ed0, data_10486d38,
                            data_100271c4);

extern "C" bool fn_02121cac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
