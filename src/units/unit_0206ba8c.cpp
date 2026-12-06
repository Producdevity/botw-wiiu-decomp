#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1000b1cc;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_020f1fc4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0206b738(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020f1fc4(storage, a);
    *(const void**)((char*)storage + 12) = &data_1000b1cc;
    void* member = (char*)storage + 20;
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

extern "C" void fn_0206b7cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_0206b824(void*, void*);

extern "C" void fn_020f22bc(void*);

extern "C" void fn_03485f68(void*);

namespace {
struct LookupMemberOwner {
    char unknown_0[0x14];
    char member[1];
};
} // namespace

extern "C" void fn_0206b9f4(void* object) {
    fn_020f22bc(object);
    int found = fn_0206b824(object, static_cast<LookupMemberOwner*>(object)->member);
    if (found != 0) {
        fn_03485f68((void*)found);
    }
}

typedef int s32;

extern "C" void fn_020f2374(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1000b1b8;

extern "C" void fn_0206ba38(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_020f2374(object);
    pair.shared = &data_10263910;
    pair.data = &data_1000b1b8;
    fn_030e9aa8(object, (char*)object + 0x14, &pair.data);
}

extern "C" bool fn_0206bae0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0206baec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0206baf8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206bb04(void*) { return false; }

extern "C" bool fn_0206bb0c(void*) { return false; }

extern "C" bool fn_0206bb14(void*) { return true; }

extern "C" bool fn_0206bb1c(void*) { return false; }

extern "C" bool fn_0206bb24(void*) { return false; }

extern "C" bool fn_0206bb2c(void*) { return true; }

extern "C" void* fn_0206bb38(void*, void*) { return 0; }

extern "C" int fn_0206bb40(const void*) { return 0; }

extern "C" bool fn_0206bb48(void*) { return true; }

extern "C" void* fn_0206bb50(const void*) { return 0; }

extern "C" bool fn_0206bb58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0206bb6c(void*) {}

extern "C" void* fn_0206bb70(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206bb78(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486d88, data_10486d8c, data_1000b1a8, Pointer,
                            data_10486d80, data_10486d84, data_1000b198, Pointer, data_10485ed4,
                            data_10486d3c, data_1000b188, Pointer, data_10485ed0, data_10486d38,
                            data_1000b178);

extern "C" bool fn_0206bb80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
