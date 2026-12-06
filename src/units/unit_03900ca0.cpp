#include "botw/teardown.h"

typedef int s32;

typedef float f32;

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_10336abc;

extern "C" f32 data_10336b6c;

namespace {
struct Instance {
    s32* vtable;
    f32 value;
};
} // namespace

extern "C" void fn_038fe598(void* object) {
    Instance* instance;

    instance = (Instance*)object;
    if (instance == 0) {
        instance = (Instance*)fn_0308e578(8U);
    }
    if (instance != 0) {
        instance->vtable = &data_10336abc;
        instance->value = data_10336b6c;
    }
}

typedef unsigned char u8;

extern "C" void fn_038feb08(void*);

namespace {
struct FlagGateTarget {
    char unknown_0[0x6C];
    u8 flag_6c;
};
} // namespace

extern "C" s32 fn_038fef68(void* object) {
    if (static_cast<FlagGateTarget*>(object)->flag_6c == 0) {
        return 0;
    }
    fn_038feb08(object);
    return 1;
}

extern "C" void fn_038ff93c(void*, void*);

extern "C" void fn_03bbf144(void*, void*);

extern "C" void fn_038ff96c(void* object, void* context) {
    fn_038ff93c(object, context);
    fn_03bbf144(object, context);
}

extern "C" void fn_038ff9b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038ff9cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03901180(void*, void*);

namespace {
struct Source {
    char unknown_0[0x55C];
    char field_55c;
    char unknown_55d[0xF];
    int value;
};

struct Destination {
    char unknown_0[0xD0];
    int value;
};
} // namespace

extern "C" void fn_03900198(void* object, void* destination) {
    fn_03901180(&((Source*)object)->field_55c, destination);
    ((Destination*)destination)->value = ((Source*)object)->value;
}
