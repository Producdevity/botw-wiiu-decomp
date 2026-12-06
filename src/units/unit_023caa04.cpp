#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100a245c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022da178(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023ca6d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022da178(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a245c;
    void* member = (char*)storage + 72;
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

extern "C" void fn_022da2c0(void* object, unsigned flags);

extern "C" void fn_023ca76c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022da2c0, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_022da958(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100a2438;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x48];
    unsigned char member_48[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_023ca9ac(void* object) {
    TypeRecord record;

    fn_022da958(object);
    record.base = &data_10263910;
    record.type = &data_100a2438;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_48, &record.type);
}

extern "C" bool fn_023cac2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023cac38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023cac44(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023cac50(void* p) { return false; }

extern "C" bool fn_023cac58(void* p) { return false; }

extern "C" bool fn_023cac60(void* p) { return true; }

extern "C" bool fn_023cac68(void* p) { return false; }

extern "C" bool fn_023cac70(void* p) { return false; }

extern "C" bool fn_023cac78(void* p) { return true; }

extern "C" void* fn_023cac84(void*, void*) { return 0; }

extern "C" int fn_023cac8c(const void*) { return 0; }

extern "C" bool fn_023cac94(void* p) { return true; }

extern "C" void* fn_023cac9c(const void*) { return 0; }

extern "C" bool fn_023caca4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023cacb8(void*) {}

extern "C" void* fn_023cacbc(const void*, unsigned int) { return 0; }

extern "C" bool fn_023cacc4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a72c, data_1048a730, data_100a23e8, Pointer,
                            data_104898fc, data_10489900, data_100a23d8, Pointer, data_10485ed4,
                            data_10486d3c, data_100a23c8, Pointer, data_10485ed0, data_10486d38,
                            data_100a23b8);

extern "C" bool fn_023caccc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
