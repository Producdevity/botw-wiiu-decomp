#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03261350(void*, const void*);

extern "C" unsigned char data_100275c4[];

extern "C" void* fn_02122560(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(140);
        if (!storage)
            return storage;
    }
    fn_03261350(storage, arg);
    *(const void**)((char*)storage + 12) = data_100275c4;
    return storage;
}

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_03261828(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_021225fc(void* object) {
    fn_03261828(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_02122b44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02122b50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02122b5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02122b68(void*) { return false; }

extern "C" bool fn_02122b70(void*) { return false; }

extern "C" bool fn_02122b78(void* p) { return true; }

extern "C" bool fn_02122b80(void*, void*) { return true; }

extern "C" bool fn_02122b88(void* p) { return false; }

extern "C" bool fn_02122b90(void* p) { return false; }

extern "C" bool fn_02122b98(void*) { return true; }

extern "C" void fn_02122ba0(void*) {}

extern "C" void* fn_02122ba4(void*, void*) { return 0; }

extern "C" int fn_02122bac(const void*) { return 0; }

extern "C" bool fn_02122bb4(void*, void*, void*) { return true; }

extern "C" void* fn_02122bbc(const void*) { return 0; }

extern "C" bool fn_02122bc4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02122bd8(void*) {}

extern "C" void* fn_02122bdc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02122be4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487a98, data_10487a9c, data_10027574, Pointer,
                            data_104879f8, data_104879fc, data_10027564, Pointer, data_10485ed4,
                            data_10486d3c, data_10027544, Pointer, data_10485ed0, data_10486d38,
                            data_10027534);

extern "C" bool fn_02122bec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
