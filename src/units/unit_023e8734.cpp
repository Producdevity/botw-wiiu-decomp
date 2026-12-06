#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100a6944;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023e8250(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022f88cc(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a6944;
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

extern "C" void fn_023e82e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_023e8340(void* p) { return true; }

extern "C" void fn_023e8348(void* context);

extern "C" void fn_022f90a4(void* context);

extern "C" void fn_023e8508(void* context) {
    __schedule_barrier();
    fn_023e8348(context);
    fn_022f90a4(context);
}

typedef int s32;

extern "C" void fn_022f9758(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100a6930;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x90];
    unsigned char member_90[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_023e8540(void* object) {
    TypeRecord record;

    fn_022f9758(object);
    record.base = &data_10263910;
    record.type = &data_100a6930;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_90, &record.type);
}

extern "C" bool fn_023e8788(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e8794(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023e87a0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e87ac(void* p) { return false; }

extern "C" bool fn_023e87b4(void* p) { return false; }

extern "C" bool fn_023e87bc(void* p) { return true; }

extern "C" bool fn_023e87c4(void* p) { return false; }

extern "C" bool fn_023e87cc(void* p) { return false; }

extern "C" bool fn_023e87d4(void* p) { return true; }

extern "C" void* fn_023e87e0(void*, void*) { return 0; }

extern "C" int fn_023e87e8(const void*) { return 0; }

extern "C" bool fn_023e87f0(void* p) { return true; }

extern "C" void* fn_023e87f8(const void*) { return 0; }

extern "C" bool fn_023e8800(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e8814(void*) {}

extern "C" void* fn_023e8818(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e8820(void*, const void*) { return true; }

extern "C" const float data_100a6940;

extern "C" float fn_023e8828(void* p) { return data_100a6940; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a834, data_1048a830, data_100a690c, Pointer,
                            data_10487160, data_1048715c, data_100a68fc, Pointer, data_10487130,
                            data_10487158, data_100a68ec, Token, data_10485ed4, data_10486d3c,
                            data_100a68dc, Token, data_10485ed0, data_10486d38, data_100a68cc);

extern "C" bool fn_023e8834(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
