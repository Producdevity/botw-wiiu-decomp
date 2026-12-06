#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"

extern "C" int fn_02e37c6c(void* p) { return 3; }

extern "C" bool fn_02e37c80(void* p) { return (*(unsigned short*)((char*)p + 2456) >> 1) & 1; }

extern "C" int fn_02e37c8c(void* p) { return 11; }

extern "C" bool fn_02e37c94(int value, int index) { return index == 1; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10490b3c, data_10490b40, data_10213dd4, Pointer,
                            data_10490b68, data_10490b6c, data_10213dc4, Pointer, data_10490b2c,
                            data_10490b64, data_10213db4, Pointer, data_10489478, data_10490b60,
                            data_10213da4);

extern "C" bool fn_02e37cbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0397a7cc(void*, int);

extern "C" unsigned char data_10213ea4[];

extern "C" void fn_02e37db8(void* self, int flags) {
    unsigned char* vtable = data_10213ea4;
    if (self != 0) {
        *(unsigned char**)((char*)self + 16) = vtable;
        fn_0397a7cc(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void fn_034cc278(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_02e37ea8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_034cc278(object, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

namespace {
struct PositionCopyTarget {
    char unknown_0[0x98];
    float x_98;
    float y_9c;
    float z_a0;
};
} // namespace

extern "C" void fn_034c9dbc(float*, const float*);

extern "C" void fn_02e37f04(float* self, float* source) {
    fn_034c9dbc(self, source);
    PositionCopyTarget* object = reinterpret_cast<PositionCopyTarget*>(self);
    object->x_98 = source[0];
    object->y_9c = source[1];
    object->z_a0 = source[2];
}

extern "C" void fn_02e382a8(void* p) { *((unsigned char*)p + 105) = 1; }

extern "C" void* fn_02e382b4(void* p) { return (char*)p + 64; }
