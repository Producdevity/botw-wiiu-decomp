#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_023d25f8(void* p) { return *((unsigned char*)p + 88); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023d44cc(void*, const void*);

extern "C" unsigned char data_100a34f0[];

extern "C" void* fn_023d2604(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023d44cc(storage, a);
    *(const void**)((char*)storage + 12) = data_100a34f0;
    *(unsigned*)((char*)storage + 140) = 0;
    return storage;
}

extern "C" void fn_023d45f8(void* object, unsigned flags);

extern "C" void fn_023d2670(void* object, unsigned flags) {
    teardown::destroy<fn_023d45f8, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_023d4dc4(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100a34d0;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x8C];
    unsigned char member_8c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_023d26d4(void* object) {
    TypeRecord record;

    fn_023d4dc4(object);
    record.base = &data_10263910;
    record.type = &data_100a34d0;
    fn_030e9b44(object, static_cast<SubobjectOwner*>(object)->member_8c, &record.type);
}

extern "C" bool fn_023d2cd8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d2ce4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023d2cf0(void*) { return false; }

extern "C" bool fn_023d2cf8(void*) { return false; }

extern "C" bool fn_023d2d00(void* p) { return true; }

extern "C" bool fn_023d2d08(void* p) { return false; }

extern "C" bool fn_023d2d10(void* p) { return false; }

extern "C" bool fn_023d2d18(void*) { return true; }

extern "C" void fn_023d2d20(void*) {}

extern "C" void* fn_023d2d24(void*, void*) { return 0; }

extern "C" int fn_023d2d2c(const void*) { return 0; }

extern "C" bool fn_023d2d34(void*, void*, void*) { return true; }

extern "C" void* fn_023d2d3c(const void*) { return 0; }

extern "C" bool fn_023d2d44(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d2d58(void*) {}

extern "C" void* fn_023d2d5c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d2d64(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a77c, data_1048a780, data_100a3480, Pointer,
                            data_1048a774, data_1048a778, data_100a3460, Pointer, data_10485ed4,
                            data_10486d3c, data_100a3450, Pointer, data_10485ed0, data_10486d38,
                            data_100a3440);

extern "C" bool fn_023d2dbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
