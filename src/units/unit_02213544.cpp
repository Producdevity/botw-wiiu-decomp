#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02213338(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

typedef signed char s8;

typedef float f32;

extern "C" void fn_0221d9f4(char*);

namespace {
struct Source {
    char unknown_0[0x204];
    f32 x;
    char unknown_208[0xC];
    f32 y;
    char unknown_218[0xC];
    f32 z;
};

struct Target {
    Source* source;
    char unknown_4[0x18];
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_02213390(s8* object) {
    Target* self = (Target*)object;

    fn_0221d9f4((char*)self);
    Source* source = self->source;
    self->x = source->x;
    self->y = source->y;
    self->z = source->z;
}

typedef int s32;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10055f00;

namespace {
struct MemberPairBinder {
    char unknown_0[0x18];
    char member_18[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_022134f0(void* object) {
    Pair pair;

    fn_0221da1c(object);
    pair.second = &data_10263910;
    pair.first = &data_10055f00;
    fn_030e9d18(object, static_cast<MemberPairBinder*>(object)->member_18, &pair.first);
}

extern "C" unsigned data_104ace80;

extern "C" float data_104ace84;

extern "C" float data_104ace88;

extern "C" unsigned data_104ace8c;

extern "C" const float data_10055f10;

extern "C" const float data_10055f14;

extern "C" void fn_02213544() {
    data_104ace80 = 0;
    data_104ace84 = data_10055f10;
    data_104ace88 = data_10055f14;
    data_104ace8c = 0x8004efu;
}

extern "C" bool fn_02213584(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02213590(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221359c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022135a8(void* p) { return false; }

extern "C" bool fn_022135b0(void* p) { return false; }

extern "C" bool fn_022135b8(void* p) { return true; }

extern "C" bool fn_022135c0(void* p) { return false; }

extern "C" bool fn_022135c8(void* p) { return false; }

extern "C" bool fn_022135d0(void* p) { return true; }

extern "C" void* fn_022135dc(void*, void*) { return 0; }

extern "C" int fn_022135e4(const void*) { return 0; }

extern "C" bool fn_022135ec(void* p) { return true; }

extern "C" void* fn_022135f4(const void*) { return 0; }

extern "C" bool fn_022135fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02213610(void*) {}

extern "C" void* fn_02213614(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221361c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488c28, data_10488c2c, data_10055ee4, Pointer,
                            data_10487c80, data_10487c84, data_10055ed4, Pointer, data_10485ed4,
                            data_10486d3c, data_10055ec4, Pointer, data_10485ed0, data_10486d38,
                            data_10055eb4);

extern "C" bool fn_02213624(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" const float data_10055ef4;

extern "C" float fn_02213720(void* p) { return data_10055ef4; }
