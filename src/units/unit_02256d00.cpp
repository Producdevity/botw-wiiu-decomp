#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022564b0(void* p) { return false; }

extern "C" const float data_10062dc8;

extern "C" float fn_022564c4(void* p) { return data_10062dc8; }

extern "C" int data_10062f68;

extern "C" float data_10062f2c;

extern "C" void fn_02254b00(void*, void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022564d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(260);
        if (!storage)
            return storage;
    }
    fn_02254b00(storage, (void*)arg);
    *(const void**)((char*)storage + 12) = &data_10062f68;
    *(unsigned*)((char*)storage + 240) = 0;
    *(float*)((char*)storage + 244) = data_10062f2c;
    if (!((char*)storage + 248))
        fn_0308e578(12);
    return storage;
}

extern "C" void fn_02254c50(void* object, unsigned flags);

extern "C" void fn_02256558(void* object, unsigned flags) {
    teardown::destroy<fn_02254c50, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02255ebc(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10062f44;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0xF0];
    unsigned char member_f0[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_022566f0(void* object) {
    TypeRecord record;

    fn_02255ebc(object);
    record.base = &data_10263910;
    record.type = &data_10062f44;
    fn_030e9c7c(object, static_cast<MemberPairBinder*>(object)->member_f0, &record.type);
}

extern "C" bool fn_02256d74(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02256d80(void* p) { return false; }

extern "C" bool fn_02256d88(void* p) { return false; }

extern "C" bool fn_02256d90(void* p) { return true; }

extern "C" bool fn_02256d98(void* p) { return false; }

extern "C" bool fn_02256da0(void* p) { return false; }

extern "C" bool fn_02256da8(void* p) { return true; }

extern "C" void* fn_02256db4(void*, void*) { return 0; }

extern "C" int fn_02256dbc(const void*) { return 0; }

extern "C" bool fn_02256dc4(void* p) { return true; }

extern "C" void* fn_02256dcc(const void*) { return 0; }

extern "C" bool fn_02256dd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02256de8(void*) {}

extern "C" void* fn_02256dec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02256df4(void*, const void*) { return true; }

extern "C" bool fn_02256dfc(void* p) { return false; }

extern "C" const float data_10062f64;

extern "C" float fn_02256e10(void* p) { return data_10062f64; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048909c, data_10489098, data_10062f1c, Pointer,
                            data_1048908c, data_10489088, data_10062f0c, Pointer, data_10485ed4,
                            data_10486d3c, data_10062efc, Pointer, data_10485ed0, data_10486d38,
                            data_10062eec);

extern "C" bool fn_02256e1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
