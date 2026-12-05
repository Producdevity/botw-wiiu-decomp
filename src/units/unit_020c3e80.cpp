#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02281d44(void*, const void*);

extern "C" unsigned char data_10017530[];

extern "C" void* fn_020c3ca4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02281d44(storage, a);
    *(const void**)((char*)storage + 12) = data_10017530;
    *(unsigned*)((char*)storage + 104) = 0;
    return storage;
}

extern "C" void fn_02281e58(void* object, unsigned flags);

extern "C" void fn_020c3d10(void* object, unsigned flags) {
    teardown::destroy<fn_02281e58, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_022832e8(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10017518;

extern "C" void fn_020c3df8(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_022832e8(object);
    pair.shared = &data_10263910;
    pair.data = &data_10017518;
    fn_030e9be0(object, (char*)object + 0x68, &pair.data);
}

extern "C" bool fn_020c3ed4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c3ee0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c3eec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c3ef8(void*) { return false; }

extern "C" bool fn_020c3f00(void*) { return false; }

extern "C" bool fn_020c3f08(void* p) { return true; }

extern "C" bool fn_020c3f10(void* p) { return false; }

extern "C" bool fn_020c3f18(void* p) { return false; }

extern "C" bool fn_020c3f20(void*) { return true; }

extern "C" void fn_020c3f28(void*) {}

extern "C" void* fn_020c3f2c(void*, void*) { return 0; }

extern "C" int fn_020c3f34(const void*) { return 0; }

extern "C" bool fn_020c3f3c(void*, void*, void*) { return true; }

extern "C" void* fn_020c3f44(const void*) { return 0; }

extern "C" bool fn_020c3f4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c3f60(void*) {}

extern "C" void* fn_020c3f64(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c3f6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487480, data_10487484, data_10017508, Pointer,
                            data_10487478, data_1048747c, data_100174f8, Pointer, data_10485ed4,
                            data_10486d3c, data_100174e8, Pointer, data_10485ed0, data_10486d38,
                            data_100174d8);

extern "C" bool fn_020c3f78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
