#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef float f32;

extern "C" void fn_022c4ba0(void*);

extern "C" void fn_02b744a0(void*, float);

extern "C" void* fn_037966a8(void*);

extern "C" f32 data_10067634;

extern "C" void fn_0226b360(void** object) {
    void* target = fn_037966a8(*object);
    if (target != 0) {
        fn_02b744a0(target, data_10067634);
        fn_022c4ba0(object);
    }
}

typedef int s32;

extern "C" void fn_022c4d7c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10067648;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x5C];
    unsigned char member_5c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0226b3cc(void* object) {
    TypeRecord record;

    fn_022c4d7c(object);
    record.base = &data_10263910;
    record.type = &data_10067648;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_5c, &record.type);
}

extern "C" bool fn_0226b474(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226b480(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226b48c(void* p) { return false; }

extern "C" bool fn_0226b494(void* p) { return false; }

extern "C" bool fn_0226b49c(void* p) { return true; }

extern "C" bool fn_0226b4a4(void* p) { return true; }

extern "C" bool fn_0226b4b0(void* p) { return false; }

extern "C" bool fn_0226b4b8(void* p) { return false; }

extern "C" bool fn_0226b4c0(void* p) { return true; }

extern "C" void* fn_0226b4cc(void*, void*) { return 0; }

extern "C" int fn_0226b4d4(const void*) { return 0; }

extern "C" bool fn_0226b4dc(void* p) { return true; }

extern "C" void* fn_0226b4e4(const void*) { return 0; }

extern "C" bool fn_0226b4ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226b500(void*) {}

extern "C" void* fn_0226b504(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226b50c(void*, const void*) { return true; }

extern "C" bool fn_0226b518(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489250, data_1048924c, data_1006760c, Pointer,
                            data_10487520, data_10487524, data_100675fc, Pointer, data_10487130,
                            data_10487158, data_100675ec, Token, data_10485ed4, data_10486d3c,
                            data_100675dc, Token, data_10485ed0, data_10486d38, data_100675cc);

extern "C" bool fn_0226b52c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
