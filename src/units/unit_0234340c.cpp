#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023431e4(void* p) { return false; }

extern "C" int data_1008a224;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0234245c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023431ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0234245c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1008a224;
    void* member = (char*)storage + 88;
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

extern "C" void fn_023424f4(void* object, unsigned flags);

extern "C" void fn_02343280(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023424f4, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02342dd0(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1008a210;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x58];
    unsigned char member_58[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_023432e4(void* object) {
    TypeRecord record;

    fn_02342dd0(object);
    record.base = &data_10263910;
    record.type = &data_1008a210;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_58, &record.type);
}

extern "C" unsigned data_104b9ba4;

extern "C" float data_104b9ba8;

extern "C" float data_104b9bac;

extern "C" unsigned data_104b9bb0;

extern "C" const float data_1008a21c;

extern "C" const float data_1008a220;

extern "C" void fn_0234340c() {
    data_104b9ba4 = 0;
    data_104b9ba8 = data_1008a21c;
    data_104b9bac = data_1008a220;
    data_104b9bb0 = 0x8004efu;
}

extern "C" bool fn_0234344c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02343458(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02343464(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02343470(void* p) { return false; }

extern "C" bool fn_02343478(void* p) { return false; }

extern "C" bool fn_02343480(void* p) { return true; }

extern "C" bool fn_02343488(void* p) { return false; }

extern "C" bool fn_02343490(void* p) { return false; }

extern "C" bool fn_02343498(void* p) { return true; }

extern "C" void* fn_023434a4(void*, void*) { return 0; }

extern "C" int fn_023434ac(const void*) { return 0; }

extern "C" bool fn_023434b4(void* p) { return true; }

extern "C" void* fn_023434bc(const void*) { return 0; }

extern "C" bool fn_023434c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023434d8(void*) {}

extern "C" void* fn_023434dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_023434e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489f6c, data_10489f70, data_1008a200, Pointer,
                            data_10489f5c, data_10489f60, data_1008a1f0, Pointer, data_10487c80,
                            data_10487c84, data_1008a1e0, Token, data_10485ed4, data_10486d3c,
                            data_1008a1d0, Token, data_10485ed0, data_10486d38, data_1008a1c0);

extern "C" bool fn_023434ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
