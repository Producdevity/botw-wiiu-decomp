#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_100a22a8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022d87d0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023c9f48(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022d87d0(storage, a);
    *(const void**)((char*)storage + 12) = &data_100a22a8;
    void* member = (char*)storage + 124;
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

extern "C" void fn_022d8930(void* object, unsigned flags);

extern "C" void fn_023c9fdc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022d8930, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_022d931c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_100a2280;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x7C];
    unsigned char member_7c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_023ca2d4(void* object) {
    TypeRecord record;

    fn_022d931c(object);
    record.base = &data_10263910;
    record.type = &data_100a2280;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_7c, &record.type);
}

extern "C" bool fn_023ca554(void* p) { return (*(unsigned char*)((char*)p + 11) >> 2) & 1; }

extern "C" bool fn_023ca560(void* p) { return false; }

extern "C" bool fn_023ca568(void* p) { return false; }

extern "C" bool fn_023ca570(void* p) { return true; }

extern "C" bool fn_023ca578(void* p) { return false; }

extern "C" bool fn_023ca580(void* p) { return false; }

extern "C" bool fn_023ca588(void* p) { return true; }

extern "C" void* fn_023ca594(void*, void*) { return 0; }

extern "C" int fn_023ca59c(const void*) { return 0; }

extern "C" bool fn_023ca5a4(void* p) { return true; }

extern "C" void* fn_023ca5ac(const void*) { return 0; }

extern "C" bool fn_023ca5b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ca5c8(void*) {}

extern "C" void* fn_023ca5cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_023ca5d4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a724, data_1048a728, data_100a221c, Pointer,
                            data_104898f8, data_104898f4, data_100a220c, Pointer, data_10485ed4,
                            data_10486d3c, data_100a21fc, Pointer, data_10485ed0, data_10486d38,
                            data_100a21ec);

extern "C" bool fn_023ca5dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
