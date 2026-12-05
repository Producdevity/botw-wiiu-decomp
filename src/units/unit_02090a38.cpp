#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10011968;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02090884(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022f88cc(storage, a);
    *(const void**)((char*)storage + 12) = &data_10011968;
    void* member = (char*)storage + 144;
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02090918(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02090974(void* p) { return true; }

typedef int s32;

extern "C" void fn_022f9758(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10011954;

extern "C" void fn_020909e4(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_022f9758(object);
    pair.shared = &data_10263910;
    pair.data = &data_10011954;
    fn_030e9aa8(object, (char*)object + 0x90, &pair.data);
}

extern "C" unsigned data_1049c9f0;

extern "C" float data_1049c9f4;

extern "C" float data_1049c9f8;

extern "C" unsigned data_1049c9fc;

extern "C" const float data_1001195c;

extern "C" const float data_10011960;

extern "C" void fn_02090a38() {
    data_1049c9f0 = 0;
    data_1049c9f4 = data_1001195c;
    data_1049c9f8 = data_10011960;
    data_1049c9fc = 0x8004efu;
}

extern "C" bool fn_02090a78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02090a84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02090a90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02090a9c(void* p) { return false; }

extern "C" bool fn_02090aa4(void* p) { return false; }

extern "C" bool fn_02090aac(void* p) { return true; }

extern "C" bool fn_02090ab4(void* p) { return false; }

extern "C" bool fn_02090abc(void* p) { return false; }

extern "C" bool fn_02090ac4(void* p) { return true; }

extern "C" void* fn_02090ad0(void*, void*) { return 0; }

extern "C" int fn_02090ad8(const void*) { return 0; }

extern "C" bool fn_02090ae0(void* p) { return true; }

extern "C" void* fn_02090ae8(const void*) { return 0; }

extern "C" bool fn_02090af0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02090b04(void*) {}

extern "C" void* fn_02090b08(const void*, unsigned int) { return 0; }

extern "C" bool fn_02090b10(void*, const void*) { return true; }

extern "C" const float data_10011964;

extern "C" float fn_02090b18(void* p) { return data_10011964; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048716c, data_10487170, data_10011940, Pointer,
                            data_10487160, data_1048715c, data_10011930, Pointer, data_10487130,
                            data_10487158, data_10011920, Token, data_10485ed4, data_10486d3c,
                            data_10011910, Token, data_10485ed0, data_10486d38, data_10011900);

extern "C" bool fn_02090b24(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
