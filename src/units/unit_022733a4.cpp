#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_023ba32c(void* object, unsigned flags);

extern "C" void fn_02272c00(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x30);
        fn_023ba32c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_023ba6f0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100693cc;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x2C];
    unsigned char member_2c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_022732a8(void* object) {
    TypeRecord record;

    fn_023ba6f0(object);
    record.base = &data_10263910;
    record.type = &data_100693cc;
    fn_030e9b44(object, static_cast<MemberPairBinder*>(object)->member_2c, &record.type);
}

extern "C" bool fn_022735cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022735d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022735e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022735f0(void* p) { return false; }

extern "C" bool fn_022735f8(void* p) { return false; }

extern "C" bool fn_02273600(void* p) { return true; }

extern "C" bool fn_02273608(void* p) { return false; }

extern "C" bool fn_02273610(void* p) { return false; }

extern "C" bool fn_02273618(void* p) { return true; }

extern "C" void* fn_02273624(void*, void*) { return 0; }

extern "C" int fn_0227362c(const void*) { return 0; }

extern "C" bool fn_02273634(void* p) { return true; }

extern "C" void* fn_0227363c(const void*) { return 0; }

extern "C" bool fn_02273644(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02273658(void*) {}

extern "C" void* fn_0227365c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02273664(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489320, data_10489324, data_10069358, Pointer,
                            data_10488f70, data_10488f6c, data_10069348, Pointer, data_10485ed4,
                            data_10486d3c, data_10069338, Pointer, data_10485ed0, data_10486d38,
                            data_10069328);

extern "C" bool fn_0227366c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
