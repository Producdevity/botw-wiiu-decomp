#include "botw/ghs_intrinsics.h"

typedef int s32;

typedef float f32;

extern "C" void fn_02b614e0(void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" f32 data_101afcb0;

namespace {
struct FloatCountRecord {
    char unknown_0[8];
    f32 value;
    s32 count;
};
} // namespace

extern "C" void* fn_02b619b8(void* memory) {
    FloatCountRecord* object = static_cast<FloatCountRecord*>(memory);

    if ((object != 0) ||
        (object = static_cast<FloatCountRecord*>(fn_0308e578(0x10U)), object != 0)) {
        fn_02b614e0(object);
        object->count = 0;
        object->value = data_101afcb0;
    }
    return object;
}

extern "C" void fn_02b61568(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02b61a14(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_02b61568(object, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_1050c5ec;

extern "C" float data_1050c5f0;

extern "C" float data_1050c5f4;

extern "C" unsigned data_1050c5f8;

extern "C" const float data_101afcb8;

extern "C" const float data_101afcbc;

extern "C" void fn_02b61bd8() {
    data_1050c5ec = 0;
    data_1050c5f0 = data_101afcb8;
    data_1050c5f4 = data_101afcbc;
    data_1050c5f8 = 0x8004efu;
}
