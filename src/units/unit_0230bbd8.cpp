#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023455c0(void*, const void*);

extern "C" unsigned char data_100815ec[];

extern "C" void* fn_0230b688(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023455c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_100815ec;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_02345624(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100815e0;

extern "C" s32 data_100815e4;

extern "C" void fn_0230b6ec(void* object, void* value) {
    fn_02345624(object, value);
    fn_037946f0(object, (s32)&data_100815e4, 0, 0, 0, data_100815e0);
}

extern "C" bool fn_0230b73c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0230b748(void*) { return false; }

extern "C" bool fn_0230b750(void*) { return false; }

extern "C" bool fn_0230b758(void* p) { return true; }

extern "C" bool fn_0230b760(void*, void*) { return true; }

extern "C" bool fn_0230b768(void* p) { return false; }

extern "C" bool fn_0230b770(void* p) { return false; }

extern "C" bool fn_0230b778(void*) { return true; }

extern "C" void fn_0230b780(void*) {}

extern "C" void* fn_0230b784(void*, void*) { return 0; }

extern "C" int fn_0230b78c(const void*) { return 0; }

extern "C" bool fn_0230b794(void*, void*, void*) { return true; }

extern "C" void* fn_0230b79c(const void*) { return 0; }

extern "C" bool fn_0230b7a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230b7b8(void*) {}

extern "C" void* fn_0230b7bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230b7c4(void*, const void*) { return true; }

extern "C" bool fn_0230b99c(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0230b9a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_020eb910(void*, const void*);

extern "C" unsigned char data_100817a0[];

extern "C" void* fn_0230b9f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020eb910(storage, a);
    *(const void**)((char*)storage + 12) = data_100817a0;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" void fn_020eba44(void* object, unsigned flags);

extern "C" void fn_0230ba64(void* object, unsigned flags) {
    teardown::destroy<fn_020eba44, 0, 0>(object, flags);
}

extern "C" void fn_020ebafc(void*, void*);

extern "C" void fn_0230babc(void* self, void* params) { fn_020ebafc(self, params); }

extern "C" void fn_020ec0a8(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10081778;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x4C];
    unsigned char member_4c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0230bb84(void* object) {
    TypeRecord record;

    fn_020ec0a8(object);
    record.base = &data_10263910;
    record.type = &data_10081778;
    fn_030e9b44(object, static_cast<SubobjectOwner*>(object)->member_4c, &record.type);
}

extern "C" bool fn_0230be00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0230be0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0230be18(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0230be24(void*) { return false; }

extern "C" bool fn_0230be2c(void*) { return false; }

extern "C" bool fn_0230be34(void* p) { return true; }

extern "C" bool fn_0230be3c(void* p) { return false; }

extern "C" bool fn_0230be44(void* p) { return false; }

extern "C" bool fn_0230be4c(void*) { return true; }

extern "C" void fn_0230be54(void*) {}

extern "C" void* fn_0230be58(void*, void*) { return 0; }

extern "C" int fn_0230be60(const void*) { return 0; }

extern "C" bool fn_0230be68(void*, void*, void*) { return true; }

extern "C" void* fn_0230be70(const void*) { return 0; }

extern "C" bool fn_0230be78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230be8c(void*) {}

extern "C" void* fn_0230be90(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230be98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104872f4, data_104872f8, data_10081720, Pointer,
                            data_10486f4c, data_10486f50, data_10081710, Pointer, data_10485ed4,
                            data_10486d3c, data_10081700, Pointer, data_10485ed0, data_10486d38,
                            data_100816f0);

extern "C" bool fn_0230bea0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
