#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_020f3fcc(void* p) { return (char*)p + 112; }

extern "C" int data_1001ee70;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02438ec0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_020f3fe4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(212);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02438ec0(storage, a);
    *(const void**)((char*)storage + 12) = &data_1001ee70;
    void* member = (char*)storage + 204;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_02438fcc(void* object, unsigned flags);

extern "C" void fn_020f4078(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02438fcc, 0, 0>(object, release_flags);
}

extern "C" void fn_020f4130(void*);

extern "C" void fn_0243971c(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_020f41d4(void* object) {
    fn_0243971c(object);
    fn_020f4130(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

typedef int s32;

extern "C" void fn_02439748(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1001ee60;

extern "C" void fn_020f422c(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_02439748(object);
    pair.shared = &data_10263910;
    pair.data = &data_1001ee60;
    fn_030e9aa8(object, (char*)object + 0xCC, &pair.data);
}

extern "C" bool fn_020f42d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f42e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f42ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f42f8(void* p) { return false; }

extern "C" bool fn_020f4300(void* p) { return false; }

extern "C" bool fn_020f4308(void* p) { return true; }

extern "C" bool fn_020f4310(void* p) { return false; }

extern "C" bool fn_020f4318(void* p) { return false; }

extern "C" bool fn_020f4320(void* p) { return true; }

extern "C" void* fn_020f432c(void*, void*) { return 0; }

extern "C" int fn_020f4334(const void*) { return 0; }

extern "C" bool fn_020f433c(void* p) { return true; }

extern "C" void* fn_020f4344(const void*) { return 0; }

extern "C" bool fn_020f434c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f4360(void*) {}

extern "C" void* fn_020f4364(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f436c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048778c, data_10487790, data_1001ee4c, Pointer,
                            data_10487784, data_10487788, data_1001ee3c, Pointer, data_10485ed4,
                            data_10486d3c, data_1001ee2c, Pointer, data_10485ed0, data_10486d38,
                            data_1001ee1c);

extern "C" bool fn_020f4374(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
